#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessTerrorSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actLODMgr.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/MathUtil.h"

namespace ksys::act {

/// The sensors that are updated every frame. The others are only updated once every 8 frames.
sead::BitFlag8 sFrequentlyUpdatedSensors{1 << s32(AwarenessSensorType::Hearing)};

static u32 getTerrorFilterFlags(const sead::SafeString* name) {
    auto* awareness = Awareness::instance();
    if (!name || !awareness)
        return 0;
    return awareness->getTerrorFilterFlags(name->cstr());
}

static sead::BitFlag32 sSensorFlags{0x240};

AwarenessInstance::AwarenessInstance() {
    mSensors.fill(nullptr);
    _328.setDirect(0xffffffff);
}

AwarenessInstance::~AwarenessInstance() {
    finalize();
}

// NON_MATCHING: the original loads the next filter again
bool AwarenessInstance::finalize() {
    if (mSources.isBufferReady())
        mSources.finalize();

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i]) {
            mSensors[i]->finalize_();
            delete mSensors[i];
            mSensors[i] = nullptr;
        }
    }

    mSourceRefs.freeBuffer();

    for (auto* filter = mFirstFilter; filter;) {
        filter = filter->mNext;
        filter->mNext = nullptr;
        filter->mInstance = nullptr;
        filter->mPrev = nullptr;
    }

    if (mIsRegistered)
        disable();

    mFirstFilter = nullptr;
    mActorLink.reset();
    mActor = nullptr;
    return true;
}

// NON_MATCHING: the comparisons with 0 are encoded differently
bool AwarenessInstance::init(const InitArg& arg, sead::Heap* heap) {
    mActor = arg.actor;
    if (!mActorLink.acquire(arg.actor, false))
        return false;

    if (arg.num_sources_max < 1)
        return true;

    mNumSourcesMax = arg.num_sources_max;
    _32c = arg._8;
    mSources.init(arg.num_sources_max, heap);
    if (!mSources.isBufferReady())
        return false;

    if (arg.num_sight_sources_max > 0) {
        mSensors[0] = new (heap) AwarenessSightSensor;
        if (!mSensors[0] || !mSensors[0]->init(arg.num_sight_sources_max, heap))
            return false;
    } else {
        mSensors[0] = nullptr;
    }

    if (arg.num_hearing_sources_max > 0) {
        mSensors[1] = new (heap) AwarenessHearingSensor;
        if (!mSensors[1] || !mSensors[1]->init(arg.num_hearing_sources_max, heap))
            return false;
    } else {
        mSensors[1] = nullptr;
    }

    if (arg.num_terror_sources_max > 0) {
        mSensors[2] = new (heap) AwarenessTerrorSensor;
        if (!mSensors[2] || !mSensors[2]->init(arg.num_terror_sources_max, heap))
            return false;
    } else {
        mSensors[2] = nullptr;
    }

    if (arg.num_worry_sources_max > 0) {
        mSensors[3] = new (heap) AwarenessWorrySensor;
        if (!mSensors[3] || !mSensors[3]->init(arg.num_worry_sources_max, heap))
            return false;
    } else {
        mSensors[3] = nullptr;
    }

    if (arg.num_sight_sources_max > 0) {
        mSourceRefs.tryAllocBuffer(arg.num_sight_sources_max, heap);
        if (!mSourceRefs.isBufferReady())
            return false;
    }
    return true;
}

inline void AwarenessInstance::getBoneWorldMatrix(sead::Matrix34f* mtx,
                                                  const gsys::BoneAccessKey& key) const {
    mActor->getModel()
        ->getUnits()
        .unsafeAt(key.model_unit_index)
        ->mModelUnit->getBoneWorldMatrix(mtx, key.bone_index);
}

inline void AwarenessInstance::configureBone(s32 idx, const sead::SafeString* name) {
    auto& bone = mSensorBones[idx];
    if (name && !name->isEmpty()) {
        bone.key.search(mActor->getModel(), *name);
        bone.valid = true;
    } else {
        bone.key.getKey().reset();
        bone.valid = false;
    }
}

