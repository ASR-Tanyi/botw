#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Hears noises.
class AwarenessHearingSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessHearingSensor, AwarenessSensor)
public:
    AwarenessHearingSensor() : AwarenessSensor(AwarenessSensorType::Hearing) {}

    bool getActualParam(AwarenessSensorParam* param) const override;
    bool getParam(AwarenessSensorParam* param) const override;
    bool setParam(const AwarenessSensorParam* param) override;
    void detect(AwarenessSource* source, const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos,
                const sead::Vector3f& source_pos, f32 level, bool a8) override;
    f32 getRange() const override { return mRange; }

private:
    void set(f32 range, f32 behind_angle_min, f32 behind_angle_max, f32 behind_ratio,
             f32 warn_ratio, f32 notice_ratio) {
        mRange = range;
        mBehindAngleMin = behind_angle_min;
        mBehindAngleMax = behind_angle_max;
        mBehindRatio = behind_ratio;
        mWarnRatio = warn_ratio;
        mNoticeRatio = notice_ratio;
    }

    /* 0x54 */ f32 mRange = 0.0f;
    /* 0x58 */ f32 mBehindAngleMin = 0.0f;
    /* 0x5c */ f32 mBehindAngleMax = 0.0f;
    /* 0x60 */ f32 mBehindRatio = 0.0f;
    /* 0x64 */ f32 mWarnRatio = 0.0f;
    /* 0x68 */ f32 mNoticeRatio = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessHearingSensor, 0x70);

}  // namespace ksys::act
