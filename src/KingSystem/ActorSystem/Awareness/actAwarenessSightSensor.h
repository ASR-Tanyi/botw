#pragma once

#include <cmath>
#include <limits>
#include "KingSystem/ActorSystem/Awareness/actAwarenessJob.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/System/StatisticsMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Sees sources that are in front of the actor.
class AwarenessSightSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessSightSensor, AwarenessSensor)
public:
    AwarenessSightSensor() : AwarenessSensor(AwarenessSensorType::Sight) {}
    ~AwarenessSightSensor() override;

    bool getActualParam(AwarenessSensorParam* param) const override;
    bool getParam(AwarenessSensorParam* param) const override;
    bool setParam(const AwarenessSensorParam* param) override;
    bool init_(s32 num_max, sead::Heap* heap) override;
    void finalize_() override;
    void onStart() override;
    bool isBusy() const override;
    bool cancel() override;
    void detect(AwarenessSource* source, const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos,
                const sead::Vector3f& source_pos, f32 level, bool a8) override;
    void onCalc() override;
    f32 getRange() const override;
    s32 getDelay(f32 level, f32 distance) override;
    sead::BitFlag8* getFlagsMaybe() override { return &mFlags; }
    void clearDetectedSources() override;

    void setActor(BaseProc* actor) { mActor = actor; }

    void set(f32 range, f32 angle, f32 far_top, f32 far_bottom, f32 near_top, f32 near_bottom,
             f32 sub_range, f32 sub_angle, f32 sub_far_top, f32 sub_far_bottom, f32 sub_near_top,
             f32 sub_near_bottom, f32 a13, f32 ray_length, bool use_far_angle,
             f32 far_angle_distance, f32 far_angle) {
        mMainView.set(range, angle, far_top, far_bottom, near_top, near_bottom);
        mSubView.set(sub_range, sub_angle, sub_far_top, sub_far_bottom, sub_near_top,
                     sub_near_bottom);
        _c4 = a13;
        mRayLength = ray_length;
        mUseFarAngle = use_far_angle;
        mFarAngleDistance = far_angle_distance;
        mFarAngle = far_angle;
        mFarAngleCos = std::cos(far_angle);
    }

private:
    /// The view is a sector of a circle. The top and the bottom depend on the distance.
    struct View {
        void set(f32 range_, f32 angle_, f32 far_top_, f32 far_bottom_, f32 near_top_,
                 f32 near_bottom_) {
            range = range_;
            angle = angle_;
            far_top = far_top_;
            far_bottom = far_bottom_;
            near_top = near_top_;
            near_bottom = near_bottom_;
            angle_cos = std::cos(angle_);
        }

        f32 range = 0.0f;
        f32 angle = 0.0f;
        f32 far_top = 0.0f;
        f32 far_bottom = 0.0f;
        f32 near_top = 0.0f;
        f32 near_bottom = 0.0f;
        f32 angle_cos = 1.0f;
    };

    AwarenessSightRayCastJob* findIdleJob();

    bool isHiddenByGrass(const sead::Vector3f& pos, const sead::Vector3f& up,
                         const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos) const;
    void requestRayCast(AwarenessSource* source_, const sead::Vector3f& pos,
                        const sead::Vector3f& center, const sead::Matrix34f& mtx,
                        const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos,
                        const sead::Vector3f& source_pos, s32 notice_level, f32 level);

    bool isInMainView(AwarenessSource* source, f32 dot, f32 distance, f32 height) const;
    bool isInSubView(AwarenessSource* source, f32 dot, f32 distance, f32 height) const;
    bool isInView(f32 dot, f32 distance, f32 height, f32 range_scale, const View& view,
                  const f32& angle_cos) const;
    /// @return the scale of the range (which is smaller if there are many trees).
    f32 getForestScale(AwarenessSource* source, bool is_sub_view) const;
    f32 calcForestScale(BaseProcLink* source_link, bool is_sub_view) const;

    /* 0x58 */ sead::Buffer<AwarenessSightRayCastJob> mJobs;
    /* 0x68 */ sead::BitFlag8 mFlags;
    /* 0x70 */ BaseProc* mActor = nullptr;
    /* 0x78 */ const StatisticsMgr::Stats* mForestStats = nullptr;
    /* 0x80 */ sead::Vector3f mPlayerPos{std::numeric_limits<f32>::quiet_NaN(),
                                         std::numeric_limits<f32>::quiet_NaN(),
                                         std::numeric_limits<f32>::quiet_NaN()};
    /* 0x8c */ View mMainView;
    /* 0xa8 */ View mSubView;
    /* 0xc4 */ f32 _c4 = 0.0f;
    /* 0xc8 */ f32 mRayLength = -1.0f;
    /* 0xcc */ bool mUseFarAngle = false;
    /* 0xd0 */ f32 mFarAngleDistance = 0.0f;
    /* 0xd4 */ f32 mFarAngle = 0.0f;
    /* 0xd8 */ f32 mFarAngleCos = 0.0f;
    /* 0xdc */ bool mShouldClearSources = false;
};
KSYS_CHECK_SIZE_NX150(AwarenessSightSensor, 0xe0);

}  // namespace ksys::act
