#include "Game/Actor/actBeamBase.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Effect/eftUtil.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBeam.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

BeamBase::BeamBase(const CreateArg& arg) : DynamicActor(arg) {
    mSource.bone.reset();
}

BeamBase::~BeamBase() {
    ;
}

void BeamBase::onPreDeleteStart_(PrepareArg& arg) {}

void BeamBase::onEnterDelete_() {
    DynamicActor::onEnterDelete_();
    ksys::xlink::fadeHandle(mTailSLink, 0);
}

void BeamBase::onEnterSleep_() {
    DynamicActor::onEnterSleep_();
    ksys::xlink::fadeHandle(mTailSLink, 0);
}

inline void BeamBase::syncCollisionGroupWithOwner() {
    auto* physics = mPhysics;
    if (!physics)
        return;

    if (mOwnerLink.hasProc()) {
        physics->setGroupHandler(
            getActorGroupHandler(&mOwnerLink, ksys::phys::ContactLayerType::Entity));
        physics->setGroupHandler(
            getActorGroupHandler(&mOwnerLink, ksys::phys::ContactLayerType::Sensor));
    } else {
        physics->setGroupHandler(nullptr);
    }
}

void BeamBase::onEnterCalcInit() {
    DynamicActor::onEnterCalcInit();
    emitTailEffects();
    syncCollisionGroupWithOwner();
}

void BeamBase::preCalc() {
    if (mBeamFlags.isOn(BeamFlag::SyncCollisionGroup)) {
        syncCollisionGroupWithOwner();
        mBeamFlags.reset(BeamFlag::SyncCollisionGroup);
    }
    DynamicActor::preCalc();
}

void BeamBase::setOwnerAndCollisionGroup(ksys::act::Actor* owner) {
    auto* physics = mPhysics;
    auto* owner_physics = owner->getPhysics();
    if (physics && owner_physics) {
        physics->setGroupHandler(
            owner_physics->getGroupHandler(ksys::phys::ContactLayerType::Entity));
        physics->setGroupHandler(
            owner_physics->getGroupHandler(ksys::phys::ContactLayerType::Sensor));
    }
    mOwnerLink.acquire(owner, false);
}

ksys::act::Actor* BeamBase::m48() {
    if (mAttackerLink.hasProc())
        return sead::DynamicCast<ksys::act::Actor>(mAttackerLink.getProc(nullptr, nullptr));
    return DynamicActor::m48();
}

void BeamBase::postCalc() {
    DynamicActor::postCalc();
}

void BeamBase::updateMtxFromPhysics() {
    updateFromSource();
    DynamicActor::updateMtxFromPhysics();
}

void BeamBase::updateFromSource() {
    updateTailPosFromSource();
    updateTailEffect();
}

void BeamBase::updateTailPosFromSource() {
    sead::Matrix34f mtx;
    if (calcSourceMtx(&mtx))
        mtx.getTranslation(mTailPos);
}

void BeamBase::updateTailEffect() {
    sead::Vector3f front_pos;
    getFrontPos(&front_pos);
    updateTailEffect(front_pos, sead::Vector3f(mTailPos));
}

void BeamBase::setTailPos(const sead::Vector3f& pos) {
    ksys::xlink::fadeHandle(mTailELink);
    mTailELink = ksys::eft::searchAndEmitELink(this, "Tail");
    mTailPos = pos;
    mSource.bone.reset();
}

// NON_MATCHING: branching
bool BeamBase::calcSourceMtx(sead::Matrix34f* mtx) {
    auto* source = sead::DynamicCast<ksys::act::Actor>(mSource.bone.link.getProc(nullptr, nullptr));
    if (!source)
        return false;

    const auto& key = mSource.bone.key.getKey();
    if (key.isValid()) {
        auto* model = source->getModel();
        if (!model)
            return false;
        model->getUnits()
            .unsafeAt(key.model_unit_index)
            ->mModelUnit->getBoneWorldMatrix(mtx, key.bone_index);
        for (s32 i = 0; i < 3; ++i) {
            sead::Vector3f base;
            mtx->getBase(base, i);
            base.normalize();
            mtx->setBase(i, base);
        }
        sead::Vector3f pos;
        pos.setRotated(*mtx, mSource.offset);
        (*mtx)(0, 3) = pos.x + (*mtx)(0, 3);
        (*mtx)(1, 3) = pos.y + (*mtx)(1, 3);
        (*mtx)(2, 3) = pos.z + (*mtx)(2, 3);
    } else {
        *mtx = source->getMtx();
        sead::Vector3f pos;
        pos.setRotated(*mtx, mSource.offset);
        (*mtx)(0, 3) = pos.x + (*mtx)(0, 3);
        (*mtx)(1, 3) = pos.y + (*mtx)(1, 3);
        (*mtx)(2, 3) = pos.z + (*mtx)(2, 3);
    }
    return true;
}

void BeamBase::setSource(ksys::act::Actor* source, const sead::SafeString& bone_name) {
    auto lock = sead::makeScopedLock(mSource.cs);
    mSource.bone.set(source, bone_name);
}

void BeamBase::setSource(ksys::act::Actor* source, const sead::SafeString& bone_name,
                         const sead::Vector3f& offset) {
    auto lock = sead::makeScopedLock(mSource.cs);
    mSource.bone.set(source, bone_name);
    mSource.offset = offset;
}

void BeamBase::setSource(const ksys::act::ActorLinkConstDataAccess& accessor,
                         ksys::act::Actor* source, const sead::SafeString& bone_name) {
    if (auto* beam = sead::DynamicCast<BeamBase>(accessor.getActor()))
        beam->setSource(source, bone_name);
}

void BeamBase::setLength(const ksys::act::ActorLinkConstDataAccess& accessor, f32 length) {
    auto* beam = sead::DynamicCast<BeamBase>(accessor.getActor());
    if (!beam)
        return;
    auto lock = sead::makeScopedLock(beam->mSource.cs);
    beam->mSource.length = length;
}

void BeamBase::requestCollisionGroupSyncMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* beam = sead::DynamicCast<BeamBase>(accessor.getActor());
    if (beam)
        beam->mBeamFlags.set(BeamFlag::SyncCollisionGroup);
}

s32 BeamBase::getBeamLevel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* beam = sead::DynamicCast<BeamBase>(accessor.getActor());
    if (!beam)
        return 0x1ff;
    return beam->getParam()->getRes().mGParamList->getBeam()->mBeamLevel.ref();
}

}  // namespace uking::act
