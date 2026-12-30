#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class PlayASForDemo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PlayASForDemo, ksys::act::ai::Action)
public:
    explicit PlayASForDemo(const InitArg& arg);
    ~PlayASForDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// @return the current frame of the event, or a negative value.
    virtual f32 getSyncFrame() const;
    virtual bool shouldSyncFrame() const { return false; }
    /// @return an empty string if the actor does not have the animation.
    virtual const sead::SafeString& getASName() const;
    virtual const sead::SafeString& getASNameUnchecked() const { return mASName_d; }
    virtual void playDemoAS();

    void initBaseMtx();
    void applyAnimDrivenMotion();
    void applyAnimDrivenMotionForDemo();

    s32 getAnimeDrivenSettings() const {
        const s32 settings = *mIsEnabledAnimeDriven_d;
        return settings != -1 ? settings : *mAnimeDrivenSettings_s;
    }
    s32 getSeqBank() const;
    s32 getTargetIndex() const;
    f32 getMorphingFrame() const;

    // static_param at offset 0x20
    const int* mAnimeDrivenSettings_s{};
    // dynamic_param at offset 0x28
    int* mTargetIndex_d{};
    // dynamic_param at offset 0x30
    int* mSeqBank_d{};
    // dynamic_param at offset 0x38
    int* mIsEnabledAnimeDriven_d{};
    // dynamic_param at offset 0x40
    int* mClothWarpMode_d{};
    // dynamic_param at offset 0x48
    float* mMorphingFrame_d{};
    // dynamic_param at offset 0x50
    bool* mIsIgnoreSame_d{};
    // dynamic_param at offset 0x58
    sead::SafeString mASName_d{};
    ksys::act::CCAccessor mCCAccessor;
    bool mHasBaseMtx = false;
    bool mIsMotionTypeSaved = false;
    sead::Matrix34f mBaseMtx;
    s32 mSlot = 0;
    bool _a8 = false;
};

}  // namespace uking::action
