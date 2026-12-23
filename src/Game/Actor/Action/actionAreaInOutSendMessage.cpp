#include "Game/Actor/Action/actionAreaInOutSendMessage.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

AreaInOutSendMessage::AreaInOutSendMessage(const InitArg& arg) : AreaActionBase(arg) {}

AreaInOutSendMessage::~AreaInOutSendMessage() {
    for (auto& actors : mActors)
        actors.freeBuffer();
}

bool AreaInOutSendMessage::init_(sead::Heap* heap) {
    for (auto& actors : mActors)
        actors.tryAllocBuffer(*mBufferNum_s, heap);
    return true;
}

void AreaInOutSendMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
    mCurrentIdx = 0;
    for (auto& actors : mActors) {
        for (auto it = actors.begin(); it.getIndex() != actors.size(); ++it)
            it->reset();
    }
}

void AreaInOutSendMessage::leave_() {
    auto& actors = mActors[mCurrentIdx];
    for (auto it = actors.begin(); it.getIndex() != actors.size(); ++it) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&*it, &accessor);
        onActorLeave(accessor);
    }
}

void AreaInOutSendMessage::loadParams_() {
    getStaticParam(&mBufferNum_s, "BufferNum");
}

void AreaInOutSendMessage::calc_() {
    AreaActionBase::calc_();
}

void AreaInOutSendMessage::preObserve() {
    ++mCurrentIdx;
    if (u32(mCurrentIdx) > 1)
        mCurrentIdx = 0;

    auto& actors = mActors[mCurrentIdx];
    for (auto it = actors.begin(); it.getIndex() != actors.size(); ++it)
        it->reset();
}

bool AreaInOutSendMessage::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (isIgnoredActor(accessor))
        return false;

    auto& actors = mActors[mCurrentIdx];
    for (s32 i = 0, n = actors.size(); i < n; ++i) {
        if (!actors[i].hasProcInCalcState()) {
            accessor.linkAcquire(&actors[i]);
            return false;
        }
    }
    return true;
}

}  // namespace uking::action
