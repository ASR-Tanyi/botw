#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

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

    sead::Matrix34f _64;
    s32 _94{};
    s32 _98{};
    s32 _9c{};
    sead::SafeString _a0{};
    sead::SafeString _b0{};
    sead::SafeString _c0{};
    sead::SafeString _d0{};
    sead::SafeString _e0{};
    sead::SafeString _f0{};
    s32 _100{};
    s32 _104{};
    s32 _108{};
    s32 _10c{};
    s32 _110{};
    s32 _114{};
    ksys::act::BaseProcLink _118;
    bool _125{};
    bool _126{};
    bool _127{};
    ksys::act::BaseProcLink _128;
    bool _135{};
    bool _136{};
    bool _137{};
    ksys::act::BaseProcLink _138;
    bool _145{};
    bool _146{};
    bool _147{};
    void* _148{};
    s32 _150{};
    s32 _154{};
    s32 _158{};
    s32 _15c{};
    s32 _160{};
    s32 _164{};
    s32 _168{};
    s32 _16c{};
    s32 _170{};
    s32 _174{};
    s32 _178{};
    s32 _17c{};
    s32 _180{};
    s32 _184{};
    s32 _188{};
    s32 _18c{};
    s32 _190{};
    s32 _194{};
    s32 _198{};
    s32 _19c{};
    s32 _1a0{};
    s32 _1a4{};
    s32 _1a8{};
    s32 _1ac{};
    s32 _1b0{};
    s32 _1b4{};
    s32 _1b8{};
    s32 _1bc{};
    s32 _1c0{};
    s32 _1c4{};
    s32 _1c8{};
    s32 _1cc{};
    s32 _1d0{};
    s32 _1d4{};
    s32 _1d8{};
};

}  // namespace uking::action
