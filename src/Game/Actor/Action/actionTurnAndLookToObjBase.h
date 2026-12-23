#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TurnAndLookToObjBase : public PlayerAction {
    SEAD_RTTI_OVERRIDE(TurnAndLookToObjBase, PlayerAction)
public:
    explicit TurnAndLookToObjBase(const InitArg& arg);
    ~TurnAndLookToObjBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // TODO: add the other virtual functions
    virtual void initLookAtParams();

    f32 _20 = 0;
    f32 _24 = 1.5f;
    f32 _28 = 100.0f;
    f32 _2c = 3.0f;
    s32 mObjectId = 0;
    s32 mFaceId = 0;
    sead::Vector3f _38 = sead::Vector3f::zero;
    bool _44 = false;
    bool mIsValid = false;
    sead::SafeString mActorName = "";
    sead::SafeString mUniqueName = "";
    sead::Vector3f _68 = sead::Vector3f::zero;
    // dynamic_param at offset 0x78
    int* mObjectId_d{};
    // dynamic_param at offset 0x80
    int* mFaceId_d{};
    // dynamic_param at offset 0x88
    float* mTurnDirection_d{};
    // dynamic_param at offset 0x90
    bool* mIsValid_d{};
    // dynamic_param at offset 0x98
    sead::SafeString mActorName_d{};
    // dynamic_param at offset 0xa8
    sead::SafeString mUniqueName_d{};
    // dynamic_param at offset 0xb8
    sead::Vector3f* mPosOffset_d{};
    // dynamic_param at offset 0xc0
    sead::Vector3f* mTurnPosition_d{};
};

}  // namespace uking::action
