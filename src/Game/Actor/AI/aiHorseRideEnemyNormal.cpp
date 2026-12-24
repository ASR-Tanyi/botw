#include "Game/Actor/AI/aiHorseRideEnemyNormal.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

HorseRideEnemyNormal::HorseRideEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

HorseRideEnemyNormal::~HorseRideEnemyNormal() = default;

bool HorseRideEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void HorseRideEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void HorseRideEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
    mTerritoryArea = mTerritoryArea_s;
    if (auto* awareness = mActor->getAwareness())
        awareness->setSensorScale(ksys::act::AwarenessSensorType::Sight, *mSightAwarenessScale_s);
}

void HorseRideEnemyNormal::calc_() {
    EnemyNormal::calc_();
    if (isCurrentChild("プレイヤー発見")) {
        const auto& target_pos = getEnemyTargetPos(mActor);
        getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
    }
}

void HorseRideEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mSightAwarenessScale_s, "SightAwarenessScale");
}

void HorseRideEnemyNormal::resetAwarenessRange() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;
    awareness->setAllSensorScales(1);
    awareness->setSensorScale(ksys::act::AwarenessSensorType::Sight, *mSightAwarenessScale_s);
}

void HorseRideEnemyNormal::enlargeAwarenessRange() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;
    awareness->setAllSensorScales(*mEnlargeAwnRatio_s);
    awareness->setSensorScale(ksys::act::AwarenessSensorType::Sight,
                              sead::Mathf::max(*mEnlargeAwnRatio_s, *mSightAwarenessScale_s));
}

void HorseRideEnemyNormal::getNoticeResponse(NoticeResponse* response, s32 idx) {
    if (getNoticeType(idx) == NoticeType::ActiveAlly)
        response->type = NoticeType::None;
    else
        EnemyNormal::getNoticeResponse(response, idx);
}

void HorseRideEnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) {
    if (getNoticeType(idx) == NoticeType::ActiveAlly)
        response->type = NoticeType::None;
    else
        EnemyNormal::getNoticeResponseOnChildEnd(response, idx);
}

}  // namespace uking::ai
