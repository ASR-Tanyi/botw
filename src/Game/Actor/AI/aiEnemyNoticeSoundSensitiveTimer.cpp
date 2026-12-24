#include "Game/Actor/AI/aiEnemyNoticeSoundSensitiveTimer.h"

namespace uking::ai {

EnemyNoticeSoundSensitiveTimer::EnemyNoticeSoundSensitiveTimer(const InitArg& arg)
    : EnemyNoticeSoundSensitive(arg) {}

EnemyNoticeSoundSensitiveTimer::~EnemyNoticeSoundSensitiveTimer() = default;

bool EnemyNoticeSoundSensitiveTimer::init_(sead::Heap* heap) {
    return EnemyNoticeSoundSensitive::init_(heap);
}

void EnemyNoticeSoundSensitiveTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSoundSensitive::enter_(params);
    mActionTimer.value = *mTimer_s;
}

void EnemyNoticeSoundSensitiveTimer::leave_() {
    EnemyNoticeSoundSensitive::leave_();
}

void EnemyNoticeSoundSensitiveTimer::calc_() {
    EnemyNoticeSoundSensitive::calc_();
    if (isCurrentChild("行動"))
        mActionTimer.update();
}

bool EnemyNoticeSoundSensitiveTimer::isFinished() const {
    return EnemyNoticeSoundSensitive::isFinished() ||
           (getCurrentChild()->isChangeable() && mActionTimer.hasEnded());
}

void EnemyNoticeSoundSensitiveTimer::onSoundDetected() {
    mActionTimer.value = *mTimer_s;
}

void EnemyNoticeSoundSensitiveTimer::loadParams_() {
    EnemyNoticeSoundSensitive::loadParams_();
    getStaticParam(&mTimer_s, "Timer");
}

}  // namespace uking::ai
