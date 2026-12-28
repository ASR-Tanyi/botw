#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessSensorParam {
    SEAD_RTTI_BASE(AwarenessSensorParam)
public:
    virtual ~AwarenessSensorParam() { ; }
};

class AwarenessSightParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessSightParam, AwarenessSensorParam)
public:
    void set(f32 range_, f32 angle_, f32 far_top_, f32 far_bottom_, f32 near_top_, f32 near_bottom_,
             f32 sub_range_, f32 sub_angle_, f32 sub_far_top_, f32 sub_far_bottom_,
             f32 sub_near_top_, f32 sub_near_bottom_, f32 _38_, f32 _3c_, bool use_far_angle_,
             f32 far_angle_distance_, f32 far_angle_) {
        range = range_;
        angle = angle_;
        far_top = far_top_;
        far_bottom = far_bottom_;
        near_top = near_top_;
        near_bottom = near_bottom_;
        sub_range = sub_range_;
        sub_angle = sub_angle_;
        sub_far_top = sub_far_top_;
        sub_far_bottom = sub_far_bottom_;
        sub_near_top = sub_near_top_;
        sub_near_bottom = sub_near_bottom_;
        _38 = _38_;
        _3c = _3c_;
        use_far_angle = use_far_angle_;
        far_angle_distance = far_angle_distance_;
        far_angle = far_angle_;
    }

    f32 range = 0.0f;
    f32 angle = 0.0f;
    f32 far_top = 0.0f;
    f32 far_bottom = 0.0f;
    f32 near_top = 0.0f;
    f32 near_bottom = 0.0f;
    f32 sub_range = 0.0f;
    f32 sub_angle = 0.0f;
    f32 sub_far_top = 0.0f;
    f32 sub_far_bottom = 0.0f;
    f32 sub_near_top = 0.0f;
    f32 sub_near_bottom = 0.0f;
    f32 _38 = 0.0f;
    f32 _3c = -1.0f;
    bool use_far_angle = false;
    f32 far_angle_distance = 0.0f;
    f32 far_angle = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessSightParam, 0x50);

class AwarenessHearingParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessHearingParam, AwarenessSensorParam)
public:
    void set(f32 range_, f32 behind_angle_min_, f32 behind_angle_max_, f32 behind_ratio_,
             f32 warn_ratio_, f32 notice_ratio_) {
        range = range_;
        behind_angle_min = behind_angle_min_;
        behind_angle_max = behind_angle_max_;
        behind_ratio = behind_ratio_;
        warn_ratio = warn_ratio_;
        notice_ratio = notice_ratio_;
    }

    f32 range = 0.0f;
    /// The levels of sources that are behind the actor are scaled: the scale is behind_ratio for
    /// angles smaller than behind_angle_min and 1 for angles larger than behind_angle_max.
    f32 behind_angle_min = 0.0f;
    f32 behind_angle_max = 0.0f;
    f32 behind_ratio = 0.0f;
    f32 warn_ratio = 0.0f;
    f32 notice_ratio = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessHearingParam, 0x20);

class AwarenessTerrorParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessTerrorParam, AwarenessSensorParam)
public:
    void set(f32 range_, f32 angle_) {
        range = range_;
        angle = angle_;
    }

    f32 range = 0.0f;
    f32 angle = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessTerrorParam, 0x10);

class AwarenessWorryParam : public AwarenessSensorParam {
    SEAD_RTTI_OVERRIDE(AwarenessWorryParam, AwarenessSensorParam)
public:
    f32 range = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessWorryParam, 0x10);

}  // namespace ksys::act
