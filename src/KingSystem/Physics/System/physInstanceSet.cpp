#include "KingSystem/Physics/System/physInstanceSet.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelNW.h>
#include <gsys/gsysModelUnit.h>
#include <nn/g3d/g3d_ResSkeleton.h>
#include <nn/g3d/g3d_SkeletonObj.h>
#include <resource/seadArchiveRes.h>
#include "KingSystem/ActorSystem/actActorParamMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "KingSystem/Physics/Cloth/physClothResource.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/Ragdoll/physRagdollController.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/Ragdoll/physRagdollParam.h"
#include "KingSystem/Physics/Ragdoll/physRagdollResource.h"
#include "KingSystem/Physics/Ragdoll/physRagdollRigidBody.h"
#include "KingSystem/Physics/Rig/physModelBoneAccessor.h"
#include "KingSystem/Physics/RigidBody/Shape/physBoxShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physCapsuleShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinderWater.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyResource.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySetFromResource.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySetFromShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySetParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/SupportBone/physSupportBoneParam.h"
#include "KingSystem/Physics/SupportBone/physSupportBoneResource.h"
#include "KingSystem/Physics/SupportBone/physSupportBoneWork.h"
#include "KingSystem/Physics/System/physCharacterControllerParam.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactInfoParam.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physGroupFilter.h"
#include "KingSystem/Physics/System/physParamSet.h"
#include "KingSystem/Physics/System/physStaticCompoundInfo.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceRagdollBlendWeight.h"
#include "KingSystem/Resource/Actor/resResourceRagdollConfigList.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace ksys::phys {

inline RigidBody* InstanceSet::getRigidBody(s32 set_idx, s32 idx) const {
    if (set_idx >= mRigidBodySets.size())
        return nullptr;
    return mRigidBodySets[set_idx]->getRigidBody(idx);
}

class InstanceSet::ParamAccessor final : public RigidBodySetParamAccessor {
public:
    ParamAccessor(const InstanceSet* instance_set, const RigidBodySetParam* param)
        : mInstanceSet(instance_set), mParam(param) {}

    int getNumRigidBodies() const override;
    RigidBody* createRigidBody(int idx, sead::Heap* heap) const override;
    void makeInstanceParam(int idx, RigidBodyInstanceParam* param) const override;
    float getVolume(int idx) const override;

private:
    const InstanceSet* mInstanceSet;
    const RigidBodySetParam* mParam;
};

/// Only keeps the bones that are used by a support bone resource.
class SupportBoneFilter final : public ModelBoneAccessor::ModelBoneFilter {
public:
    explicit SupportBoneFilter(const SupportBoneResource* resource) : mResource(resource) {}

    int filter(BoneBitSet* bones_to_keep, const gsys::ModelUnit& model_unit) override;

private:
    /// Keeps the specified bone and all of its parents.
    void keepBone(BoneBitSet* bones_to_keep, const nn::g3d::ResSkeleton* skeleton,
                  const sead::SafeString& name) const;

    const SupportBoneResource* mResource;
};

template <typename T>
T* loadResource(res::Handle* handle, const sead::SafeString& path, res::Handle* pack_handle,
                const sead::SafeString& actor_name, [[maybe_unused]] u32 lane_id) {
    if (!handle)
        return nullptr;

    T* resource;
    {
        res::SimpleLoadRequest req;
        req._8 = true;
        req.mRequester = actor_name;
        req.mPath = path;
        req.mLaneId = 2;
        resource = sead::DynamicCast<T>(handle->load(path, &req));
    }

    // If loading the resource from the RomFS has failed, try to load it from the actor pack.
    if (!resource) {
        if (!pack_handle->isSuccess())
            act::ActorParamMgr::instance()->loadActorPack(pack_handle, actor_name, 1);

        bool use_pack = false;
        if (pack_handle && !act::ActorParamMgr::instance()->checkPath(path)) {
            auto* archive = sead::DynamicCast<sead::ArchiveRes>(pack_handle->getResource());
            use_pack = archive != nullptr && archive->getFile(path) != nullptr;
        }

        res::LoadRequest req;
        req.mLoadDataAlignment = 0x10;
        req.mRequester = "physInstanceSet";
        req.mPackHandle = use_pack ? pack_handle : nullptr;

        res::Handle::Status status = res::Handle::Status::NoFile;
        resource = sead::DynamicCast<T>(handle->load(path, &req, &status));
        if (use_pack & !resource) {
            // Try again without the pack.
            req.mPackHandle = nullptr;
            resource = sead::DynamicCast<T>(handle->load(path, &req, &status));
        }
    }

    return resource;
}

static bool needsNavMeshCut(NavMeshType type) {
    switch (type) {
    case NavMeshType::DYNAMIC_OBSTACLE:
    case NavMeshType::DYNAMIC_SILHOUETTE_AND_OBSTACLE:
    case NavMeshType::DYNAMIC_WITHOUT_TOLERANCE:
    case NavMeshType::MATERIAL_PAINT_AND_OBSTACLE:
    case NavMeshType::MATERIAL_PAINT:
    case NavMeshType::MATERIAL_WITHOUT_TOLERANCE:
        return true;
    default:
        return false;
    }
}

InstanceSet::InstanceSet(const sead::SafeString& actor_name, const sead::SafeString& actor_profile,
                         ParamSet& param_set)
    : mName(actor_name), mParamSet(&param_set) {
    mFlags.change(Flag::MapConstActive, actor_profile == "MapConstActive");
    mFlags.change(Flag::MapConstPassive, actor_profile == "MapConstPassive");
    mFlags.change(Flag::MapConst,
                  mFlags.isOn(Flag::MapConstActive) || mFlags.isOn(Flag::MapConstPassive));
    mFlags.change(Flag::ViewerConstPassive, actor_name.include("Viewer_ConstPassive"));

    if (*mParamSet->use_system_group_handler &&
        (*mParamSet->use_rigid_body_set_num > 0 || *mParamSet->use_character_controller ||
         *mParamSet->use_ragdoll) &&
        !mFlags.isOn(Flag::MapConst)) {
        _178[0] = System::instance()->addSystemGroupHandler(ContactLayerType::Entity);
        _178[1] = System::instance()->addSystemGroupHandler(ContactLayerType::Sensor);
        _178[0]->mActorName = actor_name.cstr();
        _178[1]->mActorName = actor_name.cstr();
        _178[0]->mActorProfile = actor_profile.cstr();
        _178[1]->mActorProfile = actor_profile.cstr();
    } else {
        _178[0] = nullptr;
        _178[1] = nullptr;
    }
    _188[0] = _178[0];
    _188[1] = _178[1];
}

InstanceSet::~InstanceSet() = default;

void InstanceSet::finalize() {
    finalizeNavMeshCuts();

    if (mNavMeshCharacter) {
        delete mNavMeshCharacter;
        mNavMeshCharacter = nullptr;
    }

    finalizeRigidBodies();
    finalizeCharacterController();
    finalizeRagdoll();
    finalizeModelBoneAccessor();
    finalizeClothSet();
    finalizeCloth();
    finalizeSupportBone();
    finalizeGroupHandlers();
    finalizeContactInfo();
}

inline void InstanceSet::finalizeNavMeshCuts() {
    mNavMeshCuts.freeBuffer();
    mNavMeshCutId = 0;
}

inline void InstanceSet::finalizeCharacterController() {
    if (mCharacterController) {
        mCharacterController->destroy();
        mCharacterController = nullptr;
    }
    if (mCharacterFormSet)
        mCharacterFormSet = nullptr;
}

