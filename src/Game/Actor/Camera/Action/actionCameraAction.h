#pragma once

#include <xlink2/xlink2Handle.h>
#include "Game/Actor/Camera/actCameraAccessor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraAction : public ksys::act::ai::Action, public act::CameraAccessor {
    SEAD_RTTI_OVERRIDE(CameraAction, ksys::act::ai::Action)
public:
    explicit CameraAction(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool initImpl_(sead::Heap* heap) { return true; }
    virtual void enterImpl_() {}
    virtual void calcImpl_() {}
    virtual void leaveImpl_() {}
    virtual void loadParamsImpl_() {}
    virtual s64 isTalkCamera();
    virtual s32 getSoundListenerMode() { return 0; }
    virtual bool shouldSetCameraFlag4000() { return true; }
    virtual void updateCameraUpVector();
    virtual void updateFramesSinceEvent();

    xlink2::Handle mMoveBackSLinkHandle;
    // static_param at offset 0x40
    const bool* mBowFlag_s{};
    bool _48{};
};

}  // namespace uking::action
