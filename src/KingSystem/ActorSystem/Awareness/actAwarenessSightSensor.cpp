#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Utils/MathUtil.h"

namespace ksys::act {

namespace {

/// Iterates over the jobs that have the specified state.
class JobIterator {
public:
    JobIterator(sead::Buffer<AwarenessSightRayCastJob>& jobs, AwarenessDeferredJob::State state)
        : mJobs(jobs), mState(state) {
        for (; mIndex < mJobs.size(); ++mIndex) {
            mJob = &mJobs[mIndex];
            if (mJob->state == mState)
                return;
        }
        mJob = nullptr;
    }

    explicit operator bool() const { return mJob != nullptr; }
    AwarenessSightRayCastJob* operator->() const { return mJob; }
    JobIterator& operator++() {
        while (++mIndex < mJobs.size()) {
            mJob = &mJobs[mIndex];
            if (mJob->state == mState)
                return *this;
        }
        mJob = nullptr;
        return *this;
    }

private:
    sead::Buffer<AwarenessSightRayCastJob>& mJobs;
    AwarenessDeferredJob::State mState;
    AwarenessSightRayCastJob* mJob = nullptr;
    s32 mIndex = 0;
};

}  // namespace

bool AwarenessSightSensor::init_(s32 num_max, sead::Heap* heap) {
    mJobs.tryAllocBuffer(num_max, heap);
    return mJobs.isBufferReady();
}

void AwarenessSightSensor::onStart() {
    if (auto* stats_mgr = StatisticsMgr::instance())
        mForestStats = stats_mgr->getStatsPointer("forest_density");
}

// NON_MATCHING: stack layout, the calculation of the start of the ray
void AwarenessSightSensor::detect(AwarenessSource* source, const sead::Vector3f& pos,
                                  const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                                  const sead::Vector3f& base_pos, const sead::Vector3f& source_pos,
                                  f32 level, bool a8) {
    if (level <= 0.0f)
        return;

    const sead::Vector3f center = mtx.getTranslation();
    sead::Vector3f diff = pos - center;
    const sead::Vector3f up = mtx.getBase(1);
    const sead::Vector3f front = mtx.getBase(2);
    sead::Vector3f dir;
    util::projectOnPlane(&dir, diff, up);
    const f32 distance = dir.normalize();
    const f32 dot = front.dot(dir);
    const f32 height = diff.dot(up);

    s32 notice_level;
    if (isInMainView(source, dot, distance, height)) {
        notice_level = 2;
    } else if (isInSubView(source, dot, distance, height)) {
        auto* flags = getFlagsMaybe();
        if (flags && flags->isOn(1)) {
            notice_level = 2;
        } else {
            level *= 0.5f;
            notice_level = 1;
        }
    } else {
        return;
    }

    if (!a8 && source->checkFlag(0) && isHiddenByGrass(pos, up, source_mtx, base_pos))
        return;

    if (a8 || mRayLength == 0.0f)
        addCandidate(pos, source, source_mtx, mtx, notice_level, level);
    else
        requestRayCast(source, pos, center, mtx, source_mtx, base_pos, source_pos, notice_level,
                       level);
}

KSYS_ALWAYS_INLINE inline bool
AwarenessSightSensor::isHiddenByGrass(const sead::Vector3f& pos, const sead::Vector3f& up,
                                      const sead::Matrix34f& source_mtx,
                                      const sead::Vector3f& base_pos) const {
    sead::Vector3f diff = pos;
    diff -= base_pos;
    sead::Vector3f dir;
    util::projectOnPlane(&dir, diff, up);
    if (!(dir.squaredLength() > _c4 * _c4))
        return false;

    const sead::Vector3f source_pos = source_mtx.getTranslation();
    const f32 dy = source_pos.y - base_pos.y;
    if (!(dy < 0.0f)) {
        const f32 dx = source_pos.x - base_pos.x;
        const f32 dz = source_pos.z - base_pos.z;
        if (!(sead::Mathf::atan2(dy, sead::Mathf::sqrt(dx * dx + dz * dz)) < sead::Mathf::pi() / 4))
            return false;
    }

    if (!tera::System::instance() || !tera::System::instance()->checkFlag2())
        return false;

    f32 grass_height = 0;
    const sead::Vector2f pos_xz(source_pos.x, source_pos.z);
    tera::System::instance()->getGrass()->calcHeight(&grass_height, pos_xz);
    if (!(grass_height > 0.8f))
        return false;

    f32 terrain_height = 0;
    const auto* scene = map::PlacementMgr::instance()->mTeraScene;
    if (!scene)
        return false;
    tera::calcTerrainHeight(&terrain_height, pos_xz, scene);
    return source_pos.y - terrain_height < grass_height * 1.1f;
}

KSYS_ALWAYS_INLINE inline void AwarenessSightSensor::requestRayCast(
    AwarenessSource* source_, const sead::Vector3f& pos, const sead::Vector3f& center,
    const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx, const sead::Vector3f& base_pos,
    const sead::Vector3f& source_pos, s32 notice_level, f32 level) {
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return;

    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
    sead::Vector3f from = base_pos;
    sead::Vector3f to = source_pos;
    if (!(mRayLength < 0.0f)) {
        const sead::Vector3f diff = to - from;
        if (diff.squaredLength() > mRayLength * mRayLength) {
            from = diff + to;
            query.setNormalCheckingMode(phys::RayCast::NormalCheckingMode::DoNotCheck);
        }
    }

    for (JobIterator job(mJobs, AwarenessDeferredJob::State::Queued); job; ++job) {
        if (!job->source.isSameActor(source))
            continue;

        if (job->level > level || job->distance * job->distance > (center - pos).squaredLength()) {
            sead::Vector3f velocity;
            source->getVelocity(&velocity);
            job->set(source, pos, source_mtx, mtx, velocity, notice_level, level);
            job->setRay(from, to);
        }
        return;
    }

    if (auto* job = findIdleJob()) {
        sead::Vector3f velocity;
        source->getVelocity(&velocity);
        job->actor.acquire(mActor, false);
        job->set(source, pos, source_mtx, mtx, velocity, notice_level, level);
        job->setRay(from, to);
        if (auto* awareness = Awareness::instance())
            awareness->addJob(job);
    }
}

inline AwarenessSightRayCastJob* AwarenessSightSensor::findIdleJob() {
    for (auto& job : mJobs) {
        if (job.state == AwarenessDeferredJob::State::Idle)
            return &job;
    }
    return nullptr;
}

inline f32 AwarenessSightSensor::getForestScale(AwarenessSource* source_, bool is_sub_view) const {
    if (!source_)
        return 1.0f;
    auto* source = sead::DynamicCast<AwarenessSource>(source_);
    if (!source)
        return 1.0f;
    return calcForestScale(&source->mActorLink, is_sub_view);
}

inline bool AwarenessSightSensor::isInView(f32 dot, f32 distance, f32 height, f32 range_scale,
                                           const View& view, const f32& angle_cos) const {
    const f32 range = range_scale * (view.range * getRangeScale());
    const f32 far_top = view.far_top * getRangeScale();
    const f32 far_bottom = view.far_bottom * getRangeScale();
    const f32 near_top = view.near_top * getRangeScale();
    const f32 near_bottom = view.near_bottom * getRangeScale();
    if (range < distance || angle_cos > dot)
        return false;

    const f32 top = near_top + (far_top - near_top) * distance / range;
    const f32 bottom = near_bottom + (far_bottom - near_bottom) * distance / range;
    const bool is_too_low = bottom > height;
    const bool is_too_high = top < height;
    return !is_too_low & !is_too_high;
}

bool AwarenessSightSensor::isInMainView(AwarenessSource* source, f32 dot, f32 distance,
                                        f32 height) const {
    if (mUseFarAngle && mFarAngleDistance < distance) {
        return isInView(dot, distance, height, getForestScale(source, false), mMainView,
                        mFarAngleCos);
    }
    return isInView(dot, distance, height, getForestScale(source, false), mMainView,
                    mMainView.angle_cos);
}

bool AwarenessSightSensor::isInSubView(AwarenessSource* source, f32 dot, f32 distance,
                                       f32 height) const {
    return isInView(dot, distance, height, getForestScale(source, true), mSubView,
                    mSubView.angle_cos);
}

// NON_MATCHING: loop counters
void AwarenessSightSensor::onCalc() {
    auto* actor_system = ActorSystem::instance();
    if (!actor_system || !actor_system->getPlayerLink())
        return;

    mPlayerPos.e = actor_system->getPlayerLink()->getPlayerPosForPostCalc().e;
    if (mRayLength == 0.0f || !mShouldClearSources)
        return;

    for (auto& job : mJobs) {
        if (job.state == AwarenessDeferredJob::State::Queued)
            return;
    }

    for (JobIterator job(mJobs, AwarenessDeferredJob::State::Done); job; ++job) {
        if (job->visible)
            addCandidate(job->pos, &job->source, job->source_mtx, job->mtx, job->_e8, job->level);
    }

    mSources.clear();
    for (auto it = mJobs.begin(); it != mJobs.end(); ++it)
        it->state = AwarenessDeferredJob::State::Idle;
    mShouldClearSources = false;
}

f32 AwarenessSightSensor::getRange() const {
    f32 main_height = sead::Mathf::abs(mMainView.far_top);
    if (main_height < sead::Mathf::abs(mMainView.far_bottom))
        main_height = sead::Mathf::abs(mMainView.far_bottom);
    const f32 main_range =
        sead::Mathf::sqrt(mMainView.range * mMainView.range + main_height * main_height);
    f32 sub_height = sead::Mathf::abs(mSubView.far_top);
    if (sub_height < sead::Mathf::abs(mSubView.far_bottom))
        sub_height = sead::Mathf::abs(mSubView.far_bottom);
    const f32 sub_range =
        sead::Mathf::sqrt(mSubView.range * mSubView.range + sub_height * sub_height);
    return sead::Mathf::max(main_range, sub_range);
}

bool AwarenessSightSensor::getActualParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessSightParam>(param);
    if (!p)
        return false;
    p->set(mMainView.range * getRangeScale(), mMainView.angle, mMainView.far_top * getRangeScale(),
           mMainView.far_bottom * getRangeScale(), mMainView.near_top * getRangeScale(),
           mMainView.near_bottom * getRangeScale(), mSubView.range * getRangeScale(),
           mSubView.angle, mSubView.far_top * getRangeScale(),
           mSubView.far_bottom * getRangeScale(), mSubView.near_top * getRangeScale(),
           mSubView.near_bottom * getRangeScale(), _c4, mRayLength, mUseFarAngle, mFarAngleDistance,
           mFarAngle);
    return true;
}

