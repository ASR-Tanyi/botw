#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class FreeMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FreeMove, ksys::act::ai::Action)
public:
    explicit FreeMove(const InitArg& arg);
    ~FreeMove() override;

    bool isChangeable() const override { return *mIsChangeable_s; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool initMove(ksys::phys::CharacterController* controller);
    virtual void calcMove(ksys::phys::CharacterController* controller);
    virtual bool isMoveFinished();
    virtual bool isMoveFailed();
    virtual f32 getMoveSpeed();
    virtual void updateMoveSpeed(f32 speed, ksys::phys::CharacterController* controller);
    void setMoveSpeedMaybe(f32 speed);

    f32 _1c;
    f32 _20;
    f32 _24;
    sead::Vector3f mMoveDir;
    ksys::VFRValue mMoveSpeed;
    s32 _40{};
    s32 _44{};
    s32 _48{};
    s32 _4c{};
    s32 _50{};
    s32 _54{};
    s32 _58{};
    // static_param at offset 0x60
    const float* mSpeed_s{};
    // static_param at offset 0x68
    const float* mSpeedAddRate_s{};
    // static_param at offset 0x70
    const float* mAngleSpeed_s{};
    // static_param at offset 0x78
    const bool* mIsChangeable_s{};
    // static_param at offset 0x80
    const bool* mIsIgnoreSameAS_s{};
    // static_param at offset 0x88
    const bool* mAllowPitchRotation_s{};
    // static_param at offset 0x90
    sead::SafeString mASKeyName_s{};
    s32 mPrevState{};
};

}  // namespace uking::action
