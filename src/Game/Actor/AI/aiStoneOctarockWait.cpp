#include "Game/Actor/AI/aiStoneOctarockWait.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

StoneOctarockWait::StoneOctarockWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StoneOctarockWait::~StoneOctarockWait() = default;

bool StoneOctarockWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StoneOctarockWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mGuardEndTime_s;
    mGuardEndTimer.setRange(time, time);
    mGuardEndTimer.reset();
    if (mActor->getRootAi()->testFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        startGuard();
        changeChild("ガード待機", params);
    } else if (isTerrorDetected()) {
        startGuard();
        changeChild("高速ガード開始", params);
    } else {
        changeChild("通常", params);
    }
}

void StoneOctarockWait::leave_() {
    endGuard();
}

inline bool StoneOctarockWait::isTerrorDetected() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;
    auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Terror);
    if (!sensor || sensor->getSources().size() < 1)
        return false;
    auto* source = sensor->getSources().get(0);
    return source && source->_a4 >= *mNoticeTerrorLevel_s;
}

inline bool StoneOctarockWait::canBeDamaged() const {
    return act::isSlowTimeMaybe() || !mActor->getConnectedCalcChild();
}

inline void StoneOctarockWait::startGuard() {
    auto* mgr = mActor->getDamageMgr();
    if (!_48.mDamageManager)
        mgr->addDamageCallback(4, &_48);
}

inline void StoneOctarockWait::endGuard() {
    mActor->getDamageMgr()->removeDamageCallback(&_48);
}

void StoneOctarockWait::calc_() {
    if (isCurrentChild("ガード開始") || isCurrentChild("高速ガード開始")) {
        _48._24 = !canBeDamaged();
    } else {
        _48._24 = true;
    }
    mGuardEndTimer.updateOrReset(!isTerrorDetected());

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("高速ガード開始")) {
            startGuard();
            changeChild("ガード待機");
        } else if (isCurrentChild("ガード待機")) {
            endGuard();
            changeChild("ガード終了");
        } else if (isCurrentChild("ガード終了")) {
            changeChild("通常");
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("通常") || isCurrentChild("ガード終了")) {
            if (isTerrorDetected()) {
                startGuard();
                changeChild("高速ガード開始");
            }
        } else if (isCurrentChild("ガード待機") && mGuardEndTimer.hasEnded()) {
            endGuard();
            changeChild("ガード終了");
        }
    }
}

bool StoneOctarockWait::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003) &&
        (isCurrentChild("ガード開始") || isCurrentChild("高速ガード開始"))) {
        _48._24 = false;
    }
    return false;
}

void StoneOctarockWait::loadParams_() {
    getStaticParam(&mGuardEndTime_s, "GuardEndTime");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
}

bool StoneOctarockWait::isChangeable() const {
    return getCurrentChild()->isChangeable() && isCurrentChild("通常");
}

}  // namespace uking::ai
