#include "Game/Actor/AI/aiLandHumGourmandEnemyNormal.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actAwarenessFilters.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LandHumGourmandEnemyNormal::NoticeType LandHumGourmandEnemyNormal::getNoticeType(s32 idx) const {
    static constexpr sead::SafeArray<NoticeType, 12> sNoticeTypes{{
        NoticeType::Player,
        NoticeType::OtherTarget,
        NoticeType::Bait,
        NoticeType::Sound,
        NoticeType::Terror,
        NoticeType::Explosives,
        NoticeType::SuspiciousPerson,
        NoticeType::Presence,
        NoticeType::ActiveAlly,
        NoticeType::UnwellAlly,
        NoticeType::Attack,
        NoticeType::FloatingObject,
    }};
    return sNoticeTypes.mBuffer[idx];
}

LandHumGourmandEnemyNormal::LandHumGourmandEnemyNormal(const InitArg& arg)
    : LandHumEnemyNormal(arg) {}

LandHumGourmandEnemyNormal::~LandHumGourmandEnemyNormal() = default;

bool LandHumGourmandEnemyNormal::init_(sead::Heap* heap) {
    if (!sead::DynamicCast<act::Enemy>(mActor))
        return false;
    *static_cast<AITreeVariableBase**>(mTargetBaitActorLink_a) = &mTargetBait;
    return LandHumEnemyNormal::init_(heap);
}

void LandHumGourmandEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    LandHumEnemyNormal::enter_(params);
    clearTargetBait();
    mRefindBaitTimer.reset(0);
}

void LandHumGourmandEnemyNormal::clearTargetBait() {
    if (auto* target_bait = getTargetBait()) {
        auto& bait = target_bait->link;
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->removeFlags(bait, 0x10);
        bait.reset();
    }
}

void LandHumGourmandEnemyNormal::calc_() {
    LandHumEnemyNormal::calc_();
}

void LandHumGourmandEnemyNormal::leave_() {
    LandHumEnemyNormal::leave_();
}

void LandHumGourmandEnemyNormal::loadParams_() {
    LandHumEnemyNormal::loadParams_();
    getStaticParam(&mRefindBaitTime_s, "RefindBaitTime");
    getStaticParam(&mEatArea_s, "EatArea");
    getStaticParam(&mEatNavType_s, "EatNavType");
    getAITreeVariable(&mTargetBaitActorLink_a, "TargetBaitActorLink");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

bool LandHumGourmandEnemyNormal::isBaitUnusable(ksys::act::BaseProcLink* bait) {
    if (isOutsideTerritory(mActor->getMtx().getTranslation(), bait, false))
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(bait, &accessor);
    ksys::act::ActorLinkConstDataAccess parent;
    accessor.acquireConnectedCalcParent(&parent);
    if (!parent.hasProc(mActor) && accessor.checkFlagBit(30))
        return true;
    if (isCatchTargetUncatchable(bait, mActor, 999, 999, sead::Mathf::pi()))
        return true;
    if (act::DynamicActor::isFlagA69Set(accessor))
        return true;
    return accessor.checkFlag25();
}

void LandHumGourmandEnemyNormal::setTargetBait(ksys::act::BaseProcLink* bait) {
    auto* target_bait = getTargetBait();
    if (!target_bait || target_bait->link == *bait)
        return;
    target_bait->link = *bait;
    if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
        links->addFlags(*bait, 0x10);
}

void LandHumGourmandEnemyNormal::changeToBaitFound(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    mRefindBaitTimer.reset(*mRefindBaitTime_s);

    ksys::act::ai::InlineParamPack params;
    params.addActor(*info.link, "TargetBait", -1);
    params.addBool(!info.flags.isOn(TargetInfo::Flag::NoNotice), "IsNotice", -1);
    changeChild("餌発見", &params);
    notifyFortress(info.pos);
}

bool LandHumGourmandEnemyNormal::findBait(TargetInfo* info, const NoticeResponse& response) {
    auto* target_bait = getTargetBait();
    if (target_bait && !isBaitUnusable(&target_bait->link)) {
        info->set(&target_bait->link);
        info->flags.set(TargetInfo::Flag::NoNotice);
        return true;
    }

    if (response.flags.isOn(0x2000))
        return false;
    auto* bait = findNearestBait();
    if (!bait->hasProcInCalcState())
        return false;
    info->set(bait);
    info->flags.change(TargetInfo::Flag::NoNotice, response.flags.isOn(0x4000));
    return true;
}

static s32 getEatNavType(s32 type) {
    switch (type) {
    case -1:
        return -1;
    case 0:
        return 2;
    case 1:
        return 13;
    case 2:
        return 15;
    default:
        return -1;
    }
}

// NON_MATCHING: the original has a separate epilogue for the early returns
ksys::act::BaseProcLink* LandHumGourmandEnemyNormal::findNearestBait() {
    auto* actor = mActor;
    if (!actor)
        return &ksys::act::getDummyBaseProcLink();
    auto* awareness = actor->getAwareness();
    if (!awareness)
        return &ksys::act::getDummyBaseProcLink();

    if (auto* links = getEnemyOrNpcNoticedActorLinks2(actor)) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        auto* link = links->findNearestLink(0x100, pos);
        if (link->hasProcInCalcState()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(link, &accessor);
            sead::Vector3f bait_pos;
            accessor.getActorMtx().getTranslation(bait_pos);
            if ((pos - bait_pos).length() <= *mEatArea_s && !isBaitUnusable(link) &&
                act::checkNavMeshLineOfSightTo(mActor, bait_pos, nullptr,
                                               getEatNavType(*mEatNavType_s))) {
                return link;
            }
        }
    }

    act::PlacedFoodFilter filter(mActor);
    while (auto* source = awareness->getSources().findNext(&filter)) {
        if (source->mDistanceMaybe > *mEatArea_s)
            break;
        auto* link = &source->source.mActorLink;
        if (isBaitUnusable(link))
            continue;
        sead::Vector3f bait_pos;
        source->mtx.getTranslation(bait_pos);
        if (act::checkNavMeshLineOfSightTo(mActor, bait_pos, nullptr,
                                           getEatNavType(*mEatNavType_s))) {
            return link;
        }
    }
    return &ksys::act::getDummyBaseProcLink();
}