inline void InstanceSet::finalizeRagdoll() {
    for (s32 i = 0, n = mRagdollControllers.size(); i < n; ++i) {
        if (mRagdollControllers[i])
            delete mRagdollControllers[i];
    }
    mRagdollControllers.freeBuffer();

    if (mRagdollInstance) {
        delete mRagdollInstance;
        mRagdollInstance = nullptr;
    }

    if (mRagdollResHandle) {
        delete mRagdollResHandle;
        mRagdollResHandle = nullptr;
    }
}

inline void InstanceSet::finalizeModelBoneAccessor() {
    if (mFlags.isOn(Flag::OwnsModelBoneAccessor) && mModelBoneAccessor) {
        delete mModelBoneAccessor;
        mModelBoneAccessor = nullptr;
        mFlags.reset(Flag::OwnsModelBoneAccessor);
    }
}

inline void InstanceSet::finalizeClothSet() {
    if (mClothSet) {
        ClothSet::destroy(mClothSet);
        mClothSet = nullptr;
    }
}

inline void InstanceSet::finalizeCloth() {
    if (mClothResHandle) {
        delete mClothResHandle;
        mClothResHandle = nullptr;
        mClothRes = nullptr;
    }
}

inline void InstanceSet::finalizeSupportBone() {
    if (mSupportBone) {
        delete mSupportBone;
        mSupportBone = nullptr;
    }
    if (mSupportBoneResHandle) {
        delete mSupportBoneResHandle;
        mSupportBoneResHandle = nullptr;
    }
}

void InstanceSet::finalizeRigidBodies() {
    for (s32 i = 0, n = mRigidBodySets.size(); i < n; ++i) {
        if (mRigidBodySets[i])
            delete mRigidBodySets[i];
    }

    for (s32 i = 0, n = mRigidBodySetResHandles.size(); i < n; ++i) {
        if (mRigidBodySetResHandles[i]) {
            mRigidBodySetResHandles[i]->requestUnload();
            if (mRigidBodySetResHandles[i])
                delete mRigidBodySetResHandles[i];
            mRigidBodySetResHandles[i] = nullptr;
        }
    }

    for (s32 i = 0, n = mModelUnitLinks.size(); i < n; ++i)
        mModelUnitLinks[i].links.freeBuffer();
    mModelUnitLinks.freeBuffer();

    mRigidBodySets.clear();
    mRigidBodySets.freeBuffer();
    mRigidBodySetResHandles.freeBuffer();
    mLinkMatricesMaybe.freeBuffer();
}

void InstanceSet::finalizeGroupHandlers() {
    if (_178[0]) {
        System::instance()->removeSystemGroupHandler(_178[0]);
        _178[0] = nullptr;
        _188[0] = nullptr;
    }
    if (_178[1]) {
        System::instance()->removeSystemGroupHandler(_178[1]);
        _178[1] = nullptr;
        _188[1] = nullptr;
    }
}

void InstanceSet::finalizeContactInfo() {
    while (mContactPointInfo.size() > 0) {
        auto* info = mContactPointInfo.popBack();
        if (!info)
            break;
        ContactPointInfo::free(info);
    }

    while (mCollisionInfo.size() > 0) {
        auto* info = mCollisionInfo.popBack();
        if (!info)
            break;
        CollisionInfo::free(info);
    }

    mCollisionInfo.freeBuffer();
    mContactPointInfo.freeBuffer();

    if (mRagdollContactPointInfo) {
        ContactPointInfo::free(mRagdollContactPointInfo);
        mRagdollContactPointInfo = nullptr;
    }
}

bool InstanceSet::init(UserTag* user_tag, res::RagdollBlendWeight* ragdoll_blend_weight,
                       res::RagdollConfigList* ragdoll_config_list, sead::Heap* heap,
                       res::Handle* pack_handle, const SetupFileOverride* setup_files, bool a7) {
    if (!_24.isOn(0x100000) && mFlags.isOn(Flag::MapConstPassive))
        return false;

    mUserTag = user_tag;
    mRagdollBlendWt = ragdoll_blend_weight;
    mRagdollConfigList = ragdoll_config_list;

    if (*mParamSet->use_contact_info)
        initContactInfo(heap);

    if (*mParamSet->use_rigid_body_set_num > 0)
        initRigidBodies(heap, pack_handle);

    if (*mParamSet->use_character_controller) {
        finalizeCharacterController();
        if (!initCharacterController(heap, a7))
            finalizeCharacterController();

        if (mNavMeshCharacter) {
            delete mNavMeshCharacter;
            mNavMeshCharacter = nullptr;
        }
        if (mParamSet->character_controller) {
            mNavMeshCharacter =
                mParamSet->character_controller->createNavMeshCharacter(mName, heap, mScale);
        }
    }

    if (*mParamSet->use_ragdoll)
        initRagdoll(heap, pack_handle);

    if (*mParamSet->use_cloth || setup_files) {
        finalizeClothSet();
        finalizeCloth();
        if (!initCloth(heap, setup_files, pack_handle)) {
            finalizeClothSet();
            finalizeCloth();
        }
    }

    if (setup_files || *mParamSet->use_support_bone) {
        finalizeSupportBone();
        if (!initSupportBone(heap, setup_files, pack_handle))
            finalizeSupportBone();
    }

    initNavMeshCuts(heap);
    return true;
}

/// Returns true if every body can be part of a static compound.
static bool hasOnlyStaticCompoundLayers(const RigidBodySetParam* param) {
    bool result = true;
    for (s32 i = 0, n = param->getNumRigidBodies(); i < n; ++i) {
        const auto layer = param->rigid_bodies[i].getContactLayer();
        if (getBodyLayerType(layer) == BodyLayerType::Invalid) {
            result = false;
            break;
        }
    }
    return result;
}

inline RigidBodySet* InstanceSet::createRigidBodySetFromShape(const RigidBodySetParam* param,
                                                              sead::Heap* heap) {
    auto* set = new (heap) RigidBodySetFromShape(*param->set_name);
    if (!set->init(ParamAccessor(this, param), heap)) {
        delete set;
        return nullptr;
    }
    return set;
}

inline RigidBodySet* InstanceSet::createRigidBodySetFromResource(const RigidBodySetParam* param,
                                                                 RigidBodyResource* resource,
                                                                 sead::Heap* heap) {
    auto* set = new (heap) RigidBodySetFromResource(*param->set_name, resource);
    if (!set->init(ParamAccessor(this, param), heap)) {
        delete set;
        return nullptr;
    }
    return set;
}

