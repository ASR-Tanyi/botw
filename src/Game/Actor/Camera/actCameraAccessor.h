#pragma once

namespace ksys::act::ai {
class ActionBase;
}

namespace uking::act {

/// Gives actions and AIs of a camera actor access to the camera.
class CameraAccessor {
public:
    explicit CameraAccessor(ksys::act::ai::ActionBase* action);
    virtual ~CameraAccessor() {}

protected:
    ksys::act::ai::ActionBase* mAction;
};

}  // namespace uking::act
