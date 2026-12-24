#include "Game/Actor/Action/actionConnectIgniteActorASController.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actPartsActorList.h"

namespace uking::action {

ConnectIgniteActorASController::ConnectIgniteActorASController(ksys::act::ai::ActionBase* action)
    : ASController(action) {}

ConnectIgniteActorASController::~ConnectIgniteActorASController() {
    if (!mPartsKey.isEmpty()) {
        if (auto* parts = mAction->getActor()->getPartsActorList())
            parts->removePart(mPartsKey);
    }
}

void ConnectIgniteActorASController::connectCalcChildWhenProcReady() {
    if (mState == State::Waiting && (*mIgniteHandle_d)->isProcReady()) {
        mAction->getActor()->setConnectedCalcChild((*mIgniteHandle_d)->getProc(), false);
        mState = State::Connected;
    }
}

bool ConnectIgniteActorASController::init(sead::Heap* heap) {
    if (!mPartsKey.isEmpty()) {
        auto* parts = mAction->getActor()->getPartsActorList();
        if (parts && !parts->addPart(mPartsKey, heap))
            return false;
    }
    return true;
}

void ConnectIgniteActorASController::enter(ksys::act::ai::InlineParamPack* params) {
    if (mAction->getActor()->getConnectedCalcChild())
        setFailed();
    else
        mState = State::Waiting;
}

void ConnectIgniteActorASController::calc() {
    if (isFinished() || isFailed())
        return;

    switch (mState) {
    case State::Waiting: {
        auto* as_list = mAction->getActor()->getASList();
        if (as_list && as_list->checkEvent(0x45, nullptr, 0, 0,
                                           &ksys::as::ASPlayer::checkTriggerEvent, true)) {
            auto* proc = (*mIgniteHandle_d)->getProc();
            mAction->getActor()->setConnectedCalcChild(proc, false);
            if (!mPartsKey.isEmpty()) {
                if (auto* parts = mAction->getActor()->getPartsActorList()) {
                    if (auto* actor = sead::DynamicCast<ksys::act::Actor>(proc))
                        parts->setPartActor(mPartsKey, actor);
                }
            }
            mState = State::Connected;
        }
        break;
    }
    case State::Connected:
        if (mAction->getActor()->getConnectedCalcChild()) {
            if (*mIgniteHandle_d) {
                ai::attachActorHandleToGrabBoneMaybe(mAction->getActor(), *mIgniteHandle_d,
                                                     *mGrabIdx_s);
            }
            mState = State::Attached;
        } else {
            mState = State::Failed;
        }
        break;
    case State::Attached:
        if (auto* child = mAction->getActor()->getConnectedCalcChild()) {
            if (child->isCalc())
                mState = State::Finished;
        } else {
            mState = State::Failed;
        }
        break;
    case State::Finished:
    case State::Failed:
        break;
    }
}

void ConnectIgniteActorASController::leave() {}

void ConnectIgniteActorASController::loadParams() {
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
}

}  // namespace uking::action