// NON_MATCHING: cNullChar is only loaded once in the original
bool AwarenessInstance::configure(const ConfigArg& arg) {
    if (!mActor)
        return false;

    mSources.sub_7100D78E2C();

    if (mActor->getModel()) {
        if (arg.eye_bone && !arg.eye_bone->isEmpty())
            mEyeBoneKey.search(mActor->getModel(), *arg.eye_bone);
        else
            mEyeBoneKey.getKey().reset();
        configureBone(0, arg.sight_bone);
        configureBone(1, arg.hearing_bone);
        configureBone(2, arg.terror_bone);
        configureBone(3, arg.worry_bone);
    } else {
        mEyeBoneKey.getKey().reset();
        for (s32 i = 0; i < mSensorBones.size(); ++i) {
            mSensorBones[i].key.getKey().reset();
            mSensorBones[i].valid = false;
        }
    }

    mFrontAxis = arg.front_axis;
    mUpAxis = arg.up_axis;
    configureSensors(arg);
    mMaxRangeLimit = arg.max_range;
    updateMaxRangeMaybe();
    _336 = arg._d0;
    _335 = arg._d1;
    mEyeOffset = arg.eye_offset;

    if (mActor) {
        mEyeMtxMaybe = mActor->getMtx();
        mEyeMtxMaybe.getTranslation(mEyePosMaybe);
    }

    if (arg.name)
        mName.copy(*arg.name);
    else
        mName.clear();
    _2f0 = arg._50;

    mTerrorFlagsOriginal = getTerrorFilterFlags(arg.terror_filter);
    mTerrorFlags = mTerrorFlagsOriginal;

    auto* awareness = Awareness::instance();
    if (awareness)
        mSensorFlagsOriginal = 0;
    mSensorFlagsOriginal = awareness->getSensorFilterFlags(arg.sensor_filter->cstr());
    mSensorFlags = mSensorFlagsOriginal;

    if (mName == "NPC")
        _330.set(1);
    else
        _330 = 0;

    mAngle = 0;
    mIsRegistered = false;
    calcForEvent();
    return true;
}

void AwarenessInstance::configureSensors(const ConfigArg& arg) {
    if (auto* sensor = sead::DynamicCast<AwarenessSightSensor>(mSensors[0])) {
        sensor->start(arg.delays[0]);
        sensor->set(arg.sight_range, arg.sight_angle, arg.sight_far_top, arg.sight_far_bottom,
                    arg.sight_near_top, arg.sight_near_bottom, arg.sub_sight_range,
                    arg.sub_sight_angle, arg.sub_sight_far_top, arg.sub_sight_far_bottom,
                    arg.sub_sight_near_top, arg.sub_sight_near_bottom, arg._84,
                    arg.sight_ray_length, arg.use_sight_far_angle, arg.sight_far_angle_distance,
                    arg.sight_far_angle);
        sensor->setActor(mActor);
        sensor->setScale(1.0f);
        if (arg.ignore_weather)
            sensor->setIgnoreWeather(true);
    }

    if (auto* sensor = sead::DynamicCast<AwarenessHearingSensor>(mSensors[1])) {
        sensor->start(arg.delays[1]);
        sensor->set(arg.hearing_range, arg.hearing_behind_angle_min, arg.hearing_behind_angle_max,
                    arg.hearing_behind_ratio, arg.hearing_warn_ratio, arg.hearing_notice_ratio);
        sensor->setScale(1.0f);
        if (arg.ignore_weather)
            sensor->setIgnoreWeather(true);
    }

    if (auto* sensor = sead::DynamicCast<AwarenessTerrorSensor>(mSensors[2])) {
        sensor->start(arg.delays[2]);
        sensor->set(arg.terror_range, arg.terror_angle);
        sensor->setScale(1.0f);
        if (arg.ignore_weather)
            sensor->setIgnoreWeather(true);
    }

    if (auto* sensor = sead::DynamicCast<AwarenessWorrySensor>(mSensors[3])) {
        sensor->start(arg.delays[3]);
        sensor->set(arg.worry_range);
        sensor->setScale(1.0f);
        if (arg.ignore_weather)
            sensor->setIgnoreWeather(true);
    }
}

