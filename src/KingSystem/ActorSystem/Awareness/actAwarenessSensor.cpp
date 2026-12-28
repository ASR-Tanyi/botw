#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace ksys::act {

AwarenessSensor::~AwarenessSensor() {
    if (mSources.isBufferReady())
        mSources.finalize();
    mCandidates.freeBuffer();
}

void AwarenessSensor::processSource(AwarenessSource* source, const sead::Vector3f& pos,
                                    const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                                    const sead::Vector3f& base_pos, f32 level, bool a7) {
    sead::Vector3f source_pos;
    if (source->getRadius() > 0.0f || !source->getPos(&source_pos)) {
        source_mtx.getTranslation(source_pos);
        source_pos.y += 0.2f;
    }

    sead::Vector3f velocity;
    if (!source->getVelocity(&velocity))
        velocity = sead::Vector3f::zero;

    detect(source, pos, mtx, source_mtx, base_pos, source_pos, level, a7);
}

void AwarenessSensor::addCandidate(const sead::Vector3f& pos, AwarenessSource* source,
                                   const sead::Matrix34f& source_mtx, const sead::Matrix34f& mtx,
                                   s32 a5, f32 level) {
    sead::Vector3f velocity;
    source->getVelocity(&velocity);
    const auto& source_pos = source_mtx.getTranslation();
    const f32 distance = (mtx.getTranslation() - source_pos).length();

    for (s32 i = 0; i < mNumCandidates; ++i) {
        if (!mCandidates[i].source.source.isSameActor(source))
            continue;

        auto& candidate = mCandidates[i];
        if (candidate.updated && !(candidate.source.mDistanceMaybe > distance))
            return;

        candidate.source.source = *source;
        candidate.source._88 = pos;
        candidate.source.mtx = source_mtx;
        candidate.source.velocity = velocity;
        candidate.source._a0 = a5;
        candidate.source._a4 = level;
        candidate.source.mDistanceMaybe = distance;
        candidate.updated = true;
        return;
    }

    if (mNumCandidates >= mCandidates.size())
        return;

    f32 timer = 0;
    bool already_detected = false;
    for (s32 i = 0; i < mSources.size(); ++i) {
        if (mSources.get(i)->source.isSameActor(source)) {
            already_detected = true;
            break;
        }
    }
    if (!already_detected)
        timer = getDelay(level, distance);

    auto& candidate = mCandidates[mNumCandidates];
    candidate.source.source = *source;
    candidate.source._88 = pos;
    candidate.source.mtx = source_mtx;
    candidate.source.velocity = velocity;
    candidate.source._a0 = a5;
    candidate.source._a4 = level;
    candidate.source.mDistanceMaybe = distance;
    candidate.timer = timer;
    candidate.updated = true;
    ++mNumCandidates;
}

bool AwarenessSensor::init(s32 num_max, sead::Heap* heap) {
    mSources.init(num_max, heap);
    if (!mSources.isBufferReady())
        return false;

    mCandidates.tryAllocBuffer(num_max * 2, heap);
    if (!mCandidates.isBufferReady())
        return false;

    return init_(num_max, heap);
}

void AwarenessSensor::start(s32 delay) {
    mSources.sub_7100D78E2C();
    mNumCandidates = 0;
    mDelay = delay;
    onStart();
}

// NON_MATCHING: the address of the timer is folded into the load (pre-index)
void AwarenessSensor::calc(bool clear) {
    if (clear)
        mSources.clear();

    onCalc();

    const auto update = [this](s32 i) {
        auto& candidate = mCandidates[i];
        const f32 timer = candidate.timer;
        candidate.updated = false;
        if (timer < sead::Mathf::maxNumber() && !(timer <= 0.0f))
            Timer::update(&candidate.timer, -1.0f);
    };
    for (s32 i = 0; i < mNumCandidates; ++i) {
        update(i);
        while (i < mNumCandidates && mCandidates[i].timer < sead::Mathf::maxNumber() &&
               mCandidates[i].timer <= 0.0f) {
            auto& source = mCandidates[i].source;
            mSources.add(source._88, &source.source, source.mtx, source.velocity, source._a0,
                         source._a4, source.mDistanceMaybe);
            --mNumCandidates;
            mCandidates[i] = mCandidates[mNumCandidates];
            mCandidates[mNumCandidates].timer = sead::Mathf::maxNumber();
            update(i);
        }
    }
}

// NON_MATCHING: regalloc (s1 <-> s2)
s32 AwarenessSensor::getDelay(f32 level, f32 distance) {
    const s32 delay = mDelayOverride >= 0 ? mDelayOverride : mDelay;
    if (delay < 1)
        return 0;

    const f32 ratio = sead::Mathf::clamp(level * 2, 0.0f, 1.0f) * distance;
    const f32 min_ratio = sead::Mathf::clampMin(ratio / (getRange() * mScale) - 0.3f, 0.0f);
    const s32 min_delay = delay * min_ratio;
    if (delay <= min_delay)
        return delay;
    return min_delay + sead::GlobalRandom::instance()->getU32(delay - min_delay);
}

f32 AwarenessSensor::getRangeScale() const {
    if (mIgnoreWeather)
        return mScale;

    if (world::Manager::instance()) {
        if (auto* weather_mgr = world::Manager::instance()->getWeatherMgr()) {
            const auto weather = weather_mgr->getWeather();
            f32 scale = mScale;
            if (u32(weather) < world::NumWeatherTypes)
                scale *= Awareness::getWeatherScale(s32(mType), int(weather));
            return scale;
        }
    }
    return mScale;
}

}  // namespace ksys::act
