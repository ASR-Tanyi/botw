#include "Game/Actor/AI/aiMimicEnemyNormal.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actAwarenessFilters.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

MimicEnemyNormal::MimicEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

MimicEnemyNormal::~MimicEnemyNormal() = default;

void MimicEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void MimicEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void MimicEnemyNormal::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("プレイヤー発見")) {
            if (!getCurrentChild()->isFailed()) {
                setFinished();
                return;
            }
            resetEnemyTarget(mActor);
            changeToWait();
            return;
        }
        if (isCurrentChild("待機")) {
            if (!tryNoticePlayer(false))
                changeToWait();
            return;
        }
        if (isCurrentChild("擬態解除") || isCurrentChild("不審者発見")) {
            setFinished();
            return;
        }
    }

    if (getCurrentChild()->isChangeable()) {
        if (isCurrentChild("待機")) {
            if (tryNoticePlayer(false) || tryNoticePlayerInRange() ||
                tryNoticeSuspiciousPersonHit()) {
                return;
            }
        }
        if (!isCurrentChild("擬態解除") && isHitByActor()) {
            changeToEndMimicry();
            return;
        }
    }

    if (isCurrentChild("プレイヤー発見") && hasEnemyTarget(mActor))
        getCurrentChild()->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
}

// NON_MATCHING: the return value is computed before the filter is destroyed
bool MimicEnemyNormal::tryNoticePlayerInRange() {
    auto* actor = mActor;
    if (!actor)
        return false;

    if (auto* awareness = actor->getAwareness()) {
        const auto pos = actor->getMtx().getTranslation();
        act::PlayerFilter filter;
        bool is_disguised = false;
        while (auto* source = awareness->getSources().findNext(&filter)) {
            auto* target = &source->source.mActorLink;
            if (act::isActorInEnemyTeamOfLink(mActor, target)) {
                is_disguised = true;
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(target, &accessor);
                if (!accessor.isRidingMaybe())
                    continue;
            }

            if (isOutsideTerritory(source->_88, target, false))
                continue;
            if (sead::Mathf::abs(source->_88.y - pos.y) > 3.0f)
                return false;

            const f32 dz = source->_88.z - pos.z;
            const f32 dx = source->_88.x - pos.x;
            const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);
            if (is_disguised) {
                if (distance <= *mRideHorseMaskPlayerFindDist_s) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(target, &accessor);
                    sead::Vector3f target_pos;
                    accessor.getActorMtx().getTranslation(target_pos);
                    ksys::act::ai::InlineParamPack params;
                    params.addVec3(target_pos, "TargetPos", -1);
                    changeChild("不審者発見", &params);
                    return true;
                }
            } else if (distance <= *mPlayerForceFindDist_s) {
                setEnemyTarget(actor, *target, &source->mtx, nullptr);
                TargetInfo info;
                info.set(source);
                changeToPlayerFound(info);
                return true;
            }
        }
    }
    return false;
}

bool MimicEnemyNormal::tryNoticeSuspiciousPersonHit() {
    if (!act::hasBodyHitsForActor(mActor, false))
        return false;
    auto* target = &act::getBodyHit(mActor, 0)->actor_link;
    if (!ksys::act::isPlayerProfile(target))
        return false;
    if (!act::isActorInEnemyTeamOfLink(mActor, target))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(target, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("不審者発見", &params);
    return true;
}

bool MimicEnemyNormal::isHitByActor() const {
    auto* actor = mActor;
    if (!actor || !act::hasBodyHitsForActor(actor, false))
        return false;

    const s32 num_hits = act::getNumBodyHitsForActor(actor);
    for (s32 i = 0; i < num_hits; ++i) {
        auto* hit = act::getBodyHit(actor, i);
        if (!hit)
            continue;
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&hit->actor_link, &accessor);
        if (accessor.hasProc() && accessor.isMagneGrabbed())
            return true;
    }
    return false;
}

// NON_MATCHING: instruction order
void MimicEnemyNormal::changeToEndMimicry() {
    *mIsStartResetMimicry_a = true;
    setChemicalPowerEnabledAndResetVoltage(mActor, true);
    enableOnlyLockOnAndAutoAimAttClients(mActor);
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->getFlags().reset(0x10000);
    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F62BB8();

    mActor->getRootAi()->getMapUnitParams().setAITreeVariable("IsMimicry",
                                                              ksys::AIDefParamType::Bool, false);
    changeChild("擬態解除");
}

void MimicEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mPlayerForceFindDist_s, "PlayerForceFindDist");
    getStaticParam(&mRideHorseMaskPlayerFindDist_s, "RideHorseMaskPlayerFindDist");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

}  // namespace uking::ai
