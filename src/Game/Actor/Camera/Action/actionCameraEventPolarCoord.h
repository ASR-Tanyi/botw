#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraEventPolarCoord : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoord, CameraEvent)
public:
    explicit CameraEventPolarCoord(const InitArg& arg);

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    virtual void initParams() {}
    virtual bool canStart() { return true; }
    virtual void updateTargetActors() {}
    virtual void applyReviseModeMaybe() {}
    virtual f32 getLatitude() { return 0.0f; }
    virtual f32 getLongitude() { return 0.0f; }
    virtual f32 getRadius() { return 10.0f; }
    virtual f32 getFovy() { return 1.5707964f; }
    virtual void getAtPos(sead::Vector3f* pos) {}
    virtual void calcActorDir(act::PolarCoord* dir) {}
    virtual bool isInstant() { return false; }
    virtual f32 getRemainingRate() { return 1.0f; }
    virtual const ksys::act::BaseProcLink& getIgnoreCollisionActorLink();

    sead::Vector3f _4c = sead::Vector3f::zero;
    sead::Vector3f _58 = sead::Vector3f::zero;
    f32 _64 = act::normalizeAngleDeg(0.0f);
    f32 _68 = act::normalizeAngleDeg(0.0f);
    f32 _6c = act::normalizeAngleDeg(0.0f);
    f32 _70 = act::normalizeAngleDeg(0.0f);
    f32 _74{};
    f32 _78{};
    f32 _7c{};
    f32 _80{};
    f32 _84{};
    f32 _88{};
    s32 _8c{};
    bool _90{};
    bool _91 = true;
};

}  // namespace uking::action
