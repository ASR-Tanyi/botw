#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

void ActionContext::sendActionMessage(act::BaseProcLink* actor) {
    if (!actor->hasProc())
        return;

    act::ActorLinkConstDataAccess accessor;
    act::acquireActor(actor, &accessor);
    mType = Type::Action;
    Manager::instance()->sendMessage(*accessor.getMessageTransceiverId(), MessageType(0x800006),
                                     this);
}

void ActionContext::sendOneShotActionMessage(act::BaseProcLink* actor) {
    if (!actor->hasProc())
        return;

    act::ActorLinkConstDataAccess accessor;
    act::acquireActor(actor, &accessor);
    mType = Type::OneShotAction;
    Manager::instance()->sendMessage(*accessor.getMessageTransceiverId(), MessageType(0x800008),
                                     this);
}

void ActionContext::setStatus2(const evfl::ActionArg& arg) {
    mStatus = Status::_2;
}

void ActionContext::setStatus1(const evfl::ActionArg& arg) {
    mStatus = Status::_1;
}

void ActionContext::setStatus1ForOneShot(const evfl::ActionArg& arg) {
    mStatus = Status::_1;
}

bool ActionContext::finish(bool x) {
    switch (mStatus) {
    case Status::_2:
        mStatus = Status::_1;
        return true;
    case Status::_4:
        mStatus = Status::_3;
        return true;
    case Status::_6:
    case Status::_8:
        return true;
    default:
        return false;
    }
}

bool ActionContext::cancel() {
    switch (mStatus) {
    case Status::_2:
        mStatus = Status::_1;
        return true;
    case Status::_4:
        mStatus = Status::_3;
        return true;
    case Status::_6:
        mStatus = Status::None;
        return true;
    case Status::_8:
        mStatus = Status::None;
        return true;
    default:
        return false;
    }
}

void ActionContext::resetNumParams() {
    mNumParams = 0;
}

void ActionContext::onReceived() {
    switch (mStatus) {
    case Status::_1:
        mStatus = Status::_3;
        break;
    case Status::_2:
        mStatus = Status::_4;
        break;
    default:
        reset();
        break;
    }
}

void ActionContext::reset() {
    mStatus = Status::None;
    mFlags = 0;
}

void ActionContext::sub_7100DA56C4() {
    switch (mStatus) {
    case Status::None:
    case Status::_5:
        break;
    case Status::_3:
        mStatus = Status::_5;
        break;
    case Status::_4:
        mStatus = Status::_6;
        break;
    default:
        reset();
        break;
    }
}

void ActionContext::onCancelled() {
    if (mStatus == Status::_3)
        mStatus = Status::_7;
    else if (mStatus == Status::_4)
        mStatus = Status::_8;
    else
        mStatus = Status::None;
}

void ActionContext::onFailure() {
    switch (mStatus) {
    case Status::_1:
        mStatus = Status::_7;
        break;
    case Status::_2:
        mStatus = Status::_8;
        break;
    default:
        reset();
        break;
    }
}

}  // namespace ksys::evt
