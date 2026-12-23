#pragma once

#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class CameraEventPolarCoordPlayer : public CameraEventPolarCoord {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoordPlayer, CameraEventPolarCoord)
public:
    explicit CameraEventPolarCoordPlayer(const InitArg& arg);

protected:
    void initParams() override;
    bool canStart() override;
    void updateTargetActors() override;
    void calcActorDir(act::PolarCoord* dir) override;
    const ksys::act::BaseProcLink& getIgnoreCollisionActorLink() override;
    virtual void getFirstActorPos(sead::Vector3f* pos) {}
    virtual void getSecondActorPos(sead::Vector3f* pos) {}
    virtual s32 getTargetActorIdx(s32 idx) { return -1; }
    virtual s32 getIgnoreCollisionActorIdx() { return -1; }
    virtual bool isRefreshCachedActorMtx() { return false; }
    void updateTargetActorMtx(s32 idx);
    void updateTargetLinks();
    void acquireSelectedTargetLink(const ksys::act::ActorLinkConstDataAccess* accessor);

    sead::SafeArray<s32, 3> _94;
    sead::SafeArray<sead::SafeString, 3> _a0;
    sead::SafeArray<sead::SafeString, 3> _d0;
    sead::SafeArray<s32, 3> _100;
    sead::SafeArray<s32, 3> _10c;
    sead::SafeArray<ksys::act::BaseProcLink, 3> mTargetLinks;
    sead::SafeArray<sead::Matrix34f, 3> mTargetMtxs;
    s32 _1d8{};
};

}  // namespace uking::action
