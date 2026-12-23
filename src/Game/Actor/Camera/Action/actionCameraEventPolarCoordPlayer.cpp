#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

CameraEventPolarCoordPlayer::CameraEventPolarCoordPlayer(const InitArg& arg)
    : CameraEventPolarCoord(arg), _94(), _100(), _10c(), mTargetLinks(), mTargetMtxs() {}

void CameraEventPolarCoordPlayer::initParams() {
    CameraEventPolarCoord::initParams();
}

void CameraEventPolarCoordPlayer::updateTargetActors() {
    updateTargetActorMtx(0);
    updateTargetActorMtx(1);
    updateTargetActorMtx(2);
}

bool CameraEventPolarCoordPlayer::canStart() {
    updateTargetLinks();
    if (_10c[0] == 1)
        return false;
    if (_10c[1] == 1)
        return false;
    return _10c[2] != 1;
}

void CameraEventPolarCoordPlayer::acquireSelectedTargetLink(
    const ksys::act::ActorLinkConstDataAccess* accessor) {
    if (accessor && accessor->hasProc())
        accessor->linkAcquire(&mTargetLinks[_1d8]);
}

}  // namespace uking::action
