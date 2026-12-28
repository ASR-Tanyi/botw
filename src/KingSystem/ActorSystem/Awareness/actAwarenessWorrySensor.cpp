#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"

namespace ksys::act {

void AwarenessWorrySensor::detect(AwarenessSource* source, const sead::Vector3f& pos,
                                  const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                                  const sead::Vector3f& base_pos, const sead::Vector3f& source_pos,
                                  f32 level, bool a8) {
    if (level <= 0.0f)
        return;

    const sead::Vector3f center = pos;
    const f32 range = mRange * getRangeScale();
    if ((center - mtx.getTranslation()).length() > range)
        return;

    addCandidate(pos, source, source_mtx, mtx, 2, level);
}

bool AwarenessWorrySensor::getActualParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessWorryParam>(param);
    if (!p)
        return false;
    p->range = mRange * getRangeScale();
    return true;
}

bool AwarenessWorrySensor::getParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessWorryParam>(param);
    if (!p)
        return false;
    p->range = mRange;
    return true;
}

bool AwarenessWorrySensor::setParam(const AwarenessSensorParam* param) {
    auto* p = sead::DynamicCast<const AwarenessWorryParam>(param);
    if (!p)
        return false;
    mRange = p->range;
    return true;
}

}  // namespace ksys::act
