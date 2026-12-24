#include "Game/Actor/Action/actionMsg2CameraKeepState.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

Msg2CameraKeepState::Msg2CameraKeepState(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool Msg2CameraKeepState::oneShot_() {
    ksys::act::ActorLinkConstDataAccess camera;
    act::acquireCameraActor_0(&camera);
    if (camera.hasProc())
        sendMessage(*camera.getMessageTransceiverId(), ksys::MessageType(0x880000a), nullptr);
    return true;
}

}  // namespace uking::action
