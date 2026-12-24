#include "Game/Actor/AI/aiEnemyNoticeTerror.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoticeTerror::EnemyNoticeTerror(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNoticeTerror::~EnemyNoticeTerror() = default;

bool EnemyNoticeTerror::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyNoticeTerror::enter_(ksys::act::ai::InlineParamPack* params) {
    findTerrorSource(&mSource);
    mPrevSource = mSource;
    onSourceChanged(mPrevSource);

    const s32 time = *mWaitTime_s;
    mWaitTimer.setRange(time, time * 1.1f);
    mWaitTimer.reset();
    noticeTerrorSource();
}

void EnemyNoticeTerror::calc_() {
    if (mSource.flags.isOn(TerrorSource::Flag::Valid) && !(mSource == mPrevSource)) {
        mPrevSource = mSource;
        onSourceChanged(mPrevSource);
    }

    findTerrorSource(&mSource);
    mWaitTimer.updateOrReset(!mSource.flags.isOn(TerrorSource::Flag::Valid) &&
                             isTerrorSourceGone());

    auto* child = getCurrentChild();
    sead::Vector3f source_pos;
    if (getSourcePos(&source_pos))
        child->setDynamicParam(source_pos, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (mWaitTimer.hasEnded()) {
            if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
                links->removeFlags(mSource.link, 2);
            setFinished();
        } else if (isCurrentChild("気づき")) {
            changeToEscape();
        } else if (isCurrentChild("逃走")) {
            changeToGaze();
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (mWaitTimer.hasEnded()) {
            if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
                links->removeFlags(mSource.link, 2);
            setFinished();
        } else if (isCurrentChild("眺める")) {
            const sead::Vector3f target_pos = source_pos;
            const sead::Vector3f pos = mActor->getMtx().getTranslation();
            const f32 dx = target_pos.x - pos.x;
            const f32 dz = target_pos.z - pos.z;
            const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);
            const f32 height = target_pos.y - pos.y;
            if (distance < *mNoWarnDist_s && *mNoWarnHeightMin_s < height &&
                height < *mNoWarnHeightMax_s) {
                changeToEscape();
            }
        }
    }
}

void EnemyNoticeTerror::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: address of the detected sources
bool EnemyNoticeTerror::isTerrorSourceGone() const {
    bool is_gone = true;
    if (auto* awareness = mActor->getAwareness()) {
        const s32 num = awareness->getSources().size();
        for (s32 i = 1; i <= num; ++i) {
            auto* source = awareness->getSource(i - 1);
            if (!source)
                continue;
            if (source->mDistanceMaybe > *mNoTerrorDist_s)
                break;
            if (source->source.mActorLink == mPrevSource.link ||
                (mPrevSource.flags.isOn(TerrorSource::Flag::_2) &&
                 (source->source.checkFlag(3) || source->source.checkFlag(4)))) {
                is_gone = false;
                break;
            }
        }
    }
    return is_gone;
}

inline void EnemyNoticeTerror::TerrorSource::getPos(sead::Vector3f* out) {
    if (link.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        accessor.getActorMtx().getTranslation(*out);
    } else {
        *out = pos;
    }
}

bool EnemyNoticeTerror::getSourcePos(sead::Vector3f* pos) {
    if (mSource.flags.isOn(TerrorSource::Flag::Valid)) {
        mSource.getPos(pos);
        return true;
    }
    if (mPrevSource.flags.isOn(TerrorSource::Flag::Valid)) {
        mPrevSource.getPos(pos);
        return true;
    }
    return false;
}

void EnemyNoticeTerror::changeToGaze() {
    sead::Vector3f pos;
    getSourcePos(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("眺める", &params);
}

void EnemyNoticeTerror::changeToNotice() {
    sead::Vector3f pos;
    getSourcePos(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("気づき", &params);
}

void EnemyNoticeTerror::changeToEscape() {
    sead::Vector3f pos;
    getSourcePos(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("逃走", &params);
}

void EnemyNoticeTerror::noticeTerrorSource() {
    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    auto* target = getEnemyTargetLink(mActor);
    if ((target && *target == mSource.link) ||
        (links && links->hasLinkWithFlags(mSource.link, 2, false))) {
        changeToEscape();
        return;
    }
    if (links)
        links->addFlags(mSource.link, 2);
    changeToNotice();
}

bool EnemyNoticeTerror::findTerrorSource(TerrorSource* source) {
    source->reset();

    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;
    auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Terror);
    if (!sensor)
        return false;
    const auto& sources = sensor->getSources();
    if (sources.size() < 1)
        return false;
    auto* detected_source = sources.get(0);
    if (!detected_source)
        return false;

    source->link = detected_source->source.mActorLink;
    source->pos = detected_source->_88;
    source->flags.set(TerrorSource::Flag::Valid);
    if (detected_source->source.checkFlag(3) || detected_source->source.checkFlag(4))
        source->flags.set(TerrorSource::Flag::_2);
    return true;
}

void EnemyNoticeTerror::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mNoWarnDist_s, "NoWarnDist");
    getStaticParam(&mNoWarnHeightMin_s, "NoWarnHeightMin");
    getStaticParam(&mNoWarnHeightMax_s, "NoWarnHeightMax");
    getStaticParam(&mNoTerrorDist_s, "NoTerrorDist");
}

}  // namespace uking::ai