void InstanceSet::initRigidBodies(sead::Heap* heap, res::Handle* pack_handle) {
    const s32 num_sets = *mParamSet->use_rigid_body_set_num;
    mRigidBodySets.allocBuffer(num_sets, heap);
    mRigidBodySetResHandles.tryAllocBuffer(num_sets, heap);

    if (mParamSet->num_rigid_bodies_with_link_matrix > 0)
        mLinkMatricesMaybe.tryAllocBuffer(mParamSet->num_rigid_bodies_with_link_matrix, heap);

    for (s32 i = 0; i < num_sets; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        mRigidBodySetResHandles[i] = nullptr;

        RigidBodySet* set = nullptr;
        switch (set_param->type_val) {
        case RigidBodySetParam::Type::FromShapeType:
            set = createRigidBodySetFromShape(set_param, heap);
            break;
        case RigidBodySetParam::Type::FromResource: {
            RigidBodyResource* resource = nullptr;
            if (_24.isOn(0x100000) || !mFlags.isOn(Flag::MapConstActive) ||
                !hasOnlyStaticCompoundLayers(set_param)) {
                const sead::FormatFixedSafeString<128> path("Physics/RigidBody/%s",
                                                            set_param->setup_file_path->cstr());
                mRigidBodySetResHandles[i] = new (heap) res::Handle;
                resource = loadResource<RigidBodyResource>(mRigidBodySetResHandles[i], path,
                                                           pack_handle, mName, 1);
            }

            if (resource)
                set = createRigidBodySetFromResource(set_param, resource, heap);
            else
                set = createRigidBodySetFromShape(set_param, heap);
            break;
        }
        default:
            break;
        }

        if (mFlags.isOn(Flag::ViewerConstPassive)) {
            if (set) {
                set->setUserTag(mUserTag);
                mRigidBodySets.pushBack(set);
            }
            continue;
        }

        if (!set)
            continue;

        if (set_param->getNumRigidBodies() != set->getNumRigidBodies()) {
            delete set;
            continue;
        }

        for (s32 j = 0, n = set_param->getNumRigidBodies(); j < n; ++j) {
            const auto& body_param = set_param->rigid_bodies[j];
            if (!body_param.info.contact_point_info->isEmpty()) {
                const s32 idx = findContactPointInfo(*body_param.info.contact_point_info);
                if (idx >= 0)
                    set->getRigidBody(j)->setContactPointInfo(mContactPointInfo[idx]);
            }
            if (!body_param.info.collision_info->isEmpty()) {
                const s32 idx = findCollisionInfo(*body_param.info.collision_info);
                if (idx >= 0)
                    set->getRigidBody(j)->setCollisionInfo(mCollisionInfo[idx]);
            }
        }
        set->setUserTag(mUserTag);
        mRigidBodySets.pushBack(set);
    }

    for (s32 i = 0, n = mRigidBodySets.size(); i < n; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        auto* set = mRigidBodySets[i];
        if (!set || set_param->getNumRigidBodies() != set->getNumRigidBodies())
            continue;
        for (s32 j = 0, m = set->getNumRigidBodies(); j < m; ++j) {
            const auto& body_param = set_param->rigid_bodies[j];
            auto* body = set->getRigidBody(j);
            if (!body || !body->isSensor())
                continue;
            if (body_param.info.link_entity_set->isEmpty() ||
                body_param.info.link_entity_body->isEmpty()) {
                continue;
            }
            auto* linked_body =
                findRigidBody(*body_param.info.link_entity_set, *body_param.info.link_entity_body);
            if (linked_body)
                body->setLinkedRigidBody(linked_body);
        }
    }
}

void InstanceSet::initRagdoll(sead::Heap* heap, res::Handle* pack_handle) {
    if (mRagdollInstance)
        finalizeRagdoll();
    if (mModelBoneAccessor)
        finalizeModelBoneAccessor();
    if (!doInitRagdoll(heap, pack_handle))
        finalizeRagdoll();
}

void InstanceSet::initNavMeshCuts(sead::Heap* heap) {
    finalizeNavMeshCuts();
    if (!doInitNavMeshCuts(heap))
        finalizeNavMeshCuts();
}

bool InstanceSet::setModel(gsys::Model* model, sead::Heap* heap, f32 scale) {
    if (!_24.isOn(0x100000) && mFlags.isOn(Flag::MapConstPassive))
        return false;

    mModel = model;
    mScale = scale;

    if (mRigidBodySets.size() > 0)
        initLinkMatrices(heap);

    if (mRagdollInstance) {
        if (!setRagdollModel(heap))
            finalizeRagdoll();
        mModelBoneAccessor = mRagdollInstance->getModelBoneAccessor();
        mModelBoneAccessor->disable39(0);
    }

    if (mClothResHandle) {
        sead::FixedSafeString<128> path;
        mClothSet = ClothSet::make(mName, mModel, mClothRes, mParamSet->cloth_set, heap, path);
        if (!mClothSet)
            finalizeCloth();
    }

    if (mSupportBoneResHandle)
        setSupportBoneModel(heap);

    return true;
}

void InstanceSet::initLinkMatrices(sead::Heap* heap) {
    s32 max_model_unit = -1;
    for (s32 i = 0, n = mRigidBodySets.size(); i < n; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        auto* set = mRigidBodySets[i];
        const s32 num_bodies = set_param->getNumRigidBodies();
        if (num_bodies != set->getNumRigidBodies())
            continue;
        for (s32 j = 0; j < num_bodies; ++j) {
            const auto& body_param = set_param->rigid_bodies[j];
            if (body_param.info.link_matrix->isEmpty())
                continue;
            if (*body_param.info.link_matrix == "ACTOR_MATRIX") {
                mLinkMatricesMaybe.emplaceBack(set->getRigidBody(j));
            } else if (mModel) {
                const auto key = mModel->searchBone(*body_param.info.link_matrix);
                if (!key.isValid())
                    continue;
                auto* link = mLinkMatricesMaybe.emplaceBack(set->getRigidBody(j));
                link->key.search(mModel, key);
                if (max_model_unit < key.model_unit_index)
                    max_model_unit = key.model_unit_index;
            }
        }
        set->setScaleAndUpdateImmediately(mScale);
    }

    const s32 num_model_units = max_model_unit + 1;
    mModelUnitLinks.tryAllocBuffer(num_model_units, heap);
    for (s32 i = 0; i < num_model_units; ++i) {
        mModelUnitLinks[i].model_unit_index = i;
        mModelUnitLinks[i].instance_set = this;

        s32 num_links = 0;
        for (auto& link : mLinkMatricesMaybe) {
            if (link.key.getKey().model_unit_index == i)
                ++num_links;
        }
        if (num_links <= 0)
            continue;

        mModelUnitLinks[i].links.allocBuffer(num_links, heap);
        for (auto& link : mLinkMatricesMaybe) {
            if (link.key.getKey().model_unit_index == i)
                mModelUnitLinks[i].links.pushBack(&link);
        }
    }
}

void InstanceSet::setSupportBoneModel(sead::Heap* heap) {
    auto* resource = sead::DynamicCast<sead::DirectResource>(mSupportBoneResHandle->getResource());
    if (!resource) {
        finalizeSupportBone();
        return;
    }

    if (!mModelBoneAccessor) {
        mFlags.set(Flag::OwnsModelBoneAccessor);
        mModelBoneAccessor = new (heap) ModelBoneAccessor;
        SupportBoneFilter filter(static_cast<SupportBoneResource*>(resource));
        if (!mModelBoneAccessor->init(mModel, 0, heap, &filter)) {
            finalizeModelBoneAccessor();
            return;
        }
        mModelBoneAccessor->disable39(0);
        mModelBoneAccessor->disable39(1);
    }

    mSupportBone = new (heap) SupportBoneWork;
    if (mModelBoneAccessor) {
        if (mSupportBone->init(mModelBoneAccessor, static_cast<SupportBoneResource*>(resource),
                               heap)) {
            return;
        }
    }
    finalizeSupportBone();
}

void InstanceSet::setFlag2() {
    mFlags.set(Flag::_2);
    if (mClothSet != nullptr) {
        mFlags.set(Flag::_2);
        mFlags.set(Flag::DisableDraw);
    }
}

void InstanceSet::clothVisibleStuff() {
    if (mClothSet != nullptr) {
        mFlags.set(Flag::DisableDraw);
    }
}

void InstanceSet::setInDemo() {
    mFlags.set(Flag::InDemo);
}

void InstanceSet::resetInDemo() {
    mFlags.reset(Flag::InDemo);
}

