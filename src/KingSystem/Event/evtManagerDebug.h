#pragma once

#include <heap/seadHeap.h>

namespace ksys::evt {

// TODO: incomplete
class EventMgrDebug {
public:
    // 0x00000071012770c4
    explicit EventMgrDebug(sead::Heap* heap);
    virtual ~EventMgrDebug();

    void preCalc();
};

}  // namespace ksys::evt
