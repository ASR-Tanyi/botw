#include "KingSystem/ActorSystem/Awareness/actAwarenessMiscUtils.h"
#include <utility/aglParameter.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessJob.h"
#include "KingSystem/ActorSystem/Awareness/actDetectedAwarenessSources.h"

namespace ksys::act {

void DetectedAwarenessSources::add(const sead::Vector3f& a2, AwarenessSource* source,
                                   const sead::Matrix34f& mtx, const sead::Vector3f& velocity,
                                   s32 a5, f32 a6, f32 distance) {
    add(source, a2, mtx, velocity, a5, a6, distance);
}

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

inline void Awareness::Unk1::popFront() {
    auto* job = first;
    first = job->next;
    job->next = nullptr;
}

void Awareness::Unk1::calc() {
    s32 cost = 0;
    while (auto* job = first) {
        job->process();
        job->state = AwarenessDeferredJob::State::Done;

        cost += first->cost;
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

void Awareness::Unk1::add(AwarenessDeferredJob* job) {
    if (first)
        last->next = job;
    else
        first = job;
    last = job;
    job->state = AwarenessDeferredJob::State::Queued;
}

void Awareness::Unk1::remove(AwarenessDeferredJob* job) {
    if (!first)
        return;

    if (first == job) {
        first = job->next;
        if (last == job)
            last = nullptr;
    } else {
        auto* prev = first;
        for (auto* it = prev->next; it; it = it->next) {
            if (it == job) {
                prev->next = job->next;
                if (last == job) {
                    last = prev;
                    break;
                }
            }
            prev = it;
        }
    }
    job->next = nullptr;
    job->state = AwarenessDeferredJob::State::Idle;
}

}  // namespace ksys::act