void InstanceSet::clothVisibleStuff_0(s32 setting) {
    if (mFlags.isOn(Flag::InDemo))
        return;

    switch (setting) {
    case -2:
        mFlags.reset(Flag::Cloth2);
        mFlags.set(Flag::Cloth1);
        break;
    case -1:
        mFlags.reset(Flag::Cloth3);
        mFlags.reset(Flag::Cloth2);
        mFlags.reset(Flag::Cloth1);
        mFlags.set(Flag::Cloth2);
        mFlags.set(Flag::Cloth3);
        break;
    case 0:
        mFlags.reset(Flag::Cloth1);
        mFlags.reset(Flag::Cloth2);
        mFlags.set(Flag::Cloth3);
        break;
    case 1:
        mFlags.reset(Flag::Cloth1);
        mFlags.reset(Flag::Cloth2);
        mFlags.reset(Flag::Cloth3);
        break;
    }
}

void InstanceSet::sub_7100FB9BAC(InstanceSet* other) {
    if (other == nullptr)
        return;

    u32 idx = other->sub_7100FB9C2C();
    clothVisibleStuff_0(idx);
}

u32 InstanceSet::sub_7100FB9C2C() const {
    u32 idx;
    if (mFlags.isOn(Flag::Cloth1)) {
        idx = -2;
    } else if (mFlags.isOn(Flag::Cloth2)) {
        idx = -1;
    } else if (mFlags.isOn(Flag::Cloth3)) {
        idx = 0;
    } else {
        idx = 1;
    }
    return idx;
}

void InstanceSet::setFixedAndPreserveImpulse(Fixed fixed,
                                             MarkLinearVelAsDirty mark_linear_vel_as_dirty) {
    const bool is_fixed = bool(fixed) | _24.isOn(0x200000);
    fixed = Fixed{is_fixed};
    if (mCharacterController)
        mCharacterController->setFixedAndPreserveImpulse(fixed, mark_linear_vel_as_dirty);
    for (auto& set : mRigidBodySets)
        set.setFixedAndPreserveImpulse(fixed, mark_linear_vel_as_dirty);
    for (auto* body : mList)
        body->setFixedAndPreserveImpulse(fixed, mark_linear_vel_as_dirty);
    if (mRagdollInstance)
        mRagdollInstance->setFixedAndPreserveImpulse(fixed, mark_linear_vel_as_dirty);
    mFlags.change(Flag::Fixed, is_fixed);
}

void InstanceSet::resetFrozenState() {
    if (mCharacterController)
        mCharacterController->resetFrozenState();
    for (auto& set : mRigidBodySets)
        set.resetFrozenState();
    for (auto* body : mList)
        body->resetFrozenState();
    if (mRagdollInstance)
        mRagdollInstance->resetFrozenState();
}

void InstanceSet::setUseSystemTimeFactor(bool use) {
    if (mCharacterController)
        mCharacterController->setUseSystemTimeFactor(use);
    for (auto& set : mRigidBodySets)
        set.setUseSystemTimeFactor(use);
    for (auto* body : mList)
        body->setUseSystemTimeFactor(use);
    if (mRagdollInstance)
        mRagdollInstance->setUseSystemTimeFactor(use);
}

void InstanceSet::setEntityMotionFlag200(bool set) {
    if (mCharacterController)
        mCharacterController->setEntityMotionFlag200(set);
    for (auto& rb : mRigidBodySets)
        rb.setEntityMotionFlag200(set);
    for (auto* body : mList)
        body->setEntityMotionFlag200(set);
    if (mRagdollInstance)
        mRagdollInstance->setEntityMotionFlag200(set);
}

void InstanceSet::clearFlag400000(bool clear) {
    if (mCharacterController)
        mCharacterController->clearFlag400000(clear);
    for (auto& set : mRigidBodySets)
        set.clearFlag400000(clear);
    for (auto* body : mList)
        body->clearFlag400000(clear);
    if (mRagdollInstance)
        mRagdollInstance->clearFlag400000(clear);
}

void InstanceSet::setFixed(Fixed fixed) {
    const bool is_fixed = bool(fixed) | _24.isOn(0x200000);
    fixed = Fixed{is_fixed};
    const auto preserve_velocities = PreserveVelocities{mFlags.isOff(Flag::_800)};
    if (mCharacterController)
        mCharacterController->setFixed(fixed, preserve_velocities);
    for (auto& set : mRigidBodySets)
        set.setFixed(fixed, preserve_velocities);
    for (auto* body : mList)
        body->setFixed(fixed, preserve_velocities);
    if (mRagdollInstance)
        mRagdollInstance->setFixed(fixed, preserve_velocities);
    mFlags.change(Flag::Fixed, is_fixed);
}

void InstanceSet::updateMotionTypeRelatedFlags() {
    for (auto& set : mRigidBodySets)
        set.updateMotionTypeRelatedFlags();
    for (auto* body : mList)
        body->updateMotionTypeRelatedFlags();
    if (mCharacterController)
        mCharacterController->updateMotionTypeRelatedFlags();
}

void InstanceSet::triggerScheduledMotionTypeChange() {
    for (auto& set : mRigidBodySets)
        set.triggerScheduledMotionTypeChange();
    for (auto* body : mList)
        body->triggerScheduledMotionTypeChange();
    if (mCharacterController)
        mCharacterController->triggerScheduledMotionTypeChange();
}

void InstanceSet::sub_7100FBA508() {
    auto* support_bone = mSupportBone;
    const bool is_ragdoll_active =
        mRagdollInstance &&
        mRagdollInstance->getWorldState() == RagdollInstance::WorldState::AddedToWorld;
    if (!support_bone && !is_ragdoll_active)
        return;
    if (mModelBoneAccessor)
        mModelBoneAccessor->copyModelPoseToHavok(
            ModelBoneAccessor::EnableScale{!is_ragdoll_active});
}

void InstanceSet::addToWorld() {
    for (auto& rb : mRigidBodySets) {
        rb.addToWorld();
    }

    for (auto& body : mList) {
        body->addToWorld();
    }

    if (mCharacterController != nullptr)
        mCharacterController->addToWorld();
}

void InstanceSet::removeFromWorld() {
    for (auto& set : mRigidBodySets)
        set.removeFromWorld();
    for (auto* body : mList)
        body->removeFromWorld();
    if (mCharacterController)
        mCharacterController->removeFromWorld();
    if (mRagdollInstance)
        mRagdollInstance->removeFromWorld();
}

bool InstanceSet::removeFromWorldAndResetLinks() {
    bool finished = true;
    for (auto& set : mRigidBodySets)
        finished &= set.removeFromWorldAndResetLinks();
    for (auto* body : mList)
        finished &= body->removeFromWorldAndResetLinks();
    if (mCharacterController)
        finished &= mCharacterController->removeFromWorldAndResetLinks();
    if (mRagdollInstance)
        finished &= mRagdollInstance->removeFromWorldAndResetLinks();
    return finished;
}

bool InstanceSet::isRemovedFromWorld() const {
    for (auto& set : mRigidBodySets) {
        if (!set.hasNoRigidBodyWithFlag8(true))
            return false;
    }
    for (auto& body : mList) {
        if (body->isAddedToWorld())
            return false;
        if (body->isAddingBodyToWorld())
            return false;
    }
    if (mCharacterController) {
        if (mCharacterController->isAddedToWorld())
            return false;
        if (mCharacterController->isAddingBodyToWorld())
            return false;
    }
    if (mRagdollInstance) {
        if (mRagdollInstance->isAddedToWorld())
            return false;
        if (mRagdollInstance->isAddingToWorld())
            return false;
    }
    return true;
}

void InstanceSet::enableContactLayer(ContactLayer layer) {
    const auto type = getContactLayerType(layer);
    for (auto& set : mRigidBodySets)
        set.enableContactLayer(layer);
    if (type != ContactLayerType::Entity)
        return;
    if (mRagdollInstance)
        mRagdollInstance->enableContactLayer(layer);
    if (mCharacterController)
        mCharacterController->enableContactLayer(layer);
}

