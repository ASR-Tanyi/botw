#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::game {

/// Keeps track of the actor that is currently talking.
class SpeakerInfo {
public:
    SpeakerInfo();
    virtual ~SpeakerInfo() = default;

    void updatePosition();
    void reset();
    bool isSpeaker(act::Actor* actor) const;
    bool setSpeaker(act::Actor* actor);
    /// @return whether there is a speaker.
    bool getHeadPosition(sead::Vector3f* pos) const;
    /// @return whether there is a speaker.
    bool getPosition(sead::Vector3f* pos) const;

    act::BaseProcLink& getLink() { return mLink; }

private:
    act::BaseProcLink mLink;
    // This is only guessed from the function that is used to get the position.
    sead::Vector3f mHeadPosition;
    sead::Vector3f mPosition;
    mutable sead::CriticalSection mCS;
};
KSYS_CHECK_SIZE_NX150(SpeakerInfo, 0x70);

}  // namespace ksys::game
