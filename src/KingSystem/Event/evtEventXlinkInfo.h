#pragma once

namespace ksys::evt {

class Event;

// TODO: incomplete
class EventXlinkInfo {
public:
    virtual ~EventXlinkInfo();

    // 0x0000007100dc96a0
    void onEventStart(Event* event);
    // 0x0000007100dc9780
    void reset();
};

}  // namespace ksys::evt