void LandHumGourmandEnemyNormal::updateChildTarget() {
    if (!isCurrentChild("餌発見")) {
        LandHumEnemyNormal::updateChildTarget();
        return;
    }

    mRefindBaitTimer.update();
    auto* child = getCurrentChild();
    if (child->isChangeable() && mRefindBaitTimer.hasEnded()) {
        auto* bait = findNearestBait();
        if (bait->hasProcInCalcState()) {
            setTargetBait(bait);
            child->setDynamicParam(*bait, "TargetBait");
            mRefindBaitTimer.reset(*mRefindBaitTime_s);
        } else {
            clearTargetBait();
        }
    }
}

void LandHumGourmandEnemyNormal::onNoticeTargetSet(NoticeType type, const TargetInfo& info) {
    if (type == NoticeType::Bait)
        changeToBaitFound(info);
    else
        LandHumEnemyNormal::onNoticeTargetSet(type, info);
}

bool LandHumGourmandEnemyNormal::findNoticeTarget(TargetInfo* info,
                                                  const NoticeResponse& response) {
    if (response.type == NoticeType::Bait && findBait(info, response))
        return true;
    return LandHumEnemyNormal::findNoticeTarget(info, response);
}

void LandHumGourmandEnemyNormal::setNoticeTarget(NoticeType type, const TargetInfo& info) {
    switch (type) {
    case NoticeType::Bait:
        mActor->getMtx().getTranslation(mBaitFoundPos);
        setTargetBait(info.link);
        return;
    case NoticeType::FloatingObject: {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(info.link, &accessor);
        const u32 id = accessor.getBalloonHungActorBaseProcID();
        if (id != u32(-1)) {
            if (auto* awareness = mActor->getAwareness()) {
                act::ActorIdFilter filter(id);
                if (auto* source = awareness->getSources().findNext(&filter)) {
                    if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
                        links->addFlags(source->source.mActorLink, 0x10);
                }
            }
        }
        break;
    }
    default:
        break;
    }
    LandHumEnemyNormal::setNoticeTarget(type, info);
}

void LandHumGourmandEnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) {
    const auto type = getNoticeType(idx);
    if (isCurrentChild("餌発見")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::Bait;
            response->flags.set(0x4000);
        } else {
            response->type = NoticeType::None;
        }
        return;
    }

    if (isCurrentChild("見失い")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::Bait;
            response->flags.set(0x2000);
            return;
        }
    } else if (isCurrentChild("音気づき")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::Bait;
            response->flags.set(0x2000);
            return;
        }
    } else if (isCurrentChild("気配気づき")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::Bait;
            response->flags.set(0x2000);
            return;
        }
    } else if (isCurrentChild("攻撃反応")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::Bait;
            response->flags.set(0x2000);
            return;
        }
    } else if (isCurrentChild("浮遊物発見")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::Bait;
            response->flags.set(0x2000);
            return;
        }
    }
    LandHumEnemyNormal::getNoticeResponseOnChildEnd(response, idx);
}

// NON_MATCHING: order of the operands of a tst instruction
void LandHumGourmandEnemyNormal::getNoticeResponse(NoticeResponse* response, s32 idx) {
    const auto type = getNoticeType(idx);
    if (isCurrentChild("プレイヤー発見")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("攻撃反応")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("見失い")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("脅威感知")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("音気づき")) {
        if (type == NoticeType::Bait) {
            auto* target_bait = getTargetBait();
            if (target_bait && target_bait->link.hasProcInCalcState()) {
                response->type = NoticeType::None;
                return;
            }
        }
    } else if (isCurrentChild("餌発見")) {
        if (type == NoticeType::Bait) {
            response->type = NoticeType::None;
            return;
        }
        if (s32(type) <= s32(NoticeType::Terror)) {
            response->type = type;
            return;
        }

        ksys::act::ActorLinkConstDataAccess accessor;
        if (auto* target_bait = getTargetBait())
            ksys::act::acquireActor(&target_bait->link, &accessor);
        if (act::DynamicActor::isFlagA69Set(accessor) && type == NoticeType::FloatingObject)
            response->type = NoticeType::None;
        else
            response->type = type;
        return;
    }
    LandHumEnemyNormal::getNoticeResponse(response, idx);
}

void LandHumGourmandEnemyNormal::getNextStateOnChildEnd(NextStateInfo* next) {
    if (isCurrentChild("餌発見"))
        next->state = NextState::WaitOrGiveUp;
    else
        LandHumEnemyNormal::getNextStateOnChildEnd(next);
}

void LandHumGourmandEnemyNormal::getNextStateOnChildChangeable(NextStateInfo* next) {
    if (isCurrentChild("餌発見")) {
        if (auto* target_bait = getTargetBait()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&target_bait->link, &accessor);
            if (act::DynamicActor::isFlagA69Set(accessor))
                next->state = NextState::WaitOrGiveUp;
        }
    } else {
        LandHumEnemyNormal::getNextStateOnChildChangeable(next);
    }
}

void LandHumGourmandEnemyNormal::resetTargetAndChangeToWait() {
    if (*mIsTrgChangeUnderWaterState_a)
        changeToWaitOrGiveUp();
    else
        EnemyNormal::resetTargetAndChangeToWait();
}

}  // namespace uking::ai
