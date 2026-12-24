#include "Game/Actor/AI/aiHorseRideEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

HorseRideEnemyFindPlayer::HorseRideEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

HorseRideEnemyFindPlayer::~HorseRideEnemyFindPlayer() = default;

bool HorseRideEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void HorseRideEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void HorseRideEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

void HorseRideEnemyFindPlayer::calc_() {
    EnemyBaseFindPlayer::calc_();
    clearBoneControlLookAt(mActor);
    if (getCurrentChild()->isChangeable() && isLostTimerOver())
        setFailed();
}

bool HorseRideEnemyFindPlayer::canReachPos(const sead::Vector3f& pos, bool use_weapon_range) {
    if (auto* info = mActor->getRideInfo()) {
        if (auto* horse = sead::DynamicCast<ksys::act::Actor>(
                info->getMountLink().getProc(nullptr, info->mActor))) {
            auto* character = horse->getNavMeshCharacter();
            const f32 radius = character ? character->getRadius() : 0.0f;
            sead::Vector3f hit_pos;
            return act::checkNavMeshLineOfSightFromActor(horse, pos, &hit_pos, radius, 3.0f);
        }
    }
    return EnemyBaseFindPlayer::canReachPos(pos, false);
}

bool HorseRideEnemyFindPlayer::isOnImpassableGround() {
    if (auto* info = mActor->getRideInfo()) {
        if (auto* horse = sead::DynamicCast<ksys::act::Actor>(
                info->getMountLink().getProc(nullptr, info->mActor))) {
            if (auto* character = horse->getNavMeshCharacter())
                return character->getMaterial() == 0x17;
        }
    }
    return EnemyBaseFindPlayer::isOnImpassableGround();
}

void HorseRideEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
}

}  // namespace uking::ai
