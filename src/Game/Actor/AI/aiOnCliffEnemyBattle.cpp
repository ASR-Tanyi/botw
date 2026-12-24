#include "Game/Actor/AI/aiOnCliffEnemyBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

OnCliffEnemyBattle::OnCliffEnemyBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OnCliffEnemyBattle::~OnCliffEnemyBattle() = default;

bool OnCliffEnemyBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void OnCliffEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mLostCounter_s;
    mLostTimer.setRange(time, time * 1.1f);
    changeToChase();
}

void OnCliffEnemyBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline s32 OnCliffEnemyBattle::calcAttackInterval() {
    auto* enemy = static_cast<act::Enemy*>(mActor);
    if (!enemy)
        return -1;
    const f32 intensity = *mAttackIntervalIntensity_s;
    return enemy->getAttackInterval().next(intensity);
}

inline void OnCliffEnemyBattle::setAttackTimer(s32 time) {
    if (time < 0)
        return;
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->getAttackTimer().reset(time);
}

inline void OnCliffEnemyBattle::changeToChase() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetAttentionPos(mActor), "TargetPos", -1);
    changeChild("追跡", &params);
}

inline void OnCliffEnemyBattle::changeToAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetAttentionPos(mActor), "TargetPos", -1);
    changeChild("攻撃", &params);
}

void OnCliffEnemyBattle::calc_() {
    const s32 target_state = getEnemyTargetStateMaybe(mActor);
    if (target_state != 2 && target_state != 5)
        mLostTimer.update();
    else
        mLostTimer.reset();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (mLostTimer.hasEnded()) {
            setFailed();
            return;
        }
        if (isCurrentChild("攻撃")) {
            setAttackTimer(calcAttackInterval());
            changeToChase();
        } else {
            setFailed();
        }
    } else if (child->isChangeable()) {
        if (mLostTimer.hasEnded()) {
            setFailed();
            return;
        }
        if (isCurrentChild("追跡")) {
            auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
            if (enemy && enemy->getAttackTimer().value <= sead::Mathf::epsilon() &&
                isTargetInAttackArea()) {
                changeToAttack();
            }
        }
    }
    child->setDynamicParam(getEnemyTargetAttentionPos(mActor), "TargetPos");
}

bool OnCliffEnemyBattle::isTargetInAttackArea() {
    auto* actor = mActor;
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    sead::Vector3f dir = -(pos - getEnemyTargetAttentionPos(actor));
    if (dir.normalize() > *mAttackDist_s)
        return false;

    sead::Matrix34f inv_mtx;
    inv_mtx.setInverse(actor->getMtx());
    sead::Vector3f local_dir;
    local_dir.setRotated(inv_mtx, dir);

    const f32 angle_h = ksys::util::normalizeAngle(std::atan2(local_dir.x, local_dir.z));
    if (sead::Mathf::abs(angle_h) > *mAttackAngleH_s)
        return false;

    const f32 distance_h = sead::Mathf::sqrt(local_dir.x * local_dir.x + local_dir.z * local_dir.z);
    const f32 angle_v = ksys::util::normalizeAngle(std::atan2(local_dir.y, distance_h));
    return *mAttackAngleVMin_s < angle_v && angle_v < *mAttackAngleVMax_s;
}

void OnCliffEnemyBattle::loadParams_() {
    getStaticParam(&mLostCounter_s, "LostCounter");
    getStaticParam(&mAttackDist_s, "AttackDist");
    getStaticParam(&mAttackAngleH_s, "AttackAngleH");
    getStaticParam(&mAttackAngleVMax_s, "AttackAngleVMax");
    getStaticParam(&mAttackAngleVMin_s, "AttackAngleVMin");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
}

}  // namespace uking::ai
