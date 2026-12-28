#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensor.h"
#include <hostio/seadHostIOCurve.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace ksys::act {

namespace {

class LevelCurve : public sead::hostio::Curve<f32> {
public:
    LevelCurve(const f32* floats, u8 num_floats, u8 num_use) {
        mFloats = const_cast<f32*>(floats);
        mInfo.numFloats = num_floats;
        mInfo.numUse = num_use;
    }
};

}  // namespace

const f32 sLevelCurveData[11] = {1.0, 1.0, 0.75, 0.5, 0.25, 0.0};
/// The levels of sounds depend on the distance.
static LevelCurve sLevelCurve(sLevelCurveData, 11, 6);

void AwarenessHearingSensor::detect(AwarenessSource* source, const sead::Vector3f& pos,
                                    const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                                    const sead::Vector3f& base_pos,
                                    const sead::Vector3f& source_pos, f32 level, bool a8) {
    sead::Vector3f dir = pos;
    dir -= mtx.getTranslation();
    const f32 distance = dir.normalize();

    if (source->checkFlag(2)) {
        if (auto* global = GlobalParameter::instance()) {
            auto* param = global->getGlobalParam();
            if (param && distance < param->mLoudNoiseRadius.ref()) {
                addCandidate(pos, source, source_mtx, mtx, 2, level);
                return;
            }
        }
    }

    const f32 range = mRange * getRangeScale();
    if (distance > range)
        return;

    const f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dir.dot(-mtx.getBase(2)), -1.0f, 1.0f));
    f32 ratio;
    if (angle < mBehindAngleMin) {
        ratio = mBehindRatio;
    } else if (angle > mBehindAngleMax) {
        ratio = 1.0f;
    } else {
        ratio = mBehindRatio;
        if (!(mBehindAngleMax <= mBehindAngleMin)) {
            ratio += (1.0f - mBehindRatio) *
                     ((angle - mBehindAngleMin) / (mBehindAngleMax - mBehindAngleMin));
        }
    }

    const f32 t = range > 0.0f ? sead::Mathf::clamp(distance / range, 0.0f, 1.0f) : 1.0f;
    const f32 actual_level = ratio * level * sLevelCurve.interpolateToF32(t);
    if (actual_level < mWarnRatio)
        return;

    if (actual_level > mNoticeRatio)
        addCandidate(pos, source, source_mtx, mtx, 2, actual_level);
    else
        addCandidate(pos, source, source_mtx, mtx, 1, actual_level);
}

bool AwarenessHearingSensor::getActualParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessHearingParam>(param);
    if (!p)
        return false;
    p->set(mRange * getRangeScale(), mBehindAngleMin, mBehindAngleMax, mBehindRatio, mWarnRatio,
           mNoticeRatio);
    return true;
}

bool AwarenessHearingSensor::getParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessHearingParam>(param);
    if (!p)
        return false;
    p->set(mRange, mBehindAngleMin, mBehindAngleMax, mBehindRatio, mWarnRatio, mNoticeRatio);
    return true;
}

bool AwarenessHearingSensor::setParam(const AwarenessSensorParam* param) {
    auto* p = sead::DynamicCast<const AwarenessHearingParam>(param);
    if (!p)
        return false;
    set(p->range, p->behind_angle_min, p->behind_angle_max, p->behind_ratio, p->warn_ratio,
        p->notice_ratio);
    return true;
}

}  // namespace ksys::act
