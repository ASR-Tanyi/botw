#include "Game/Actor/AI/aiSandwormFindTarget.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUserTag.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

SandwormFindTarget::SandwormFindTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandwormFindTarget::~SandwormFindTarget() = default;

bool SandwormFindTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormFindTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mLostTimer_s;
    mLostTimer.setRange(time, time);

    if (isTargetInAttackRange(mActor) && isTargetReachable()) {
        if (isTargetLost())
            changeToThreaten();
        else
            changeToBattle();
    } else {
        changeToMove();
    }
    act::restoreTgtBodyContactLayer(mActor);
}

void SandwormFindTarget::leave_() {
    act::setTgtBodyContactLayerSensorQueryOnly(mActor);
}

void SandwormFindTarget::changeToMove() {
    auto* actor = mActor;
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(actor));
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    if (auto* sensor = act::getActorAttackSensor(actor)) {
        const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
        sensor->setAttackParams(0x2000, 0xc, attack->mPower.ref(), attack->mImpulseLarge.ref(), 0,
                                0, attack->mGuardBreakPower.ref(), -1, false, 1, -1);
    }
    changeChild("移動", &params);
}

void SandwormFindTarget::changeToThreaten() {
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(mActor));
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("威嚇", &params);
}

void SandwormFindTarget::changeToBattle() {
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(mActor));
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("戦闘", &params);
}

inline bool SandwormFindTarget::isTargetInAttackRange(ksys::act::Actor* actor) const {
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    const sead::Vector3f target_pos = getEnemyTargetPos(actor);
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return !(dx * dx + dz * dz > sead::Mathf::square(*mAttackRange_s));
}

inline bool SandwormFindTarget::isTargetLost() const {
    auto* actor = mActor;
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(actor));
    const auto pos = actor->getMtx().getTranslation();
    const f32 height = target_pos.y - pos.y;
    if (height < *mLostVMin_s || *mLostVMax_s < height)
        return true;
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mLostRange_s)
        return true;
    return isPosInNonAutoPlacementArea(target_pos);
}

inline bool SandwormFindTarget::isTargetReachable() const {
    auto* actor = mActor;
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(actor));
    auto* character = actor->getNavMeshCharacter();
    const f32 radius = character ? character->getRadius() : 0.0f;
    return act::checkNavMeshLineOfSightFromActor(actor, target_pos, nullptr, radius, 3.0f);
}

void SandwormFindTarget::calc_() {
    auto* actor = mActor;
    const bool is_lost = isTargetLost();
    mLostTimer.updateOrReset(is_lost);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("威嚇")) {
            setFailed();
        } else if (isCurrentChild("戦闘")) {
            if (child->isFinished())
                changeToMove();
            else
                changeToThreaten();
        } else {
            if (child->isFinished())
                changeToBattle();
            else
                changeToThreaten();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("威嚇")) {
            if (!is_lost && isTargetReachable()) {
                if (isTargetInAttackRange(actor))
                    changeToBattle();
                else
                    changeToMove();
            }
        } else if (mLostTimer.hasEnded()) {
            changeToThreaten();
        }
    }
}

void SandwormFindTarget::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
}

}  // namespace uking::ai
