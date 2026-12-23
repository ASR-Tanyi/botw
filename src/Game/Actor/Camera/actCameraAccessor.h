#pragma once

namespace ksys::act::ai {
class ActionBase;
}

namespace uking::act {

class Camera;

/// Gives actions and AIs of a camera actor access to the camera.
class CameraAccessor {
public:
    explicit CameraAccessor(ksys::act::ai::ActionBase* action);
    virtual ~CameraAccessor() {}

    Camera* getCamera() const;
    // This is identical to getCamera.
    Camera* getCameraActor() const;

protected:
    ksys::act::ai::ActionBase* mAction;
};

}  // namespace uking::act
