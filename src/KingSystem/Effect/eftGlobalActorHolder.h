#pragma once

#include <heap/seadDisposer.h>

namespace ksys::act {
class Actor;
}

namespace ksys::eft {

/// Holds the actor that is used for effects and sounds which do not belong to any other actor.
// TODO: incomplete, figure out what this is called
class GlobalActorHolder {
    SEAD_SINGLETON_DISPOSER(GlobalActorHolder)
    GlobalActorHolder();
    ~GlobalActorHolder();

public:
    act::Actor* getActor() const { return mActor; }

private:
    void* _20[3];
    /* 0x38 */ act::Actor* mActor;
};

}  // namespace ksys::eft
