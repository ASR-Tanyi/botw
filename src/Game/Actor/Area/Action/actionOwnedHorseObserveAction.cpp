#include "Game/Actor/Area/Action/actionOwnedHorseObserveAction.h"
#include "Game/Actor/actHorseMgr.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

OwnedHorseObserveAction::OwnedHorseObserveAction(const InitArg& arg) : AreaActionBase(arg) {}

OwnedHorseObserveAction::~OwnedHorseObserveAction() = default;

bool OwnedHorseObserveAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(1, heap))
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorHorse;
    return true;
}

void OwnedHorseObserveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
    mPreviousFlagValue = 0xff;
}

void OwnedHorseObserveAction::loadParams_() {
    getMapUnitParam(&mSaveFlag_m, "SaveFlag");
}

void OwnedHorseObserveAction::calc_() {
    mIsHorseInArea = false;

    bool is_horse_active = false;
    if (auto* horse_mgr = act::HorseMgr::instance()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&horse_mgr->getActiveHorseLink(), &accessor)) {
            if (accessor.isStateSleep()) {
                sendContactLayers();
                return;
            }
            is_horse_active = accessor.isStateCalc();
        }
    }

    if (is_horse_active)
        AreaActionBase::calc_();
    else
        sendContactLayers();

    if (mIsHorseInArea) {
        if (mPreviousFlagValue != 1) {
            ksys::gdt::Manager::instance()->setBool(true, mSaveFlag_m);
            mPreviousFlagValue = 1;
        }
    } else if (mPreviousFlagValue != 0) {
        ksys::gdt::Manager::instance()->setBool(false, mSaveFlag_m);
        mPreviousFlagValue = 0;
    }
}

bool OwnedHorseObserveAction::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* rideable = accessor.getRideable();
    if (!rideable)
        return false;
    if (!rideable->getProcLink().isActiveHorse())
        return false;

    mIsHorseInArea = true;
    return true;
}

}  // namespace uking::action
