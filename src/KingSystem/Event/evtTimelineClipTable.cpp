#include "KingSystem/Event/evtTimelineClipTable.h"

namespace ksys::evt {

TimelineClipTable::TimelineClipTable() {
    for (s32 i = 0; i < mTimelines.size(); ++i)
        mTimelines[i].id = i;
}

TimelineClipTable::Timeline* TimelineClipTable::allocTimeline() {
    for (s32 i = 0; i < mTimelines.size(); ++i) {
        if (!mTimelines[i].used) {
            mTimelines[i].used = true;
            mTimelines[i].time = 0.0;
            return &mTimelines[i];
        }
    }
    return nullptr;
}

void TimelineClipTable::removeClips(Timeline* timeline, bool free_timeline) {
    for (s32 i = 0; i < mClips.size(); ++i) {
        auto& clip = mClips[i];
        if (clip.timeline_id >= 0 && clip.timeline_id == timeline->id)
            clip.timeline_id = -1;
    }
    if (free_timeline)
        timeline->used = false;
}

s32 TimelineClipTable::addClip(const Timeline& timeline, const ClipInfo& info) {
    for (s32 i = 0; i < mClips.size(); ++i) {
        if (mClips[i].timeline_id < 0) {
            const s32 timeline_id = timeline.id;
            mClips[i].info.start_time = info.start_time;
            mClips[i].info.duration = info.duration;
            mClips[i].timeline_id = timeline_id;
            return i;
        }
    }
    return -1;
}

void TimelineClipTable::removeClip(s32 idx) {
    auto& clip = mClips[idx];
    if (clip.timeline_id >= 0)
        clip.timeline_id = -1;
}

f32 TimelineClipTable::getClipTime(s32 idx) const {
    const auto& clip = mClips[idx];
    if (clip.timeline_id < 0)
        return -1.0;
    return mTimelines[clip.timeline_id].time - clip.info.start_time;
}

f32 TimelineClipTable::getClipDuration(s32 idx) const {
    if (mClips[idx].timeline_id < 0)
        return 0.0;
    return mClips[idx].info.duration;
}

}  // namespace ksys::evt