void AwarenessInstance::updateMaxRangeMaybe() {
    f32 max_range = 0;
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (sFrequentlyUpdatedSensors.isOnBit(i))
            continue;
        auto* sensor = mSensors[i];
        if (!sensor)
            continue;
        const f32 range = sensor->getRange() * sensor->getScale();
        if (range > max_range)
            max_range = range;
    }
    mMaxRange = max_range < mMaxRangeLimit ? mMaxRangeLimit : max_range;
}

void AwarenessInstance::calcForEvent() {
    mHighestNoticeLevel = 0;
    mHighestNoticeLevelSensor = -1;
    mSources.clear();
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (!sFrequentlyUpdatedSensors.isOnBit(i) && mSensors[i])
            mSensors[i]->clearSources();
    }
}

void AwarenessInstance::sleep() {
    disable();
}

void AwarenessInstance::disable() {
    if (auto* awareness = Awareness::instance()) {
        awareness->mInstances.deregisterInstance(this);
        mIsRegistered = false;
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i]) {
            mSensors[i]->clearSources();
            mSensors[i]->disable();
        }
    }
}

// NON_MATCHING: stack
void AwarenessInstance::postCalc() {
    if (!Awareness::instance() || Awareness::instance()->isStopped())
        return;

    updateEyePos();
    updateSensorMtxs();
}

// NON_MATCHING: regalloc
void AwarenessInstance::updateEyePos() {
    sead::Vector3f pos;
    if (mFlags.isOn(Flag::FixedEyePos))
        mEyeMtxMaybe.getTranslation(pos);

    if (mName == "空の王者") {
        sead::Matrix34f bone_mtx;
        getBoneWorldMatrix(&bone_mtx, mEyeBoneKey.getKey());

        if (_335)
            updateEyeMtx();
        else
            mEyeMtxMaybe = mActor->getMtx();

        sead::Vector3f ground_pos;
        if (_336) {
            if (mFlags.isOff(Flag::FixedEyePos))
                bone_mtx.getTranslation(ground_pos);
        } else {
            if (mFlags.isOff(Flag::FixedEyePos))
                ground_pos = mActor->getMtx().getTranslation();
        }

        if (mFlags.isOff(Flag::FixedEyePos)) {
            if (ActorSystem::instance() && ActorSystem::instance()->getPlayerLink())
                ground_pos.y =
                    ActorSystem::instance()->getPlayerLink()->getPlayerPosForPostCalc().y;

            // XXX: this is probably supposed to change the end position.
            sead::Vector3f start = ground_pos;
            start.y += 35.0f;
            const sead::Vector3f end = ground_pos;
            start.y += -35.0f;

            phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
            query.setStartAndEnd(start, end);
            query.enableLayer(phys::ContactLayer::EntityGround);
            query.enableLayer(phys::ContactLayer::EntityGroundRough);
            query.enableLayer(phys::ContactLayer::EntityGroundObject);
            if (query.worldRayCast(phys::ContactLayerType::Entity))
                query.getHitPosition(&ground_pos);
            mEyeMtxMaybe.setTranslation(ground_pos);
        } else {
            mEyeMtxMaybe.setTranslation(pos);
        }
    } else if (mEyeBoneKey.isValid() && (_336 || _335)) {
        const sead::Vector3f offset = mEyeOffset;
        sead::Matrix34f bone_mtx;
        getBoneWorldMatrix(&bone_mtx, mEyeBoneKey.getKey());

        const sead::Matrix34f* mtx;
        if (mFlags.isOff(Flag::_2) && _335) {
            updateEyeMtx();
            mtx = &bone_mtx;
        } else {
            mtx = &mActor->getMtx();
            mEyeMtxMaybe = *mtx;
        }

        if (mFlags.isOff(Flag::FixedEyePos)) {
            sead::Vector3f rotated_offset;
            rotated_offset.setRotated(*mtx, offset);
            sead::Vector3f base_pos = bone_mtx.getTranslation();
            mEyePosMaybe.setAdd(rotated_offset, base_pos);
            if (!_336)
                base_pos = mActor->getMtx().getTranslation();
            pos.setAdd(rotated_offset, base_pos);
        }
        mEyeMtxMaybe.setTranslation(pos);
    } else {
        if (_335)
            updateEyeMtx();
        else
            mEyeMtxMaybe = mActor->getMtx();

        if (mFlags.isOff(Flag::FixedEyePos)) {
            sead::Vector3f eye_pos;
            eye_pos.setRotated(mEyeMtxMaybe, mEyeOffset);
            eye_pos += mEyeMtxMaybe.getTranslation();
            mEyeMtxMaybe.setTranslation(eye_pos);
            mEyePosMaybe = eye_pos;
        } else {
            mEyeMtxMaybe.setTranslation(pos);
        }
    }

    if (!sead::Mathf::equalsEpsilon(mAngle, 0.0f)) {
        sead::Matrix34f rotation;
        rotation.makeR({mAngle, 0.0f, 0.0f});
        mEyeMtxMaybe = mEyeMtxMaybe * rotation;
    }
}