void InstanceSet::disableContactLayer(phys::ContactLayer layer) {
    bool sensor = phys::getContactLayerType(layer) != ContactLayerType::Entity;

    for (auto& rb : mRigidBodySets) {
        rb.disableContactLayer(layer);
    }
    if (sensor)
        return;

    if (mRagdollInstance != nullptr)
        mRagdollInstance->disableContactLayer(layer);

    /// @bug This enables the layer instead of disabling it.
    if (mCharacterController != nullptr)
        mCharacterController->enableContactLayer(layer);
}

void InstanceSet::setContactNone() {
    for (auto& rb : mRigidBodySets) {
        rb.disableAllContactLayers();
    }
    if (mRagdollInstance != nullptr) {
        mRagdollInstance->setContactNone();
    }
    if (mCharacterController != nullptr) {
        mCharacterController->setContactNone();
    }
}

void InstanceSet::resetMotionTypes() {
    const s32 num_sets = mRigidBodySets.size();
    for (s32 i = 0; i < num_sets; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        const s32 num_bodies = mRigidBodySets[i]->getNumRigidBodies();
        for (s32 j = 0; j < num_bodies; ++j) {
            auto& param = set_param->rigid_bodies[j];
            if (auto* body = getRigidBody(i, j))
                body->changeMotionType(param.getMotionType());
        }
    }
    if (mRagdollInstance)
        mRagdollInstance->changeWorldState(RagdollInstance::WorldState::NotAddedToWorld);
}

void* InstanceSet::sub_7100FBAEDC(s32 idx1, s32 idx2) const {
    if (mRigidBodySets.size() <= idx1)
        return nullptr;
    return mRigidBodySets[idx1]->getRigidBody(idx2);
}

void InstanceSet::sub_7100FBB00C(phys::RigidBody* body, phys::RigidBodyParam* param) {
    if (body == nullptr)
        return;

    phys::RigidBodyInstanceParam instance_params;
    param->makeInstanceParam(&instance_params);
    if (instance_params.contact_layer == phys::ContactLayer::SensorCustomReceiver) {
        body->setSensorCustomReceiver(instance_params.receiver_mask, _188[body->isSensor()]);
    } else if (instance_params.groundhit_mask) {
        body->setGroundHitMask(instance_params.contact_layer, instance_params.groundhit_mask);
    } else {
        body->setContactLayerAndGroundHitAndHandler(
            instance_params.contact_layer, instance_params.groundhit, _188[body->isSensor()]);
    }
    body->enableGroundCollision(instance_params.no_hit_ground == 0);
    body->enableWaterCollision(instance_params.no_hit_water == 0);
    body->clearSensorReceiverIgnoredLayer();
}

bool InstanceSet::resetBodyFromParam(RigidBody* body) {
    const s32 num_sets = mRigidBodySets.size();
    for (s32 i = 0; i < num_sets; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        const s32 num_bodies = mRigidBodySets[i]->getNumRigidBodies();
        for (s32 j = 0; j < num_bodies; ++j) {
            if (getRigidBody(i, j) == body) {
                sub_7100FBB00C(body, &set_param->rigid_bodies[j]);
                return true;
            }
        }
    }
    return false;
}

bool InstanceSet::resetBodySetFromParam(RigidBodySet* bodies) {
    for (s32 i = 0; i < mRigidBodySets.size(); ++i) {
        if (mRigidBodySets[i] != bodies)
            continue;

        auto* set_param = mParamSet->getRigidBodySet(i);
        if (!set_param)
            return false;
        const s32 num_bodies = mRigidBodySets[i]->getNumRigidBodies();
        for (s32 j = 0; j < num_bodies; ++j)
            sub_7100FBB00C(getRigidBody(i, j), &set_param->rigid_bodies[j]);
        return true;
    }
    return false;
}

void InstanceSet::resetBodySetsFromParam() {
    const s32 num_sets = mRigidBodySets.size();
    for (s32 i = 0; i < num_sets; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        const s32 num_bodies = mRigidBodySets[i]->getNumRigidBodies();
        for (s32 j = 0; j < num_bodies; ++j)
            sub_7100FBB00C(getRigidBody(i, j), &set_param->rigid_bodies[j]);
    }
}

bool InstanceSet::containsRigidBody(RigidBody* body) const {
    for (auto& set : mRigidBodySets) {
        for (s32 i = 0, n = set.getNumRigidBodies(); i < n; ++i) {
            if (set.getRigidBody(i) == body)
                return true;
        }
    }
    for (auto* other : mList) {
        if (other == body)
            return true;
    }
    return false;
}

bool InstanceSet::hasActiveBody() const {
    for (auto& rb : mRigidBodySets) {
        if (rb.hasActiveEntityBody())
            return true;
    }
    for (auto* body : mList) {
        if (!body->hasFlag(RigidBody::Flag::IsSensor) && body->isActive())
            return true;
    }
    if (mRagdollInstance && mRagdollInstance->isAddedToWorld())
        return true;
    return false;
}

bool InstanceSet::hasRagdollContactPointInfo() const {
    auto* info = mRagdollContactPointInfo;
    if (!info)
        return false;
    if (info->getNumContactPoints() == 0)
        return false;
    auto it = info->begin();
    return it.isValid();
}

RigidBodySet* InstanceSet::findRigidBodySet(const sead::SafeString& name) {
    s32 idx = findRigidBodySetIdx(name);
    return idx >= 0 ? mRigidBodySets[idx] : nullptr;
}

s32 InstanceSet::findRigidBodySetIdx(const sead::SafeString& name) const {
    s32 idx = 0;
    for (const auto& set : mRigidBodySets) {
        if (mRigidBodySets[idx] && name == set.getName())
            return idx;
        idx++;
    }
    return -1;
}

RigidBodySet* InstanceSet::findRigidBodySet(const sead::SafeString& name) const {
    s32 idx = findRigidBodySetIdx(name);
    return idx >= 0 ? mRigidBodySets[idx] : nullptr;
}

RigidBody* InstanceSet::findRigidBody(const sead::SafeString& name) const {
    for (auto& rb : mRigidBodySets) {
        RigidBody* p = rb.findBodyByHavokName(name);
        if (p != nullptr)
            return p;
    }
    return nullptr;
}

RigidBody* InstanceSet::findRigidBody(const sead::SafeString& set_name,
                                      const sead::SafeString& name) const {
    const auto* set = findRigidBodySet(set_name);
    if (!set)
        return nullptr;
    return set->findBodyByHavokName(name);
}

RigidBody* InstanceSet::findRigidBody(const sead::SafeString& set_name,
                                      const sead::SafeString& name) {
    auto* set = findRigidBodySet(set_name);
    if (!set)
        return nullptr;
    return set->findBodyByHavokName(name);
}

s32 InstanceSet::findContactPointInfo(const sead::SafeString& name) const {
    s32 idx = 0;
    for (auto& info : mContactPointInfo) {
        if (name == info.getName())
            return idx;
        idx++;
    }
    return -1;
}

s32 InstanceSet::findCollisionInfo(const sead::SafeString& name) const {
    s32 idx = 0;
    for (auto& info : mCollisionInfo) {
        if (name == info.getName())
            return idx;
        idx++;
    }
    return -1;
}

void InstanceSet::sub_7100FBD284(const sead::Matrix34f& mtx) {
    if (mFlags.isOff(Flag::_1))
        return;

    if (mFlags.isOn(Flag::_80000000)) {
        sub_7100FBC890(mtx, true, false);
    } else {
        mFlags.reset(Flag::_8);
        if (mFlags.isOn(Flag::_2))
            setMtxAndScale(mtx, false, false, mScale);
    }
    mFlags.reset(Flag::_80000000);

    if (mRagdollInstance == nullptr)
        return;

    if (mRagdollInstance->getWorldState() == RagdollInstance::WorldState::AddedToWorld)
        sub_7100FBC890(mtx, false, false);
}

