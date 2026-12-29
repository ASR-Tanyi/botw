#include "Game/Actor/AI/aiAssassinMiddleAzitoNoMemberDemo.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// NON_MATCHING: store ordering
AssassinMiddleAzitoNoMemberDemo::AssassinMiddleAzitoNoMemberDemo(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

AssassinMiddleAzitoNoMemberDemo::~AssassinMiddleAzitoNoMemberDemo() = default;

bool AssassinMiddleAzitoNoMemberDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AssassinMiddleAzitoNoMemberDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mNoticeReceiver.reset();
    mDelayTimer.setRange(*mDelayTimeMin_s, *mDelayTimeMax_s);
    mDelayTimer.reset();
    mIsNoticed = false;
    changeChild("待機");
}

// NON_MATCHING: the vtable of the child is loaded earlier in the original
void AssassinMiddleAzitoNoMemberDemo::calc_() {
    auto& timer = mDelayTimer;
    if (mIsNoticed)
        timer.update();
    else if (mNoticeReceiver.isReceived())
        mIsNoticed = true;

    if (isCurrentChild("気づき")) {
        if (_d0 < 0)
            mActor->m93(0, 0.0f);
        else
            _d0 = -1;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (child->isChangeable() && isCurrentChild("待機") && timer.value < 0)
        changeToNoticeChild();
}

void AssassinMiddleAzitoNoMemberDemo::changeToNoticeChild() {
    mActor->m93(4, 0.0f);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000000);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
    _d0 = 20;

    auto& notice = mNoticeReceiver.mPayload.getData();
    ksys::act::ActorLinkConstDataAccess target;
    ksys::act::acquireActor(&notice.target, &target);
    setEnemyTarget(mActor, notice.target, &target.getActorMtx(), nullptr);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(notice.target_pos, "TargetPos", -1);
    changeChild("気づき", &params);
    mNoticeReceiver.reset();
}

bool AssassinMiddleAzitoNoMemberDemo::handleMessage_(const ksys::Message* message) {
    if (isCurrentChild("待機") && !mNoticeReceiver.isReceived())
        return mNoticeReceiver.receive(*message);
    return false;
}

void AssassinMiddleAzitoNoMemberDemo::leave_() {
    mActor->m93(0, 0.0f);
}

void AssassinMiddleAzitoNoMemberDemo::loadParams_() {
    getStaticParam(&mDelayTimeMin_s, "DelayTimeMin");
    getStaticParam(&mDelayTimeMax_s, "DelayTimeMax");
}

}  // namespace uking::ai
