#include "Game/Actor/AI/aiMagicBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

MagicBattle::MagicBattle(const InitArg& arg) : EnemyBattle(arg) {}

MagicBattle::~MagicBattle() = default;

bool MagicBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void MagicBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    requestCreateMagic();
    mCanUseMagic = false;
    EnemyBattle::enter_(params);
}

void MagicBattle::leave_() {
    EnemyBattle::leave_();
    mMagicHandle.deleteProc();
}

inline void MagicBattle::requestCreateMagic() {
    auto* actor = mActor;
    ksys::act::InstParamPack params;
    sead::FixedSafeString<32> name;
    params->addPosition(actor->getMtx().getTranslation());
    setupMagicCreateParams(&name, &params);
    ksys::act::ActorCreator::instance()->requestCreateActor(
        name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mMagicHandle,
        &params, nullptr, 1);
}

void MagicBattle::calc_() {
    mCanUseMagic = s32(sead::GlobalRandom::instance()->getU32(100)) < *mMagicPer_s;

    if (mMagicHandle.hasProcCreationFailed())
        mMagicHandle.deleteProcIfFailed();
    if (!mMagicHandle.isAllocatedOrFailed())
        requestCreateMagic();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("魔法攻撃")) {
            resetAttackIntervalTimer();
            changeToBattlePrepare();
            return;
        }
    } else if (child->isChangeable() && isCurrentChild("戦闘準備") && canChangeToMagicAttack()) {
        changeToMagicAttack();
        return;
    }

    if (isCurrentChild("魔法攻撃"))
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
    else
        EnemyBattle::calc_();
}

void MagicBattle::changeToMagicAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addPointer(&mMagicHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("魔法攻撃", &params);
}

void MagicBattle::setupMagicCreateParams(sead::BufferedSafeString* name,
                                         ksys::act::InstParamPack* params) {
    auto* actor = mActor;
    name->copy(mMagicName_s);

    f32 power;
    if (*mAttackPowDirect_s >= 0)
        power = *mAttackPowDirect_s;
    else
        power =
            actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref() * *mAttackRatio_s;
    (*params)->add(s32(power), "AttackPower");
    (*params)->add(f32(*mEnlargeTime_s), "ScaleTime");
    (*params)->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");
    ksys::act::ActorCreator::addScale(*params, *mBreathSize_s);
}

bool MagicBattle::canChangeToMagicAttack() {
    if (!mCanUseMagic)
        return false;
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;
    return tryStartGlobalNoAtkTime();
}

void MagicBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mMagicName_s, "MagicName");
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mAttackPowDirect_s, "AttackPowDirect");
}

}  // namespace uking::ai
