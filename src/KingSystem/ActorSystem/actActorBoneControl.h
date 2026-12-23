#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBoneControl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class ActorBoneControl {
public:
    ActorBoneControl();

    void finalize();
    void initBones();
    void calc();
    void pause();
    void resume();
    void pauseAndReset(bool reset_angles);
    void setRotSpeedMaybe(f32 speed);

    BoneControl* getControl() const { return mControl; }

private:
    BoneControl* mControl = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorBoneControl, 8);

/// @return null if the actor doesn't have any spine controller.
BoneControlSpine* getBoneControlSpine(ActorBoneControl* control);
/// @return false if the actor doesn't have any bone controller.
bool getNeckBaseOffset(sead::Vector3f* offset, const ActorBoneControl* control);

}  // namespace ksys::act
