#include "KingSystem/ActorSystem/Awareness/actAwarenessMiscUtils.h"
#include <utility/aglParameter.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"

namespace ksys::act {

DetectedAwarenessSource* DetectedAwarenessSources::findNext(AwarenessFilter* filter) const {
    s32 i = filter->mIndex + 1;
    for (const s32 num_sources = size(); i < num_sources; ++i) {
        auto* source = get(i);
        filter->mIndex = i;
        if (filter->isMatch(&source->source))
            return get(i);
    }
    return nullptr;
}

u32 calcAwarenessHash(const sead::SafeString& key) {
    return agl::utl::ParameterBase::calcHash(key);
}

void Awareness::Unk1::calc() {
    s32 cost = 0;
    while (auto* task = first) {
        task->process();
        task->mState = AwarenessTask::State::Done;

        cost += first->mCost;
        popFront();
        if (cost >= 8)
            break;
    }

    if (!first)
        last = nullptr;
}

void Awareness::Unk1::finalize() {
    while (first)
        popFront();
    last = nullptr;
}

void Awareness::Unk1::add(AwarenessTask* task) {
    if (first)
        last->mNext = task;
    else
        first = task;
    last = task;
    task->mState = AwarenessTask::State::Queued;
}

void Awareness::Unk1::remove(AwarenessTask* task) {
    if (!first)
        return;

    if (first == task) {
        first = task->mNext;
        if (last == task)
            last = nullptr;
    } else {
        auto* prev = first;
        for (auto* it = prev->mNext; it; it = it->mNext) {
            if (it == task) {
                prev->mNext = task->mNext;
                if (last == task) {
                    last = prev;
                    break;
                }
            }
            prev = it;
        }
    }
    task->mNext = nullptr;
    task->mState = AwarenessTask::State::Idle;
}

}  // namespace ksys::act
