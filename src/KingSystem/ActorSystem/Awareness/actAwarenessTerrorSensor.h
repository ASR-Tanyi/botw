#pragma once

#include <cmath>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Detects sources that scare the actor.
class AwarenessTerrorSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessTerrorSensor, AwarenessSensor)
public:
    AwarenessTerrorSensor() : AwarenessSensor(AwarenessSensorType::Terror) {}

    bool getActualParam(AwarenessSensorParam* param) const override;
    bool getParam(AwarenessSensorParam* param) const override;
    bool setParam(const AwarenessSensorParam* param) override;
    void detect(AwarenessSource* source, const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos,
                const sead::Vector3f& source_pos, f32 level, bool a8) override;
    f32 getRange() const override { return mRange; }

private:
    void set(f32 range, f32 angle) {
        mRange = range;
        mAngle = angle;
        mAngleCos = std::cos(angle);
    }

    /* 0x54 */ f32 mRange = 0.0f;
    /* 0x58 */ f32 mAngle = 0.0f;
    /* 0x5c */ f32 mAngleCos = 1.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessTerrorSensor, 0x60);

}  // namespace ksys::act
