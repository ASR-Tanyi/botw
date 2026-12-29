#include "Game/Actor/AI/aiSleepBedRoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SleepBedRoot::SleepBedRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SleepBedRoot::~SleepBedRoot() = default;

bool SleepBedRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SleepBedRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("Wait");
}

void SleepBedRoot::leave_() {
    mAttentionBinder.reset();
}

void SleepBedRoot::calc_() {
    auto* actor = mActor;
    auto* child = getCurrentChild();
    if (mAttentionBinder.isReceived()) {
        ksys::evt::Metadata metadata("Demo007_0");
        mEvent.init(actor, metadata);
        auto* mgr = ksys::evt::Manager::instance();
        const ksys::evt::ManagerMessageType type;
        actor->sendMessage(mgr->getMessageTransceiverId(), ksys::MessageType(int(type)), &mEvent,
                           true);
        mAttentionBinder.reset();
    }
    if (child->isFinished() || child->isFailed() || child->isChangeable())
        return;
}

bool SleepBedRoot::handleMessage_(const ksys::Message* message) {
    if (!mAttentionBinder.isReceived() && isCurrentChild("Wait"))
        return mAttentionBinder.receive(*message);
    return false;
}

void SleepBedRoot::loadParams_() {}

}  // namespace uking::ai
