#include "Game/Actor/Camera/actCameraAccessor.h"
#include "Game/Actor/Camera/actCamera.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::act {

Camera* CameraAccessor::getCamera() const {
    if (!mAction)
        return nullptr;
    auto* actor = mAction->getActor();
    if (!actor)
        return nullptr;
    return sead::DynamicCast<Camera>(actor);
}

Camera* CameraAccessor::getCameraActor() const {
    if (!mAction)
        return nullptr;
    auto* actor = mAction->getActor();
    if (!actor)
        return nullptr;
    return sead::DynamicCast<Camera>(actor);
}

}  // namespace uking::act