void InstanceSet::changeRagdollControllerMaybe(s32 idx) {
    idx = sead::Mathi::max(idx, 0);
    if (idx >= mRagdollControllers.size())
        idx = mRagdollControllers.size() - 1;
    if (_112 != idx)
        mRagdollControllers[idx]->reset();
    _112 = idx;
}

void InstanceSet::sub_7100FBD324(bool on, bool a2) {
    if (on) {
        if (a2 && mFlags.isOn(Flag::_8000) && mFlags.isOff(Flag::_10000) && mClothSet)
            mClothSet->sub_7101218A90();
        mFlags.reset(Flag::_8000);
        mFlags.reset(Flag::_10000);
    } else {
        mFlags.set(Flag::_8000);
        mFlags.change(Flag::_10000, a2);
    }
}

bool InstanceSet::sub_7100FBD390() const {
    return !mClothSet || mClothSet->hasClothWithFlag4();
}

void InstanceSet::sub_7100FBD3EC(bool on) {
    if (mClothSet)
        mClothSet->setFlag8000(on);
}

void InstanceSet::sub_7100FBD410(const sead::Vector3f& value) {
    if (mClothSet)
        mClothSet->set64(value);
}

void InstanceSet::requestSuspendGravity(u8 type) {
    for (auto& set : mRigidBodySets)
        set.requestSuspendGravity(type);
    for (auto* body : mList)
        body->requestSuspendGravity(type);
}

void InstanceSet::sub_7100FBD918(RigidBody* body, s32 value) {
    for (auto& link : mLinkMatricesMaybe) {
        if (link.body == body) {
            link._40 = value;
            return;
        }
    }
}

void InstanceSet::sub_7100FBD94C(RigidBody* body, bool a2) {
    for (auto& link : mLinkMatricesMaybe) {
        if (link.body == body) {
            link._44 = a2;
            return;
        }
    }
}

void InstanceSet::sub_7100FBD984(bool a1) {
    for (auto& link : mLinkMatricesMaybe)
        link._44 = a1;
}

void InstanceSet::setModelTranslate(const sead::Vector3f& translate) {
    if (mModelBoneAccessor)
        mModelBoneAccessor->setTranslate(translate);
}

s32 InstanceSet::sub_7100FBDA2C(const sead::SafeString& name) const {
    if (mRagdollBlendWt == nullptr)
        return -1;

    s32 idx = mRagdollBlendWt->findStateIdx(name);
    if (idx >= 0)
        return idx + 2;

    if (name == "full_dynamic") {
        return 1;
    }
    if (name == "full_key_framed") {
        return 0;
    }

    return -1;
}

void InstanceSet::resetRagdollControllerMaybe() {
    const s32 idx = sead::Mathi::clamp(_112, 0, mRagdollControllers.size() - 1);
    mRagdollControllers[idx]->reset();
}

bool InstanceSet::setRagdollFactor(s32 idx, f32 factor) {
    if (idx < 0)
        return false;
    if (idx >= mRagdollControllers.size())
        return false;
    mRagdollControllers[idx]->setFactor(factor);
    return true;
}

bool InstanceSet::setRagdollBoneWeight(s32 idx, s32 bone_idx, f32 weight) {
    if (idx < 0)
        return false;
    if (idx >= mRagdollControllers.size())
        return false;
    mRagdollControllers[idx]->setBoneWeight(bone_idx, weight);
    return true;
}

bool InstanceSet::setRagdollBoneWeight(s32 idx, const sead::SafeString& rigid_name, f32 weight) {
    if (idx < 0)
        return false;
    if (idx >= mRagdollControllers.size())
        return false;
    mRagdollControllers[idx]->setBoneWeight(rigid_name, weight);
    return true;
}

void InstanceSet::setRagdollFrictionScale(f32 scale) {
    if (!mRagdollConfigList || !mRagdollInstance)
        return;

    const s32 num = sead::Mathi::min(mRagdollInstance->getRigidBodies_().size(),
                                     mRagdollConfigList->getBodyParams().size());
    for (s32 i = 0; i < num; ++i) {
        if (auto* body = mRagdollInstance->getRigidBodies_()[i])
            body->setFrictionScale(mRagdollConfigList->getBodyParams()[i].friction_scale.ref() *
                                   scale);
    }
}

void InstanceSet::sub_7100FBDD40(bool on) {
    mFlags.change(Flag::_40000000, on);
    const s32 num = mRagdollInstance->getRigidBodies_().size();
    for (s32 i = 0; i < num; ++i) {
        auto* body = mRagdollInstance->getRigidBodies_()[i];
        if (!body)
            continue;
        body->setFlag40(on);
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }
}

bool InstanceSet::sub_7100FBDE90(RigidBody* body) const {
    if (!body)
        return false;
    if (body->isSensor()) {
        auto* linked_body = body->getLinkedRigidBody();
        if (linked_body && !body->isSensorMotionFlag40000Set())
            return true;
    }
    for (auto& link : mLinkMatricesMaybe) {
        if (link.body == body)
            return true;
    }
    return false;
}

bool InstanceSet::hasLinkMatrix(RigidBody* body) const {
    if (!body)
        return false;
    for (auto& link : mLinkMatricesMaybe) {
        if (link.body == body)
            return true;
    }
    return false;
}

gsys::BoneAccessKey InstanceSet::getLinkBoneKey(RigidBody* body) const {
    if (body) {
        for (auto& link : mLinkMatricesMaybe) {
            if (link.body == body)
                return link.key.getKey();
        }
    }
    return {};
}

// NON_MATCHING: a flag is stored in a register instead of checking for null again
void InstanceSet::setGroupHandler(SystemGroupHandler* handler) {
    for (auto& set : mRigidBodySets)
        set.setSystemGroupHandler(handler);
    for (auto* body : mList) {
        if (!handler || handler->getLayerType() == body->getLayerType())
            body->setSystemGroupHandler(handler);
    }

    if (!handler || handler->getLayerType() == ContactLayerType::Entity) {
        if (mRagdollInstance)
            mRagdollInstance->setSystemGroupHandler(handler);
        if (mCharacterController)
            mCharacterController->setSystemGroupHandler(handler);
    }

    if (!handler) {
        _188[int(ContactLayerType::Entity)] = handler;
        _188[int(ContactLayerType::Sensor)] = handler;
    } else {
        _188[int(handler->getLayerType())] = handler;
    }
}

void InstanceSet::linkGroupHandlerMaybe(SystemGroupHandler* handler, ContactLayerType type) {
    if (handler && handler->getLayerType() != type)
        return;

    for (auto& set : mRigidBodySets)
        set.setSystemGroupHandler(handler, type);
    for (auto* body : mList) {
        if (body->getLayerType() == type)
            body->setSystemGroupHandler(handler);
    }

    if (type == ContactLayerType::Entity) {
        if (mRagdollInstance)
            mRagdollInstance->setSystemGroupHandler(handler);
        if (mCharacterController)
            mCharacterController->setSystemGroupHandler(handler);
    }
    _188[int(type)] = handler;
}

bool InstanceSet::sub_7100FBE184(RigidBody* body) const {
    return body->hasFlag(RigidBody::Flag::_20);
}

s32 InstanceSet::findCharacterFormIndexMaybe(const sead::SafeString& name) const {
    if (!mParamSet->character_controller)
        return -1;
    return mParamSet->character_controller->findFormIdx(name);
}

