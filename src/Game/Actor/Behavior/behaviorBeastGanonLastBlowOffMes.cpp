#include "Game/Actor/Behavior/behaviorBeastGanonLastBlowOffMes.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

BeastGanonLastBlowOffMes::BeastGanonLastBlowOffMes(const InitArg& arg)
    : SimpleAtvUnitOpenDlgRnd3(arg) {}

BeastGanonLastBlowOffMes::~BeastGanonLastBlowOffMes() = default;

bool BeastGanonLastBlowOffMes::init_(sead::Heap* heap) {
    if (!SimpleAtvUnitOpenDlgRnd3::init_(heap))
        return false;

    mBoneAccessKey.search(mActor->getModel(), mXZBaseNode_s);
    return true;
}

void BeastGanonLastBlowOffMes::enter() {
    SimpleAtvUnitOpenDlgRnd3::enter();
}

void BeastGanonLastBlowOffMes::calc() {
    SimpleAtvUnitOpenDlgRnd3::calc();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::getPlayerLink(), &accessor);
    if (uking::act::PlayerBase::isGroundForEvent(accessor) && _84)
        startDialogTimer();
}

void BeastGanonLastBlowOffMes::leave() {
    SimpleAtvUnitOpenDlgRnd3::leave();
}

void BeastGanonLastBlowOffMes::loadParams() {
    SimpleAtvUnitOpenDlgRnd3::loadParams();
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mSubsY_s, "SubsY");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mXZBaseNode_s, "XZBaseNode");
}

// FIXME: implement
bool BeastGanonLastBlowOffMes::shouldSuppressDialog() {
    return false;
}

}  // namespace uking::behavior
