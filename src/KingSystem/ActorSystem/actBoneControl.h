#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBoneControlEyeball.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

/// Makes an actor look at something.
// TODO: incomplete
class BoneControl {
public:
    explicit BoneControl(Actor* actor);

    void finalize();
    void reset();
    void calc();

    void setLookAtPos(const sead::Vector3f& pos);
    void startLookAt();
    void stopLookAt();
    void pause();
    void resume();
    void pauseAndReset(bool reset_angles);

    void setRotSpeedMaybe(f32 speed) {
        mEyeball.mRotSpeedMaybe = speed;
        mSpine.mRotSpeedMaybe = speed;
    }

    BoneControlSpine& getSpine() { return mSpine; }
    BoneControlEyeball& getEyeball() { return mEyeball; }

private:
    Actor* mActor;
    f32 mNeckAndEyeRatio = 1.0;
    f32 mDefaultNeckAndEyeRatio = 1.0;
    BoneControlSpine mSpine;
    BoneControlEyeball mEyeball;
};
KSYS_CHECK_SIZE_NX150(BoneControl, 0x130);

}  // namespace ksys::act
