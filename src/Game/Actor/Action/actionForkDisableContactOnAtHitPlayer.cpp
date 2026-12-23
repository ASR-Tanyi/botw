#include "Game/Actor/Action/actionForkDisableContactOnAtHitPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

ForkDisableContactOnAtHitPlayer::ForkDisableContactOnAtHitPlayer(const InitArg& arg)
    : ForkDisableContact(arg) {}

ForkDisableContactOnAtHitPlayer::~ForkDisableContactOnAtHitPlayer() = default;

bool ForkDisableContactOnAtHitPlayer::init_(sead::Heap* heap) {
    return ForkDisableContact::init_(heap);
}

void ForkDisableContactOnAtHitPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkDisableContact::enter_(params);
}

void ForkDisableContactOnAtHitPlayer::leave_() {
    ForkDisableContact::leave_();
}

void ForkDisableContactOnAtHitPlayer::loadParams_() {
    ForkDisableContact::loadParams_();
}

void ForkDisableContactOnAtHitPlayer::calc_() {
    ForkDisableContact::calc_();
}

bool ForkDisableContactOnAtHitPlayer::shouldKeepContactsEnabled() {
    return ai::checkASAttackEventActive(mActor, nullptr, 0, 0);
}

bool ForkDisableContactOnAtHitPlayer::shouldEnableContacts() {
    if (!act::hasAttackInfo(mActor))
        return false;

    const s32 num = act::getNumAttackInfo(mActor);
    for (s32 i = 0; i < num; ++i) {
        auto* info = act::getAttackInfo(mActor, i);
        if (info && ksys::act::isPlayerProfile(&info->target))
            return true;
    }
    return false;
}

}  // namespace uking::action