bool InstanceSet::hasActiveNavMeshCutMaybe() const {
    for (s32 i = 0; i < mNavMeshCuts.size(); ++i) {
        if (mNavMeshCuts[i].isActiveMaybe())
            return true;
    }
    return false;
}

void InstanceSet::sub_7100FC0288(RigidBody* body) {
    if (!body || body->isSensor())
        return;
    for (s32 i = 0; i < mNavMeshCuts.size(); ++i)
        mNavMeshCuts[i].sub_7100F7F430(body->getHkBody());
}

SphereRigidBody* InstanceSet::createSphereRigidBody(SphereParam* param, sead::Heap* heap) {
    auto* body = SphereRigidBody::make(param, heap);
    if (body) {
        if (!param->groundhit_mask)
            body->setSystemGroupHandler(_188[body->isSensor()]);
        body->setUserTag(mUserTag);
        auto* node = new (heap) sead::TListNode<RigidBody*>(body);
        mList.pushBack(node);
    }
    return body;
}

CapsuleRigidBody* InstanceSet::createCapsuleRigidBody(CapsuleParam* param, sead::Heap* heap) {
    auto* body = CapsuleRigidBody::make(param, heap);
    if (body) {
        if (!param->groundhit_mask)
            body->setSystemGroupHandler(_188[body->isSensor()]);
        body->setUserTag(mUserTag);
        auto* node = new (heap) sead::TListNode<RigidBody*>(body);
        mList.pushBack(node);
    }
    return body;
}

BoxRigidBody* InstanceSet::createBoxRigidBody(BoxParam* param, sead::Heap* heap) {
    auto* body = BoxRigidBody::make(param, heap);
    if (body) {
        if (!param->groundhit_mask)
            body->setSystemGroupHandler(_188[body->isSensor()]);
        body->setUserTag(mUserTag);
        auto* node = new (heap) sead::TListNode<RigidBody*>(body);
        mList.pushBack(node);
    }
    return body;
}

CylinderWaterRigidBody* InstanceSet::createCylinderWaterRigidBody(RigidBodyInstanceParam* param,
                                                                  sead::Heap* heap) {
    auto* body = CylinderWaterRigidBody::make(param, heap);
    if (body) {
        if (!param->groundhit_mask)
            body->setSystemGroupHandler(_188[body->isSensor()]);
        body->setUserTag(mUserTag);
        auto* node = new (heap) sead::TListNode<RigidBody*>(body);
        mList.pushBack(node);
    }
    return body;
}

RigidBody* InstanceSet::cloneRigidBody(const RigidBodyFromShape* source, sead::Heap* heap) {
    auto* body = source->clone(heap, nullptr);
    if (body) {
        body->setUserTag(mUserTag);
        auto* node = new (heap) sead::TListNode<RigidBody*>(body);
        mList.pushBack(node);
    }
    return body;
}

void InstanceSet::deleteRigidBody(RigidBody* body) {
    for (auto* node = mList.front(); node; node = mList.next(node)) {
        if (node->mData == body) {
            mList.erase(node);
            delete node->mData;
            delete node;
            return;
        }
    }
}

NavMeshCutMaybe* InstanceSet::getNavMeshCut(s32 idx) {
    if (idx < 0 || idx >= mNavMeshCuts.size())
        return nullptr;
    return &mNavMeshCuts[idx];
}

const sead::Buffer<NavMeshCutMaybe>* InstanceSet::getNavMeshCuts() const {
    return &mNavMeshCuts;
}

bool InstanceSet::initCharacterController(sead::Heap* heap, bool a2) {
    auto* param = mParamSet->character_controller;
    if (!param)
        return false;

    mCharacterFormSet = param->createFormSet(heap);
    if (!mCharacterFormSet)
        return false;

    mCharacterController = param->createController(mName, mCharacterFormSet, _178[0], a2, heap);
    if (!mCharacterController)
        return false;

    if (!param->contact_point_info->isEmpty()) {
        const s32 idx = findContactPointInfo(*param->contact_point_info);
        if (idx >= 0)
            mCharacterController->setContactPointInfo(mContactPointInfo[idx]);
    }

    if (!param->collision_info->isEmpty()) {
        const s32 idx = findCollisionInfo(*param->collision_info);
        if (idx >= 0)
            mCharacterController->setCollisionInfo(mCollisionInfo[idx]);
    }

    if (!sead::Mathf::equalsEpsilon(mScale, 1.0f))
        mCharacterController->setScale(mScale);

    mCharacterController->setUserTag(mUserTag);
    return true;
}

// NON_MATCHING: the address of the setup file path is computed too early
bool InstanceSet::doInitRagdoll(sead::Heap* heap, res::Handle* pack_handle) {
    auto* param = mParamSet->ragdoll;
    if (!param || param->ragdoll_setup_file_path->isEmpty())
        return false;

    mRagdollInstance = new (heap) RagdollInstance(_178[0]);
    mRagdollResHandle = new (heap) res::Handle;

    const sead::FormatFixedSafeString<128> path("Physics/Ragdoll/%s",
                                                param->ragdoll_setup_file_path->cstr());
    loadResource<RagdollResource>(mRagdollResHandle, path, pack_handle, mName, 1);
    return true;
}

bool InstanceSet::initContactInfo(sead::Heap* heap) {
    auto* param = mParamSet->contact_info;
    if (!param)
        return false;

    auto* contact_mgr = System::instance()->getContactMgr();

    const s32 num_contact_point_info = *param->contact_point_info_num;
    if (num_contact_point_info > 0) {
        mContactPointInfo.allocBuffer(num_contact_point_info, heap);
        for (s32 i = 0; i < num_contact_point_info; ++i) {
            const auto& info_param = param->contact_point_info[i];
            const s32 num = *info_param.num;
            const sead::SafeString name = *info_param.name;
            const sead::SafeString type = *info_param.type;
            auto* info = ContactPointInfo::make(heap, num, name, 0, 0, 0);
            contact_mgr->initLayerMasks(info, type);
            info->setDebugOwnerName(mName.cstr());
            mContactPointInfo.pushBack(info);
        }
    }

    const s32 num_collision_info = *param->collision_info_num;
    if (num_collision_info > 0) {
        mCollisionInfo.allocBuffer(num_collision_info, heap);
        for (s32 i = 0; i < num_collision_info; ++i) {
            const auto& info_param = param->collision_info[i];
            const sead::SafeString name = *info_param.name;
            const sead::SafeString type = *info_param.type;
            auto* info = CollisionInfo::make(heap, name);
            contact_mgr->initLayerMasks(info, type);
            info->setDebugOwnerName(mName.cstr());
            mCollisionInfo.pushBack(info);
        }
    }

    return true;
}

bool InstanceSet::initCloth(sead::Heap* heap, const SetupFileOverride* setup_files,
                            res::Handle* pack_handle) {
    auto* param = mParamSet->cloth_set;
    if (!setup_files && !param)
        return false;

    const sead::SafeString setup_file_path =
        setup_files ? setup_files->getClothSetupFilePath() : *param->cloth_setup_file_path;
    if (setup_file_path.isEmpty())
        return false;

    mClothResHandle = new (heap) res::Handle;
    const sead::FormatFixedSafeString<128> path("Physics/Cloth/%s", setup_file_path.cstr());
    mClothRes = loadResource<ClothResource>(mClothResHandle, path, pack_handle, mName, 1);
    if (!mClothRes)
        return false;

    if (mClothRes->getTypeMaybe() != 1)
        return false;

    mClothRes->setSetupFilePath(path);
    mFlags.reset(Flag::Cloth2);
    mFlags.set(Flag::Cloth1);
    return true;
}

