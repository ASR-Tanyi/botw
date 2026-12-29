#include "Game/Actor/actAreaManagement.h"
#include "Game/Actor/actAreaActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::act {

ksys::act::BaseProc* AreaManagement::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) AreaManagement(arg);
}

inline AreaManagement::AreaManagement(const CreateArg& arg) : Actor(arg) {
    mJobHandlers[0] = nullptr;
    mJobHandlers[1] = nullptr;
}

void AreaManagement::onEnterCalcInit() {
    ksys::act::sub_7100EE2258(mMapObject, false);
    mIsAnythingInAreas = false;
    mIsWatchingNpc = false;
    if (isActorObserverTagWatchingNpc(this)) {
        mIsWatchingNpc = true;
        mTimer = mId % 10;
    }
}

void AreaManagement::onJobPush2_(ksys::act::JobType type) {
    if (type == ksys::act::JobType::Calc2) {
        if (!_843 && !ksys::gfx::sub_7100F3A500())
            _843 = true;

        if (!_843)
            m107();
        else
            updateAreas();

        if (!isSpecialJobType(ksys::act::JobType::Calc2))
            decrementSkipJobPushTimer();
    }
    shouldSkipJobPush(type);
}

static inline bool hasContactPoints(ksys::phys::ContactPointInfo* info) {
    return info && info->getNumContactPoints() != 0 && info->begin().isValid();
}

KSYS_ALWAYS_INLINE inline void AreaManagement::updateAreas() {
    bool should_update = true;
    if (mIsWatchingNpc) {
        // Areas that watch NPCs are only updated every 10 frames.
        if (mTimer != 0 && --mTimer != 0)
            should_update = false;
        else
            mTimer = 10;
    }

    mNumAreas = 0;
    deleteIfPlacementStuff();

    if (!mMapObject)
        return;
    auto* link_data = mMapObject->getLinkData();
    if (!link_data)
        return;

    const bool was_anything_in_areas = mIsAnythingInAreas;
    mIsAnythingInAreas = false;

    bool is_any_area_deleted = false;
    bool is_any_layer_requested = false;
    const s32 num_links = link_data->mLinksOther.links.size();
    ksys::act::ActorLinkConstDataAccess accessor;
    for (s32 i = 0; i < num_links; ++i) {
        const auto& link = link_data->mLinksOther.links[i];
        if (link.type != ksys::map::MapLinkDefType::AreaCol)
            continue;

        auto* object = link.other_obj;
        if (!object)
            continue;

        if (!object->shouldSkipSpawn())
            ++mNumAreas;

        object->getActorWithAccessor(accessor);
        is_any_area_deleted |= accessor.isDeletedOrDeleting();
        is_any_layer_requested |= AreaActor::isContactLayerRequested(accessor);

        auto* collision_info = AreaActor::getCollisionInfoMaybe(accessor);
        if (collision_info && !collision_info->getCollidingBodies().isEmpty()) {
            mIsAnythingInAreas = true;
            continue;
        }

        if (hasContactPoints(AreaActor::getContactPointInfoMaybe(accessor)))
            mIsAnythingInAreas = true;
    }

    if (is_any_area_deleted || !mSpecialJobTypesMaskOverride.isOnBit(2)) {
        m107();
    } else if (is_any_layer_requested) {
        if (mIsAnythingInAreas) {
            if (should_update)
                m107();
        } else if (was_anything_in_areas) {
            m107();
        }
    } else if (mIsAnythingInAreas || was_anything_in_areas) {
        m107();
    }
}

void AreaManagement::postSensorCalc() {
    mActorFlags2Prev = mActorFlags2;
}

bool isActorObserverTagWatchingNpc(ksys::act::Actor* actor) {
    if (actor->getName() != "ActorObserverTag")
        return false;

    auto* root_ai = actor->getRootAi();
    if (!root_ai)
        return false;

    sead::SafeString name;
    root_ai->getMapUnitParam(&name, "ActorName");
    if (name.isEmpty())
        return false;

    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    // This is what the game does, even though the iterator is only valid if this returns true.
    if (info->getActorIter(&iter, name.cstr()))
        return false;

    if (info->hasTag(iter, ksys::act::tags::TypeKokko))
        return true;

    const char* profile = nullptr;
    info->getActorProfile(&profile, iter);
    return profile && sead::SafeString("NPC") == profile;
}

}  // namespace uking::act
