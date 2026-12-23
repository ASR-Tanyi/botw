#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckParamChange : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NeckParamChange, ksys::act::ai::Behavior)
public:
    explicit NeckParamChange(const InitArg& arg);
    ~NeckParamChange() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void saveSpineParams();
    void calc() override;
    void leave() override;
    void applyBoneControlSpineParams();
    void loadParams() override;

protected:
    struct SpineParams {
        f32 u_limit = 0.0f;
        f32 d_limit = 0.0f;
        f32 l_limit = 0.0f;
        f32 r_limit = 0.0f;
        f32 rot_ratio = 0.0f;
        f32 ret_rot_ratio = 0.0f;
        f32 _18 = 0.0f;
        f32 offset_lr = 0.0f;
        f32 offset_ud = 0.0f;
    };

    const f32* mULimit_s{};
    const f32* mDLimit_s{};
    const f32* mLLimit_s{};
    const f32* mRLimit_s{};
    const f32* mRotRatio_s{};
    const f32* mRetRotRatio_s{};
    const f32* mMinRotate_s{};
    const f32* mMaxRotate_s{};
    const f32* mOffsetLR_s{};
    const f32* mOffsetUD_s{};
    SpineParams mSpineParams;
};
KSYS_CHECK_SIZE_NX150(NeckParamChange, 0xa0);

}  // namespace uking::behavior
