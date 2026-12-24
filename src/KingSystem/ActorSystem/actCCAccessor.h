#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {
class CharacterController;
};

namespace ksys::act {

class Actor;

// todo: move?
enum class MotionType {
    Hover = 3,
};

class CCAccessor {
public:
    CCAccessor();
    ~CCAccessor();

    /// Returns null if the actor is null.
    phys::CharacterController* getCharacterController(Actor* actor);

    /// Saves the current motion type so that it can be restored with resetMotionType.
    bool saveMotionType(phys::CharacterController* cc);
    /// Also saves the current motion type.
    /// @return false if there is no character controller.
    bool changeMotionType(phys::CharacterController* cc, MotionType motion_type);
    void resetRigidBodyMotion(Actor* actor);
    void resetMotionType(phys::CharacterController* cc);
    void saveFlags(phys::CharacterController* cc);
    void restoreSavedFlags(phys::CharacterController* cc);

private:
    MotionType mSavedMotionType{};
    u8 mSavedFlagMask{};
    u8 mSavedFlags{};
};

}  // namespace ksys::act
