#include "Game/Actor/AI/aiEnemyNoticeSoundSensitive.h"
#include "Game/Actor/actAwarenessFilters.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

EnemyNoticeSoundSensitive::EnemyNoticeSoundSensitive(const InitArg& arg)
    : EnemyNoticeSoundWithUI(arg) {}

EnemyNoticeSoundSensitive::~EnemyNoticeSoundSensitive() = default;

bool EnemyNoticeSoundSensitive::init_(sead::Heap* heap) {
    return EnemyNoticeSoundWithUI::init_(heap);
}

void EnemyNoticeSoundSensitive::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSoundWithUI::enter_(params);
    mTimer.setRange(5, 7);
}

void EnemyNoticeSoundSensitive::leave_() {
    EnemyNoticeSoundWithUI::leave_();
}

inline bool EnemyNoticeSoundSensitive::isSilent() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;
    act::EnemyNoiseTargetFilter filter(mActor);
    return !awareness->findNext(ksys::act::AwarenessSensorType::Hearing, &filter);
}

void EnemyNoticeSoundSensitive::calc_() {
    const bool is_silent = isSilent();
    if (mTimer.hasEnded() && !is_silent && getCurrentChild()->isChangeable()) {
        mTimer.setRange(5, 7);
        onSoundDetected();
        return;
    }
    mTimer.updateOrReset(is_silent);
    EnemyNoticeSoundWithUI::calc_();
}

void EnemyNoticeSoundSensitive::onSoundDetected() {
    changeToNoticeChildMaybe();
}

void EnemyNoticeSoundSensitive::loadParams_() {
    EnemyNoticeSoundWithUI::loadParams_();
}

}  // namespace uking::ai
