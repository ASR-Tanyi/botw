#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Detects sources within a sphere.
class AwarenessWorrySensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessWorrySensor, AwarenessSensor)
public:
    AwarenessWorrySensor() : AwarenessSensor(AwarenessSensorType::Worry) {}

    bool getActualParam(AwarenessSensorParam* param) const override;
    bool getParam(AwarenessSensorParam* param) const override;
    bool setParam(const AwarenessSensorParam* param) override;
    void detect(AwarenessSource* source, const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos,
                const sead::Vector3f& source_pos, f32 level, bool a8) override;
    f32 getRange() const override { return mRange; }

    void set(f32 range) { mRange = range; }

private:
    /* 0x54 */ f32 mRange = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessWorrySensor, 0x58);

}  // namespace ksys::act
