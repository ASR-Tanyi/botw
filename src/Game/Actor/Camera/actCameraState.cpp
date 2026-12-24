#include <cmath>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::act {

CameraState::CameraState() = default;

void CameraState::set(const sead::Vector3f& pos_, const sead::Vector3f& at_,
                      const sead::Vector3f& up_, f32 fovy_, f32 twist_, f32 aspect_, f32 near_,
                      f32 far_) {
    pos.set(pos_);
    at.set(at_);
    up.set(up_);
    fovy = fovy_;
    twist = twist_;
    aspect = aspect_;
    near = near_;
    far = far_;
}

f32 CameraState::calcNearPlaneRadius(f32 margin) const {
    const f32 half_height = near * std::tan(fovy * 0.5f);
    const f32 half_width = half_height * aspect;
    return sead::Mathf::sqrt(half_height * half_height + half_width * half_width) + margin;
}

void CameraState::calcNearPlaneCenter(sead::Vector3f* center) const {
    sead::Vector3f dir = at - pos;
    dir.normalize();
    *center = pos + dir * near;
}

void CameraState::sub_7100921B48(const sead::Vector3f& target) {
    sead::Vector3f dir = target - pos;
    dir.normalize();
    pos = target + dir * near;
}

f32 CameraState::calcPitchDeg() const {
    const PolarCoord coord(at - pos);
    return -coord.lat;
}

f32 CameraState::calcYawDeg() const {
    const PolarCoord coord(at - pos);
    return coord.lng;
}

f32 CameraState::getTwistDeg() const {
    return sead::Mathf::rad2deg(twist);
}

}  // namespace uking::act
