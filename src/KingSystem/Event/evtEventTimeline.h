#pragma once

#include <container/seadBuffer.h>
#include <evfl/TimelineObj.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// An event that is controlled by an event timeline.
class EventTimeline : public Event {
    SEAD_RTTI_OVERRIDE(EventTimeline, Event)
public:
    explicit EventTimeline(const InitArg& arg);
    ~EventTimeline() override;

    f32 getFrameCount() const override;
    s32 getType() const override { return 1; }
    TimelineClipTable::Timeline* getClipTableTimeline() override { return mClipTableTimeline; }
    void m8(s32 command) override;
    void printStatus(sead::BufferedSafeString* status) override;
    /// @return whether the clip is still playing when the timeline ends.
    bool m10(const evfl::ActionArg& arg) override;

    // 0x0000007100dbc91c
    void init_() override;
    // 0x0000007100dbcd40
    void calc_() override;
    void start_() override;
    bool isFinished_() override;
    void createResource() override;
    void m16() override;
    void m17() override;

    s32 getCurrentCutIdx() const;

private:
    // FIXME: figure out what these commands do.
    SEAD_ENUM(Command, _0, _1, _2, _3, _4, _5, _6, _7)

    f32 getCutStartTime(s32 idx) const;
    f32 getCutDuration(s32 idx) const;
    // 0x0000007100dbd1b4
    f32 getSpeedFactor();

    sead::Buffer<evfl::TimelineObj> mTimelines;
    f32 mTime = 0;
    TimelineClipTable::Timeline* mClipTableTimeline = nullptr;
    f32 _640 = -1.0;
    sead::BitFlag16 mCommandFlags;
    s32 _648 = 0;
    bool _64c = true;
    bool _64d = false;
    f32 _650 = 0;
};
KSYS_CHECK_SIZE_NX150(EventTimeline, 0x658);

}  // namespace ksys::evt
