#pragma once

#include <evfl/Flowchart.h>
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// An event that is controlled by an event flowchart.
class EventFlowchart : public Event {
    SEAD_RTTI_OVERRIDE(EventFlowchart, Event)
public:
    explicit EventFlowchart(const InitArg& arg) : Event(arg) { mNumCalcFrames = 0; }
    ~EventFlowchart() override;

    f32 getFrameCount() const override { return mTime; }
    s32 getType() const override { return 0; }

    void init_() override;
    void calc_() override;
    void start_() override;
    bool isFinished_() override;
    void createResource() override;
    void m16() override;
    void m17() override;

private:
    evfl::FlowchartContext mFlowchart;
    s32 mNumCalcFrames;
    f32 mTime = 0;
};
KSYS_CHECK_SIZE_NX150(EventFlowchart, 0x6b8);

}  // namespace ksys::evt