bool AwarenessSightSensor::getParam(AwarenessSensorParam* param) const {
    auto* p = sead::DynamicCast<AwarenessSightParam>(param);
    if (!p)
        return false;
    p->set(mMainView.range, mMainView.angle, mMainView.far_top, mMainView.far_bottom,
           mMainView.near_top, mMainView.near_bottom, mSubView.range, mSubView.angle,
           mSubView.far_top, mSubView.far_bottom, mSubView.near_top, mSubView.near_bottom, _c4,
           mRayLength, mUseFarAngle, mFarAngleDistance, mFarAngle);
    return true;
}

bool AwarenessSightSensor::setParam(const AwarenessSensorParam* param) {
    auto* p = sead::DynamicCast<const AwarenessSightParam>(param);
    if (!p)
        return false;
    set(p->range, p->angle, p->far_top, p->far_bottom, p->near_top, p->near_bottom, p->sub_range,
        p->sub_angle, p->sub_far_top, p->sub_far_bottom, p->sub_near_top, p->sub_near_bottom,
        p->_38, p->_3c, p->use_far_angle, p->far_angle_distance, p->far_angle);
    return true;
}

s32 AwarenessSightSensor::getDelay(f32 level, f32 distance) {
    const s32 delay = mDelayOverride >= 0 ? mDelayOverride : mDelay;
    if (delay < 1)
        return 0;

    f32 ratio = sead::Mathf::clamp(level * 2, 0.0f, 1.0f) * distance;
    ratio /= mMainView.range * getRangeScale();
    ratio += (mMainView.far_top * getRangeScale() + mMainView.far_bottom * getRangeScale()) * 0.25f;
    const s32 min_delay = delay * sead::Mathf::clampMin(ratio - 0.3f, 0.0f);
    if (delay <= min_delay)
        return delay;
    return min_delay + sead::GlobalRandom::instance()->getU32(delay - min_delay);
}

