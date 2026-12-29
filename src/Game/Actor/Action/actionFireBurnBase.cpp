#include "Game/Actor/Action/actionFireBurnBase.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

FireBurnBase::FireBurnBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FireBurnBase::~FireBurnBase() = default;

bool FireBurnBase::init_(sead::Heap* heap) {
    if (*mInitBurnState_m) {
        if (auto* chemical = mActor->getChemicalStuff())
            chemical->ignite(false, 2, false, true, false);
    }
    return true;
}

void FireBurnBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mChemicalRigidOn_s)
        ksys::act::addBodyGroupToWorld(mActor, act::getStr_Chemical());
    setBurning(isBurning());
}

void FireBurnBase::leave_() {
    setBurning(isBurning());
}

void FireBurnBase::loadParams_() {
    getStaticParam(&mChemicalRigidOn_s, "ChemicalRigidOn");
    getMapUnitParam(&mInitBurnState_m, "InitBurnState");
}

void FireBurnBase::calc_() {
    const bool burning = isBurning();
    if (burning != bool(mIsBurning))
        setBurning(burning);
}

bool FireBurnBase::handleMessage_(const ksys::Message* message) {
    auto* chemical = mActor->getChemicalStuff();
    if (message->getType() == ksys::MessageType(0x800002b)) {
        chemical->ignite(false, 2, false, true, false);
        setBurning(true);
        return true;
    }
    if (message->getType() == ksys::MessageType(0x800002c)) {
        chemical->sub_7100D90B78();
        setBurning(false);
        return true;
    }
    return false;
}

}  // namespace uking::action