// NON_MATCHING: the original computes the address of the bone twice
void AwarenessInstance::updateSensorMtxs() {
    for (s32 i = 0; i < mSensorBones.size(); ++i) {
        auto& bone = mSensorBones[i];
        if (!bone.valid)
            continue;

        sead::Vector3f pos;
        if (mFlags.isOn(Flag::FixedEyePos))
            bone.mtx.getTranslation(pos);

        const sead::Vector3f offset = sead::Vector3f::zero;
        sead::Matrix34f bone_mtx;
        getBoneWorldMatrix(&bone_mtx, bone.key.getKey());

        bone.mtx = mActor->getMtx();
        if (mFlags.isOff(Flag::FixedEyePos)) {
            sead::Vector3f rotated_offset;
            rotated_offset.setRotated(mActor->getMtx(), offset);
            if (i == 0)
                mEyePosMaybe = rotated_offset + bone_mtx.getTranslation();
            pos = rotated_offset + bone_mtx.getTranslation();
        }
        bone.mtx.setTranslation(pos);
    }
}

// NON_MATCHING: the original keeps the addresses of the rows in registers
void AwarenessInstance::updateEyeMtx() {
    const auto& key = mEyeBoneKey.getKey();
    if (key.isValid()) {
        const auto& units = mActor->getModel()->getUnits();
        units.unsafeAt(key.model_unit_index)
            ->mModelUnit->getBoneWorldMatrix(&mEyeMtxMaybe, key.bone_index);
    } else {
        mEyeMtxMaybe = mActor->getMtx();
    }

    sead::Vector3f up;
    if (mUpAxis >= 6) {
        mActor->getMtx().getBase(up, 1);
    } else {
        mEyeMtxMaybe.getBase(up, mUpAxis % 3);
        if (mUpAxis >= 3)
            up.negate();
    }

    sead::Vector3f front;
    mEyeMtxMaybe.getBase(front, mFrontAxis % 3);
    if (mFrontAxis > 2)
        front.negate();

    util::projectOnPlane(&front, front, up);
    if (front.normalize() <= sead::Mathf::epsilon())
        mActor->getMtx().getBase(front, 2);

    sead::Vector3f side;
    side.setCross(up, front);
    mEyeMtxMaybe.setBase(0, side);
    mEyeMtxMaybe.setBase(1, up);
    mEyeMtxMaybe.setBase(2, front);
}

void AwarenessInstance::updateSourceRefs() {
    mNumSourceRefs = 0;
    auto* sight = mSensors[0];
    if (!sight)
        return;

    const s32 num_sources = sight->getSources().size();
    for (s32 i = 0; i < num_sources; ++i) {
        auto* source = mSensors[0]->getSource(i);
        if (!source || source->source.getPriority() < 1)
            continue;
        if (!source->source.checkFlags44(_330.getDirect()))
            continue;
        if (source->source.getPriority() == 1 && source->mDistanceMaybe > _2f0)
            continue;

        bool inserted = false;
        for (s32 j = 0; j < mNumSourceRefs; ++j) {
            auto* other = mSensors[mSourceRefs[j].sensor]->getSource(mSourceRefs[j].source);
            if (!other)
                continue;

            if (source->source.getPriority() > other->source.getPriority() ||
                (source->source.getPriority() == other->source.getPriority() &&
                 source->mDistanceMaybe < other->mDistanceMaybe)) {
                mNumSourceRefs = mNumSourceRefs + 1 < mSourceRefs.size() ? mNumSourceRefs + 1 :
                                                                           mSourceRefs.size();
                for (s32 k = mNumSourceRefs; k > j; --k) {
                    auto& new_ref = mSourceRefs[k];
                    auto& prev_ref = mSourceRefs[k - 1];
                    new_ref.sensor = prev_ref.sensor;
                    new_ref.source = prev_ref.source;
                }
                mSourceRefs[j].sensor = 0;
                mSourceRefs[j].source = i;
                inserted = true;
                break;
            }
        }

        if (!inserted && mNumSourceRefs < mSourceRefs.size()) {
            mSourceRefs[mNumSourceRefs].sensor = 0;
            mSourceRefs[mNumSourceRefs].source = i;
            ++mNumSourceRefs;
        }
    }
}