bool InstanceSet::initSupportBone(sead::Heap* heap, const SetupFileOverride* setup_files,
                                  res::Handle* pack_handle) {
    finalizeSupportBone();

    auto* param = mParamSet->support_bone;
    if (!setup_files && !param)
        return false;

    const sead::SafeString& setup_file_path = setup_files ?
                                                  setup_files->getSupportBoneSetupFilePath() :
                                                  *param->support_bone_setup_file_path;
    if (setup_file_path.isEmpty()) {
        finalizeSupportBone();
        return false;
    }

    mSupportBoneResHandle = new (heap) res::Handle;
    const sead::FormatFixedSafeString<128> path("Physics/SupportBone/%s", setup_file_path.cstr());
    if (!loadResource<SupportBoneResource>(mSupportBoneResHandle, path, pack_handle, mName, 1)) {
        finalizeSupportBone();
        return false;
    }
    return true;
}

bool InstanceSet::doInitNavMeshCuts(sead::Heap* heap) {
    if (mFlags.isOn(Flag::MapConst))
        return true;

    const s32 num_sets = *mParamSet->use_rigid_body_set_num;
    if (num_sets != mRigidBodySets.size())
        return false;

    s32 num_cuts = 0;
    for (s32 i = 0; i < num_sets; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        if (set_param->getNumRigidBodies() != mRigidBodySets[i]->getNumRigidBodies())
            return false;

        for (s32 j = 0, n = set_param->getNumRigidBodies(); j < n; ++j) {
            if (!getRigidBody(i, j))
                continue;
            if (needsNavMeshCut(set_param->rigid_bodies[j].info.navmesh_val))
                ++num_cuts;
        }
    }

    if (num_cuts == 0)
        return true;

    mNavMeshCutId = NavMeshCutMaybe::generateId();
    mNavMeshCuts.tryAllocBuffer(num_cuts, heap);

    s32 cut_idx = 0;
    for (s32 i = 0, n = *mParamSet->use_rigid_body_set_num; i < n; ++i) {
        auto* set_param = mParamSet->getRigidBodySet(i);
        for (s32 j = 0, m = set_param->getNumRigidBodies(); j < m; ++j) {
            auto* body = getRigidBody(i, j);
            if (!body)
                continue;
            const auto& info = set_param->rigid_bodies[j].info;
            switch (info.navmesh_val) {
            case NavMeshType::DYNAMIC_SILHOUETTE_AND_OBSTACLE:
            case NavMeshType::DYNAMIC_WITHOUT_TOLERANCE:
                mNavMeshCuts[cut_idx++].init(body->getHkBody(), NavMeshCutMaybe::Type::_1,
                                             info.navmesh_val !=
                                                 NavMeshType::DYNAMIC_WITHOUT_TOLERANCE,
                                             info.navmesh_sub_material_val, mNavMeshCutId, mName);
                break;
            case NavMeshType::MATERIAL_PAINT:
            case NavMeshType::MATERIAL_WITHOUT_TOLERANCE:
                mNavMeshCuts[cut_idx++].init(body->getHkBody(), NavMeshCutMaybe::Type::_2,
                                             info.navmesh_val !=
                                                 NavMeshType::MATERIAL_WITHOUT_TOLERANCE,
                                             info.navmesh_sub_material_val, mNavMeshCutId, mName);
                break;
            case NavMeshType::DYNAMIC_OBSTACLE:
                mNavMeshCuts[cut_idx++].init(body->getHkBody(), NavMeshCutMaybe::Type::_3, true,
                                             info.navmesh_sub_material_val, mNavMeshCutId, mName);
                break;
            case NavMeshType::MATERIAL_PAINT_AND_OBSTACLE:
                mNavMeshCuts[cut_idx++].init(
                    body->getHkBody(),
                    info.navmesh_sub_material_val == NavMeshSubMaterial::LiftableByEnemy ?
                        NavMeshCutMaybe::Type::_1 :
                        NavMeshCutMaybe::Type::_0,
                    true, info.navmesh_sub_material_val, mNavMeshCutId, mName);
                break;
            default:
                break;
            }
        }
    }
    return true;
}

int InstanceSet::ParamAccessor::getNumRigidBodies() const {
    return mParam->getNumRigidBodies();
}

RigidBody* InstanceSet::ParamAccessor::createRigidBody(int idx, sead::Heap* heap) const {
    const auto& param = mParam->rigid_bodies[idx];

    if (*param.info.use_entity_shape) {
        auto* linked_body =
            mInstanceSet->findRigidBody(*param.info.link_entity_set, *param.info.link_entity_body);
        if (!linked_body || linked_body->getType() != RigidBody::Type::FromShape)
            return nullptr;
        return param.createEntityShapeBody(
            linked_body, mInstanceSet->getGroupHandler(ContactLayerType::Sensor), heap);
    }

    const auto type = mParam->type_val;
    auto* handler = mInstanceSet->getGroupHandler(getContactLayerType(param.getContactLayer()));
    if (type == RigidBodySetParam::Type::FromResource) {
        auto* body = param.createRigidBody(handler, heap,
                                           RigidBodyParam::CreateFixedBoxWithNoCollision::Yes);
        if (!body)
            return nullptr;
        return body;
    }
    return param.createRigidBody(handler, heap);
}

void InstanceSet::ParamAccessor::makeInstanceParam(int idx, RigidBodyInstanceParam* param) const {
    if (idx < mParam->getNumRigidBodies())
        mParam->rigid_bodies[idx].makeInstanceParam(param);
    else
        param->motion_type = MotionType::Fixed;
    param->system_group_handler =
        mInstanceSet->getGroupHandler(getContactLayerType(param->contact_layer));
}

float InstanceSet::ParamAccessor::getVolume(int idx) const {
    if (idx < mParam->getNumRigidBodies())
        return *mParam->rigid_bodies[idx].info.volume;
    return 1.0f;
}

// NON_MATCHING: the original countOnBit counts the bits of each word
int SupportBoneFilter::filter(BoneBitSet* bones_to_keep, const gsys::ModelUnit& model_unit) {
    bones_to_keep->makeAllZero();
    if (!mResource)
        return 0;

    const s32 num_bones = mResource->getNumBones();
    if (num_bones > 0) {
        const nn::g3d::ResSkeleton* skeleton =
            static_cast<const gsys::ModelNW&>(model_unit).getSkeletonObj()->GetRes();
        for (s32 i = 0; i < num_bones; ++i) {
            // Remove the namespace, if there is one.
            sead::SafeString name = mResource->getBoneName(i).cstr();
            const s32 idx = name.rfindIndex(":");
            if (idx >= 0 && idx < name.calcLength() - 1)
                name = name.cstr() + idx + 1;
            keepBone(bones_to_keep, skeleton, name);
        }
    }

    return bones_to_keep->countOnBit();
}

// NON_MATCHING: ResSkeleton has a different layout and the original setBit has a bounds check
void SupportBoneFilter::keepBone(BoneBitSet* bones_to_keep, const nn::g3d::ResSkeleton* skeleton,
                                 const sead::SafeString& name) const {
    for (s32 i = 0, n = skeleton->GetBoneCount(); i < n; ++i) {
        const sead::SafeString bone_name = skeleton->GetBone(i)->GetName();
        if (name != bone_name || bones_to_keep->isOnBit(i))
            continue;

        bones_to_keep->setBit(i);
        for (s32 parent = skeleton->GetBone(i)->GetParentIndex(); parent != 0xffff;
             parent = skeleton->GetBone(parent)->GetParentIndex()) {
            if (bones_to_keep->isOnBit(parent))
                break;
            bones_to_keep->setBit(parent);
        }
        return;
    }
}

}  // namespace ksys::phys
