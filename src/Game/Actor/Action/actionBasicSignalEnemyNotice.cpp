#include "Game/Actor/Action/actionBasicSignalEnemyNotice.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BasicSignalEnemyNotice::BasicSignalEnemyNotice(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void BasicSignalEnemyNotice::calcBasicSigOn() {}

void BasicSignalEnemyNotice::calcBasicSigOff() {}

void BasicSignalEnemyNotice::onBasicSigOff() {}

BasicSignalEnemyNotice::~BasicSignalEnemyNotice() = default;

bool BasicSignalEnemyNotice::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BasicSignalEnemyNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsBasicSigOn = mActor->checkBasicSig();
}

void BasicSignalEnemyNotice::leave_() {
    ksys::act::ai::Action::leave_();
}

void BasicSignalEnemyNotice::loadParams_() {}

void BasicSignalEnemyNotice::onBasicSigOn() {}

void BasicSignalEnemyNotice::calc_() {
    if (mActor->checkBasicSig()) {
        if (!mIsBasicSigOn) {
            onBasicSigOn();
            mIsBasicSigOn = true;
        }
        calcBasicSigOn();
    } else {
        if (mIsBasicSigOn) {
            onBasicSigOff();
            mIsBasicSigOn = false;
        }
        calcBasicSigOff();
    }
}

}  // namespace uking::action