// NON_MATCHING: block order
void AwarenessInstance::processSource(AwarenessSensorType type, const sead::Vector3f& pos,
                                      AwarenessSource* source, const sead::Matrix34f& source_mtx,
                                      bool a5) {
    if (mFlags.isOn(Flag::_20))
        return;

    if (!mSensors[s32(type)] || !source || !mSensors[s32(type)]->isEnabled())
        return;

    if (type == AwarenessSensorType::Sight && mFirstFilter) {
        auto* filter = mFirstFilter;
        while (!filter->isMatch(source)) {
            filter = mFirstFilter->mNext;
            if (!filter)
                return;
        }
    }
    if (type == AwarenessSensorType::Terror && source->_3c.isOff(mTerrorFlags.getDirect()))
        return;

    if (type == AwarenessSensorType::Sight && !a5)
        a5 = _328.isOff(source->_40.getDirect());

    const f32 level = source->getScaledLevel(s32(type));
    mSensors[s32(type)]->processSource(source, pos, getSensorMtx(type), source_mtx, mEyePosMaybe,
                                       level, a5);
}

void AwarenessInstance::updateHighestNoticeLevel() {
    mHighestNoticeLevel = 0;
    mHighestNoticeLevelSensor = -1;
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (!mSensors[i] || !mSensors[i]->getSources().isBufferReady())
            continue;
        const auto& sources = mSensors[i]->getSources();
        if (sources.size() < 1)
            continue;
        const u32 level = sources.get(0)->_a0;
        if (mHighestNoticeLevel < level) {
            mHighestNoticeLevel = level;
            mHighestNoticeLevelSensor = i;
        }
    }
}

bool AwarenessInstance::setSensorParam(const AwarenessSensorParam& param,
                                       AwarenessSensorType type) {
    auto* sensor = mSensors[s32(type)];
    if (!sensor || !sensor->setParam(&param))
        return false;
    updateMaxRangeMaybe();
    return true;
}

bool AwarenessInstance::setSightAngle(f32 angle) {
    if (!mSensors[0])
        return false;

    AwarenessSightParam param;
    if (!mSensors[0]->getActualParam(&param))
        return false;

    param.angle = angle;
    return mSensors[0]->setParam(&param);
}

bool AwarenessInstance::startPreparingForPreDelete() {
    bool done = true;
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i])
            done &= mSensors[i]->cancel();
    }
    if (mIsRegistered)
        disable();
    return done;
}

bool AwarenessInstance::isOwnSource(AwarenessSourceBase* source) const {
    auto* actor_source = sead::DynamicCast<AwarenessSource>(source);
    return actor_source && actor_source->mActorLink.hasProcById(mActor);
}

inline bool AwarenessInstance::acquireOwnActor(ActorLinkConstDataAccess* accessor) {
    return mActorLink.hasProc() && !mActorLink.isAccessingSpecifiedProcUnsafe(nullptr) &&
           acquireActor(&mActorLink, accessor);
}

inline bool AwarenessInstance::isActorNoDraw() {
    ActorLinkConstDataAccess accessor;
    if (!acquireOwnActor(&accessor))
        return true;
    return accessor.isNoDrawMaybe();
}