f32 AwarenessSightSensor::calcForestScale(BaseProcLink* source_link, bool is_sub_view) const {
    if (!source_link)
        return 1.0f;

    auto* stats_mgr = StatisticsMgr::instance();
    if (!stats_mgr)
        return 1.0f;

    ActorLinkConstDataAccess accessor;
    if (!acquireActor(source_link, &accessor) || accessor.getProfile() == "Player")
        return 1.0f;

    f32 density = 0;
    stats_mgr->query(&density, 1, mForestStats, mPlayerPos);

    f32 density_scale = Awareness::getScale1();
    f32 scale = Awareness::getScale3();
    if (is_sub_view) {
        density_scale = Awareness::getScale2();
        scale = Awareness::getScale4();
    }
    density = sead::Mathf::clamp(1.0f - density_scale * density, 0.0f, 1.0f);
    const f32 offset = sead::Mathf::clamp(scale * density, 0.0f, scale);
    return 1.0f - scale + offset;
}

AwarenessSightSensor::~AwarenessSightSensor() {
    AwarenessSightSensor::finalize_();
}

void AwarenessSightSensor::finalize_() {
    mJobs.freeBuffer();
}

// NON_MATCHING: instruction order in the loop
bool AwarenessSightSensor::isBusy() const {
    for (const auto& job : mJobs) {
        if (job.state != AwarenessDeferredJob::State::Idle)
            return true;
    }
    return false;
}

bool AwarenessSightSensor::cancel() {
    auto* job = mJobs.getBufferPtr();
    if (!job)
        return true;

    auto* awareness = Awareness::instance();
    if (!awareness)
        return true;

    for (s32 i = 0; i != mJobs.size(); ++i, ++job) {
        if (job->state == AwarenessDeferredJob::State::Queued)
            awareness->removeJob(job);
    }
    return true;
}

void AwarenessSightSensor::clearDetectedSources() {
    if (mRayLength == 0.0f)
        mSources.clear();
    else
        mShouldClearSources = true;
}

}  // namespace ksys::act
