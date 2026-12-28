#include "KingSystem/ActorSystem/Awareness/actAwarenessTerrorSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace ksys::act {

void AwarenessTerrorSensor::detect(AwarenessSource* source, const sead::Vector3f& pos,
                                   const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                                   const sead::Vector3f& base_pos, const sead::Vector3f& source_pos,
                                   f32 level, bool a8) {
    if (level <= 0.0f)
        return;

    sead::Vector3f front;
    mtx.getBase(front, 2);
    if (front.equals(sead::Vector3f::ey, sead::Mathf::epsilon()))
        front = -mtx.getBase(1);

    sead::Matrix34f front_mtx;
    util::makeMtxFromFrontAndUpMaybe(&front_mtx, front, sead::Vector3f::ey, sead::Vector3f::zero,
                                     true);
    front_mtx.setTranslation(mtx.getTranslation());

    const f32 source_radius = source->getRadius();
    f32 range;
    sead::Vector3f target;
    if (source_radius > 0.0f) {
        target = source_pos;
        range = source_radius + mRange * getRangeScale();
    } else {
        target = pos;
        range = mRange * getRangeScale();
    }

    front = target - front_mtx.getTranslation();
    const f32 height = front.y;
    sead::Vector3f forward;
    front_mtx.getBase(forward, 2);
    sead::Vector3f up;
    front_mtx.getBase(up, 1);
    sead::Vector3f dir;
    util::projectOnPlane(&dir, front, up);
    const f32 distance = dir.normalize();
    const f32 dot = dir.dot(forward);
    const bool is_too_far = distance > range;
    const bool is_behind = dot < mAngleCos;
    if (is_too_far | is_behind)
        return;
    if (sead::Mathf::abs(height) > range)
        return;

    addCandidate(pos, source, source_mtx, mtx, 1, level);
}

bool AwarenessTerrorSensor::getActualParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessTerrorParam>(param);
    if (!p)
        return false;
    p->set(mRange * getRangeScale(), mAngle);
    return true;
}

bool AwarenessTerrorSensor::getParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessTerrorParam>(param);
    if (!p)
        return false;
    p->set(mRange, mAngle);
    return true;
}

bool AwarenessTerrorSensor::setParam(const AwarenessSensorParam* param) {
    auto* p = sead::DynamicCast<const AwarenessTerrorParam>(param);
    if (!p)
        return false;
    set(p->range, p->angle);
    return true;
}

}  // namespace ksys::act
