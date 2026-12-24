#include "Game/Actor/AI/aiLandHumEnemyNormal.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

class FlyingBalloonFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

LandHumEnemyNormal::NoticeType LandHumEnemyNormal::getNoticeType(s32 idx) const {
    static constexpr sead::SafeArray<NoticeType, 11> sNoticeTypes{{
        NoticeType::Player,
        NoticeType::OtherTarget,
        NoticeType::Sound,
        NoticeType::Terror,
        NoticeType::Explosives,
        NoticeType::FloatingObject,
        NoticeType::SuspiciousPerson,
        NoticeType::Presence,
        NoticeType::ActiveAlly,
        NoticeType::UnwellAlly,
        NoticeType::Attack,
    }};
    return sNoticeTypes.mBuffer[idx];
}

LandHumEnemyNormal::LandHumEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

LandHumEnemyNormal::~LandHumEnemyNormal() = default;

bool LandHumEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void LandHumEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void LandHumEnemyNormal::calc_() {
    EnemyNormal::calc_();
}

void LandHumEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void LandHumEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mTerrorIgnoreDist_s, "TerrorIgnoreDist");
    getStaticParam(&mExplosivesSearchDist_s, "ExplosivesSearchDist");
    getStaticParam(&mExplosivesSearchSpeed_s, "ExplosivesSearchSpeed");
    getStaticParam(&mExplosivesSearchAng_s, "ExplosivesSearchAng");
}

bool LandHumEnemyNormal::findTerrorSource(TargetInfo* info, const NoticeResponse& response) {
    const auto is_far_from_home = [this] {
        if (!mActor)
            return false;
        const auto pos = mActor->getMtx().getTranslation();
        sead::Vector3f home_pos;
        mActor->getHomePos(&home_pos);
        const f32 dx = pos.x - home_pos.x;
        const f32 dz = pos.z - home_pos.z;
        return sead::Mathf::sqrt(dx * dx + dz * dz) >= *mTerrorIgnoreDist_s;
    };
    if (!is_far_from_home() && EnemyNormal::findTerrorSource(info, response))
        return true;

    auto* enemy_level = mActor->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!enemy_level || !enemy_level->mIsEscapeBomb.ref())
        return false;
    auto* explosives = findNearbyExplosives(mActor, true, *mExplosivesSearchDist_s,
                                            *mExplosivesSearchSpeed_s, *mExplosivesSearchAng_s);
    if (!explosives->hasProcInCalcState())
        return false;
    info->set(explosives);
    return true;
}

bool LandHumEnemyNormal::findNoticeTarget(TargetInfo* info, const NoticeResponse& response) {
    switch (response.type) {
    case NoticeType::Explosives: {
        auto* character = mActor->getNavMeshCharacter();
        if (character && character->getMaterial() == 0x17)
            break;

        auto* enemy_level = mActor->getParam()->getRes().mGParamList->getEnemyLevel();
        if (enemy_level && enemy_level->mIsKickBomb.ref()) {
            auto* explosives =
                findNearbyExplosives(mActor, true, *mExplosivesSearchDist_s,
                                     *mExplosivesSearchSpeed_s, *mExplosivesSearchAng_s);
            if (explosives->hasProcInCalcState()) {
                info->set(explosives);
                return true;
            }
        }
        break;
    }
    case NoticeType::FloatingObject: {
        FlyingBalloonFilter filter;
        if (auto* source = findAwarenessTargetWithFilter(false, &filter, response.range,
                                                         response.flags.isOn(0x40))) {
            info->set(source);
            return true;
        }
        break;
    }
    default:
        break;
    }
    return false;
}

void LandHumEnemyNormal::onNoticeTargetSet(NoticeType type, const TargetInfo& info) {
    switch (type) {
    case NoticeType::Explosives:
        changeToDangerAvoidance(info);
        break;
    case NoticeType::FloatingObject:
        changeToFloatingObjectFound(info);
        break;
    default:
        break;
    }
}

void LandHumEnemyNormal::changeToDangerAvoidance(const TargetInfo& info) {
    auto* target = info.link;
    if (!ksys::act::isPlayerProfile(target)) {
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->addFlags(*target, 4);
    }

    ksys::act::ai::InlineParamPack params;
    params.addActor(*target, "TargetActor", -1);
    changeChild("危険回避", &params);
    notifyFortress(info.pos);
}

void LandHumEnemyNormal::changeToFloatingObjectFound(const TargetInfo& info) {
    ksys::act::ai::InlineParamPack params;
    params.addActor(*info.link, "TargetActor", -1);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(info.link, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("浮遊物発見", &params);
    notifyFortress(info.pos);
}

void LandHumEnemyNormal::getNextStateOnChildChangeable(NextStateInfo* next) {
    if (isCurrentChild("浮遊物発見") && !mFloatingObject.hasProcInCalcState())
        next->state = NextState::WaitOrGiveUp;
    else
        EnemyNormal::getNextStateOnChildChangeable(next);
}

void LandHumEnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) {
    if (isCurrentChild("危険回避"))
        response->type = NoticeType::None;
    else
        EnemyNormal::getNoticeResponseOnChildEnd(response, idx);
}

void LandHumEnemyNormal::getNoticeResponse(NoticeResponse* response, s32 idx) {
    const auto type = getNoticeType(idx);
    if (isCurrentChild("危険回避")) {
        response->type = NoticeType::None;
        return;
    }
    if (isCurrentChild("脅威感知")) {
        if (type == NoticeType::Explosives) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("浮遊物発見")) {
        switch (type) {
        case NoticeType::SuspiciousPerson:
        case NoticeType::Presence:
        case NoticeType::ActiveAlly:
        case NoticeType::UnwellAlly:
        case NoticeType::FloatingObject:
            response->type = NoticeType::None;
            return;
        case NoticeType::Sound:
            response->flags.set(0xf);
            return;
        default:
            break;
        }
    }
    EnemyNormal::getNoticeResponse(response, idx);
}

void LandHumEnemyNormal::getNextStateOnChildEnd(NextStateInfo* next) {
    if (isCurrentChild("浮遊物発見"))
        next->state = NextState::WaitOrGiveUp;
    else if (isCurrentChild("危険回避"))
        next->state = NextState::WaitOrGiveUp;
    else
        EnemyNormal::getNextStateOnChildEnd(next);
}

void LandHumEnemyNormal::updateChildTarget() {
    if (isCurrentChild("浮遊物発見")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mFloatingObject, &accessor);
        if (accessor.hasProc()) {
            sead::Vector3f target_pos;
            accessor.getActorMtx().getTranslation(target_pos);
            getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
        }
        return;
    }
    EnemyNormal::updateChildTarget();
}

void LandHumEnemyNormal::setNoticeTarget(NoticeType type, const TargetInfo& info) {
    if (type == NoticeType::FloatingObject)
        mFloatingObject = *info.link;
    else
        EnemyNormal::setNoticeTarget(type, info);
}

bool FlyingBalloonFilter::isMatch(ksys::act::AwarenessSourceBase* source) {
    auto* actor_source = sead::DynamicCast<ksys::act::AwarenessSource>(source);
    if (!actor_source)
        return false;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&actor_source->mActorLink, &accessor);
    return accessor.isFlyingBalloon();
}

}  // namespace uking::ai
