#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Keeps track of the clips that are being played by event timelines.
class TimelineClipTable {
public:
    struct Timeline {
        f32 time = 0.0;
        s32 id = 0;
        bool used = false;
    };
    KSYS_CHECK_SIZE_NX150(Timeline, 0xc);

    struct ClipInfo {
        f32 start_time;
        f32 duration;
    };

    TimelineClipTable();

    /// @return nullptr if there is no free timeline.
    Timeline* allocTimeline();
    /// Removes all clips of a timeline.
    void removeClips(Timeline* timeline, bool free_timeline);
    /// @return the index of the clip or -1 if the table is full.
    s32 addClip(const Timeline& timeline, const ClipInfo& info);
    void removeClip(s32 idx);
    /// @return the time that has passed since the start of the clip or -1 if the clip does not
    /// exist.
    f32 getClipTime(s32 idx) const;
    /// @return 0 if the clip does not exist.
    f32 getClipDuration(s32 idx) const;

private:
    struct Clip {
        ClipInfo info{};
        s32 timeline_id = -1;
    };
    KSYS_CHECK_SIZE_NX150(Clip, 0xc);

    sead::SafeArray<Timeline, 16> mTimelines;
    sead::SafeArray<Clip, 1024> mClips;
};
KSYS_CHECK_SIZE_NX150(TimelineClipTable, 0x30c0);

}  // namespace ksys::evt