// NON_MATCHING: the original checks whether there is a sensor before it checks the source
void AwarenessInstance::calc() {
    if (mFlags.isOn(Flag::_20) || (mFlags.isOn(Flag::_4) && mFlags.isOff(Flag::_8)))
        return;

    if (isActorNoDraw())
        return;

    const bool a5 =
        mSensorFlags.isOn(sSensorFlags) && LODMgr::instance()->checkPlacementAreaFlag5();

    if (auto* awareness = Awareness::instance()) {
        const s32 num_links = awareness->mLinks.size();
        for (s32 i = 0; i < num_links; ++i) {
            auto* link = awareness->mLinks.get(i);
            if (!link)
                continue;

            auto* body = link->body;
            if (body && body->isAddedToWorld()) {
                auto* tag = sead::DynamicCast<AwarenessSourceUserTag>(body->getUserTag());
                if (!tag)
                    continue;

                auto* source = &tag->mSource;
                if (isOwnSource(source))
                    continue;

                sead::Matrix34f mtx;
                body->getTransform(&mtx);
                const sead::Vector3f pos = link->body->getPosition();
                processSource(AwarenessSensorType::Hearing, pos, source, mtx, a5);
            } else {
                ActorLinkConstDataAccess accessor;
                if (!acquireActor(&link->link, &accessor))
                    continue;

                auto* source = sead::DynamicCast<AwarenessSource>(accessor.getAwarenessSource());
                if (!source || isOwnSource(source))
                    continue;

                sead::Vector3f pos;
                accessor.getActorMtx().getTranslation(pos);
                processSource(AwarenessSensorType::Hearing, pos,
                              sead::DynamicCast<AwarenessSource>(accessor.getAwarenessSource()),
                              accessor.getActorMtx(), a5);
            }
        }
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i] && sFrequentlyUpdatedSensors.isOnBit(i))
            mSensors[i]->clearDetectedSources();
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i] && mSensors[i]->isEnabled())
            mSensors[i]->calc(false);
    }

    updateSourceRefs();
    updateHighestNoticeLevel();
}

// NON_MATCHING: processSource is only inlined once in the original
void AwarenessInstance::calc2() {
    if (isActorNoDraw())
        return;

    auto* awareness = Awareness::instance();
    if (!awareness)
        return;

    if (Awareness::sFlagsA0c.isOn(_32c.getDirect())) {
        if (mFlags.isOn(Flag::_40) || u32(awareness->mInstances.count) < Awareness::cNumInstancesA)
            mSensorFlags.set(0x10);
        else
            mSensorFlags.reset(0x10);
    }

    if (mFlags.isOn(Flag::_4) && mFlags.isOff(Flag::_8))
        return;

    if (mMaxRange <= 0.0f)
        return;

    const bool a5 =
        mSensorFlags.isOn(sSensorFlags) && LODMgr::instance()->checkPlacementAreaFlag5();

    mSources.clear();

    sead::SafeArray<bool, 4> busy;
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i] && sFrequentlyUpdatedSensors.isOnBit(i))
            continue;
        // XXX: this only has to be done once.
        for (s32 j = 0; j < mSensors.size(); ++j) {
            if (mSensors[j] && !sFrequentlyUpdatedSensors.isOnBit(j))
                busy[j] = mSensors[j]->isBusy();
            else
                busy[j] = true;
        }
    }

    {
        ActorLinkConstDataAccess actor;
        if (!acquireOwnActor(&actor))
            return;

        const sead::Vector3f pos = actor.getActorMtx().getTranslation();
        const s32 num_links = awareness->mLinks2.size();
        for (s32 i = 0; i < num_links; ++i) {
            auto* link = awareness->mLinks2.get(i);
            if (!link || !link->flags.isOn(mSensorFlags.getDirect()))
                continue;

            auto* body = link->body;
            if (body && body->isAddedToWorld()) {
                const sead::Matrix34f mtx = body->getTransform();
                const sead::Vector3f source_pos = mtx.getTranslation();
                const f32 distance = (pos - source_pos).length();
                if (distance > mMaxRange)
                    continue;

                auto* tag = sead::DynamicCast<AwarenessSourceUserTag>(body->getUserTag());
                if (!tag)
                    continue;

                auto* source = &tag->mSource;
                if (isOwnSource(source))
                    continue;

                processSource(AwarenessSensorType::Terror, source_pos, source, mtx, a5);
                mSources.add(source_pos, source, mtx, body->getLinearVelocity() * (1 / 30.0f), -1,
                             source->getScaledLevel(s32(AwarenessSensorType::Terror)), distance);
            } else {
                ActorLinkConstDataAccess accessor;
                if (!acquireActor(&link->link, &accessor))
                    continue;

                auto* source = sead::DynamicCast<AwarenessSource>(accessor.getAwarenessSource());
                if (!source || isOwnSource(source))
                    continue;

                sead::Vector3f source_pos;
                accessor.getActorMtx().getTranslation(source_pos);
                const f32 distance = (pos - source_pos).length();
                if (distance > mMaxRange)
                    continue;

                const auto& mtx = accessor.getActorMtx();
                if (!busy[0] && link->sensor_mask.isOnBit(0))
                    processSource(AwarenessSensorType::Sight, source_pos, source, mtx, a5);
                if (!busy[2] && link->sensor_mask.isOnBit(2))
                    processSource(AwarenessSensorType::Terror, source_pos, source, mtx, a5);
                if (!busy[3] && link->sensor_mask.isOnBit(3))
                    processSource(AwarenessSensorType::Worry, source_pos, source, mtx, a5);
                mSources.add(source_pos, source, mtx, accessor.getVelocity(), -1, 1.0f, distance);
            }
        }
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i] && !sFrequentlyUpdatedSensors.isOnBit(i))
            mSensors[i]->clearDetectedSources();
    }
}

bool AwarenessInstance::enable() {
    if (!isEnabled()) {
        auto* awareness = Awareness::instance();
        if (!awareness || !awareness->mInstances.registerInstance(this))
            return false;
        mIsRegistered = true;
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i])
            mSensors[i]->enable();
    }
    return true;
}

bool AwarenessInstance::isEnabled() const {
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i] && mSensors[i]->isEnabled())
            return true;
    }
    return mIsRegistered;
}

bool AwarenessInstance::enableSensor(AwarenessSensorType type) {
    if (!mSensors[s32(type)])
        return false;

    if (!isEnabled()) {
        auto* awareness = Awareness::instance();
        if (!awareness || !awareness->mInstances.registerInstance(this))
            return false;
        mIsRegistered = true;
    }

    mSensors[s32(type)]->enable();
    return true;
}

void AwarenessInstance::disableSensor(AwarenessSensorType type) {
    auto* sensor = mSensors[s32(type)];
    if (!sensor)
        return;

    sensor->clearSources();
    mSensors[s32(type)]->disable();

    if (!isEnabled()) {
        if (auto* awareness = Awareness::instance()) {
            awareness->mInstances.deregisterInstance(this);
            mIsRegistered = false;
        }
    }
}

void AwarenessInstance::setAllSensorScales(f32 scale) {
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i])
            mSensors[i]->setScale(scale);
    }
    updateMaxRangeMaybe();
}

void AwarenessInstance::setSensorScale(AwarenessSensorType type, f32 scale) {
    if (auto* sensor = mSensors[s32(type)])
        sensor->setScale(scale);
    updateMaxRangeMaybe();
}

// NON_MATCHING: the ends of both branches are merged in the original
void AwarenessInstance::removeFilter(AwarenessFilter* filter) {
    if (!mFirstFilter)
        return;

    if (mFirstFilter == filter) {
        mFirstFilter = filter->mNext;
        if (mFirstFilter)
            mFirstFilter->mPrev = nullptr;
        filter->mNext = nullptr;
        filter->mInstance = nullptr;
        filter->mPrev = nullptr;
        return;
    }

    AwarenessFilter* prev = nullptr;
    for (auto* it = mFirstFilter; it; it = it->mNext) {
        if (it == filter) {
            if (prev)
                prev->mNext = filter->mNext;
            if (filter->mNext)
                filter->mNext->mPrev = prev;
            filter->mNext = nullptr;
            filter->mInstance = nullptr;
            filter->mPrev = nullptr;
            return;
        }
        prev = it;
    }
}

f32 AwarenessInstance::getSensorScale(AwarenessSensorType type) const {
    auto* sensor = mSensors[s32(type)];
    return sensor ? sensor->getScale() : 0.0f;
}

}  // namespace ksys::act
