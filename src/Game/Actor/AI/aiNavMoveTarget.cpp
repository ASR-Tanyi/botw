#include "Game/Actor/AI/aiNavMoveTarget.h"
#include <limits>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"

namespace uking::ai {

// NON_MATCHING: the original initializes the size of the list later
NavMoveTarget::NavMoveTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NavMoveTarget::~NavMoveTarget() = default;

bool NavMoveTarget::init_(sead::Heap* heap) {
    requestEnemyNavSearchControl(mActor);

    if (*mVibrateCheckTime_s > 0) {
        if (!mRefPosVibrateChecker.acquire(heap, mRefPosVibrateCheckerForAI_a))
            return false;
        mRefPosVibrateChecker->setMemoryStep(3.0f);
        mRefPosVibrateChecker->setCheckFrame(*mVibrateCheckTime_s);
    }

    if (*mRotVibrateCheckTime_s > 0) {
        if (!mRefVelRotVibrateChecker.acquire(heap, mRefVelRotVibrateCheckerforAI_a))
            return false;
        mRefVelRotVibrateChecker->init(3.0f, *mRotVibrateCheckTime_s);
    }

    return true;
}

// NON_MATCHING: the address of mWeaponIdx_s is calculated earlier in the original
void NavMoveTarget::loadParams_() {
    getStaticParam(&mVibrateCheckTime_s, "VibrateCheckTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mUseCharacterRadius_s, "UseCharacterRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
    getStaticParam(&mIsLastLineReachCheck_s, "IsLastLineReachCheck");
    getStaticParam(&mRotVibrateCheckTime_s, "RotVibrateCheckTime");
}

void NavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    resetVibrateCheckers();

    auto* actor = mActor;
    auto* character = actor->getNavMeshCharacter();
    if (character) {
        mNavSearchControl = getEnemyNavSearchControl(actor);
        if (mNavSearchControl && isOnNavMesh()) {
            _50.clear();

            if (!character->hasHavokAI())
                ksys::phys::HavokAI::instance()->addCharacter(character);

            if (*mUseCharacterRadius_s)
                mNavSearchControl->useCharacterRadius();
            else
                mNavSearchControl->setPathRadius(0.2f);

            selectMoveChild();
            return;
        }
    }
    changeToLookAround();
}

void NavMoveTarget::resetVibrateCheckers() {
    if (mRefPosVibrateChecker.isValid())
        mRefPosVibrateChecker->reset();
    if (mRefVelRotVibrateChecker.isValid())
        mRefVelRotVibrateChecker->reset();
}

void NavMoveTarget::changeToLookAround() {
    resetVibrateCheckers();

    const sead::Vector3f target_pos = getTargetPos();
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild("見まわす", &child_params);
}

void NavMoveTarget::selectMoveChild() {
    if (!isOnNavMesh() || !isTargetNearNavMesh()) {
        changeToLookAround();
        return;
    }

    auto* character = mActor->getNavMeshCharacter();
    if (character && character->isStoppedMaybe())
        character->resumeMaybe();

    if (isTargetReachableWithRadius()) {
        if (isCurrentChild("直進")) {
            auto* child = getCurrentChild();
            if (!child->isFinished() && !child->isFailed()) {
                mRepathTimer.reset(*mRepathTime_s);
                return;
            }
        }
        changeToGoStraight();
        return;
    }

    if (mNavSearchControl->state == act::NavSearchControl::State::Found) {
        character = mActor->getNavMeshCharacter();
        if (character && !character->getGoal().isNan()) {
            sead::Vector3f goal;
            goal = character->getGoal();
            if (!isTargetTooFar()) {
                changeToMove(goal);
                return;
            }
        }
    }

    mRepathTimer.reset(*mRepathTime_s);
    requestPathToTarget();
    if (isCurrentChild("直進") || isCurrentChild("移動")) {
        if (!getCurrentChild()->isFailed())
            return;
    }
    changeToLookAround();
}

// NON_MATCHING: block order
void NavMoveTarget::calc_() {
    using State = act::NavSearchControl::State;

    if (!mNavSearchControl) {
        setFailed();
        return;
    }

    if (isFinished() || isFailed())
        return;

    const bool is_moving = isCurrentChild("直進") || isCurrentChild("移動");
    if (is_moving) {
        updateVibrateCheckers();
        if (isVibrating())
            setFailed();
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ジャンプ") || isCurrentChild("脱出")) {
            selectMoveChild();
            return;
        }

        if (isCurrentChild("見まわす")) {
            if (mNavSearchControl && mNavSearchControl->state == State::Requested)
                changeToLookAround();
            else
                setFailed();
            return;
        }

        if (is_moving) {
            if (isTargetWithinReach()) {
                if ((!*mIsLastLineReachCheck_s || isTargetReachable()) && canAttackTargetMaybe()) {
                    setFinished();
                    return;
                }
                if (!isTargetOnNavMesh()) {
                    setFailed();
                    return;
                }
            }

            if (getCurrentChild()->isFailed() && mNavSearchControl->state == State::None) {
                if (isCurrentChild("直進")) {
                    mRepathTimer.reset(*mRepathTime_s);
                    requestPathToTarget();
                    changeToLookAround();
                } else {
                    selectMoveChild();
                }
                return;
            }

            if (getCurrentChild()->isFinished() && isCurrentChild("移動") &&
                !isTargetWithinReach()) {
                if (mNavSearchControl->state == State::Requested)
                    return;
                mRepathTimer.reset(*mRepathTime_s);
                requestPathToTarget();
                changeToMove(getTargetPos());
                getCurrentChild()->setDynamicParam(getTargetPos(), "TargetPos");
                return;
            }

            setFailed();
            return;
        }
    } else if (is_moving) {
        if (getCurrentChild()->isChangeable() && isTargetWithinReach()) {
            bool can_finish = canAttackTargetMaybe();
            if (*mIsLastLineReachCheck_s)
                can_finish &= isTargetReachable();
            if (can_finish) {
                setFinished();
                return;
            }

            if (!isTargetOnNavMesh()) {
                setFailed();
                return;
            }

            if (mNavSearchControl->state == State::None) {
                selectMoveChild();
                return;
            }

            if (mNavSearchControl->state == State::Reached) {
                setFinished();
                return;
            }
        }

        if (getCurrentChild()->isChangeable() && isTargetTooFar() && isCurrentChild("移動")) {
            setFailed();
            return;
        }

        if (mNavSearchControl->_c == 1) {
            changeToJump();
            return;
        }

        if (mNavSearchControl->state == State::Found) {
            auto* character = mActor->getNavMeshCharacter();
            if (character && !character->getGoal().isNan()) {
                sead::Vector3f goal;
                goal = character->getGoal();
                if (isCurrentChild("移動")) {
                    mNavSearchControl->state = State::None;
                    mRepathTimer.reset(*mRepathTime_s);
                    getCurrentChild()->setDynamicParam(goal, "TargetPos");
                } else {
                    changeToMove(goal);
                }
                return;
            }
        }

        if (mNavSearchControl->state == State::PartiallyFound) {
            changeToLookAround();
            return;
        }

        if (mRepathTimer.value <= sead::Mathf::epsilon()) {
            selectMoveChild();
            return;
        }

        mRepathTimer.update();
        if (isCurrentChild("直進"))
            getCurrentChild()->setDynamicParam(getTargetPos(), "TargetPos");
        return;
    }

    if (isCurrentChild("見まわす")) {
        if (mNavSearchControl->state == State::Found) {
            auto* character = mActor->getNavMeshCharacter();
            if (character && !character->getGoal().isNan()) {
                sead::Vector3f goal;
                goal = character->getGoal();
                if (isTargetTooFar())
                    setFailed();
                else
                    changeToMove(goal);
            }
        }
        return;
    }

    if (isCurrentChild("待機")) {
        if (isTargetWithinReach()) {
            if (!*mIsLastLineReachCheck_s || isTargetReachable())
                setFinished();
        } else {
            selectMoveChild();
        }
    }
}

void NavMoveTarget::updateVibrateCheckers() {
    if (mRefPosVibrateChecker.isValid()) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        mRefPosVibrateChecker->update(pos);
    }
    if (mRefVelRotVibrateChecker.isValid())
        mRefVelRotVibrateChecker->update(mActor);
}

bool NavMoveTarget::isVibrating() {
    if (mRefPosVibrateChecker.isValid()) {
        const auto* checker = mRefPosVibrateChecker.getValue();
        if (checker->hasStuckTimerEnded() || checker->isHistoryWithinSize(0.05f))
            return true;
    }
    if (mRefVelRotVibrateChecker.isValid() && mRefVelRotVibrateChecker->isVibrating())
        return true;
    return false;
}

bool NavMoveTarget::isTargetWithinReach() {
    const f32 distance = getDistanceToTarget();
    if (distance <= *mReachTargetArea_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s))
        return true;
    return mNavSearchControl->state == act::NavSearchControl::State::Reached;
}

bool NavMoveTarget::canAttackTargetMaybe() {
    auto* actor = mActor;
    if (!actor)
        return false;
    if (!hasEnemyTarget(actor))
        return true;
    if (ksys::act::isEnemyProfile(actor))
        return act::isEnemyFightingMaybe(actor, false);

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    const f32 max_distance =
        *mReachTargetArea_s + act::getWeaponAttackRange(actor, *mWeaponIdx_s) + 3.0f;
    sead::Vector3f dir;
    actor->getMtx().getBase(dir, 2);
    return act::isPosInConeAndUnobstructed(getEnemyTargetAttentionPos(actor), pos, dir,
                                           max_distance, -0.6f, 0.6f, sead::Mathf::pi(),
                                           std::numeric_limits<f32>::max(), 0);
}

// NON_MATCHING: stack
bool NavMoveTarget::requestPathToTarget() {
    const sead::Vector3f target_pos = getTargetPos();
    auto* character = mActor->getNavMeshCharacter();
    if (!character)
        return false;

    sead::Vector3f goal;
    if (!character->findClosestPos(&goal, target_pos, 3.0f).isValid())
        return false;

    sead::Vector3f dir{goal.x - mTargetPos_d->x, 0, goal.z - mTargetPos_d->z};
    if (sead::Mathf::sqrt(dir.x * dir.x + dir.z * dir.z) >= 0.5f) {
        dir.normalize();
        goal += dir;
    }

    mNavSearchControl->requestPath(goal);
    return true;
}

void NavMoveTarget::changeToJump() {
    resetVibrateCheckers();
    mNavSearchControl->_c = 0;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f target_pos = mNavSearchControl->_10;
    target_pos -= actor_pos;
    target_pos.y = 0;
    target_pos.normalize();
    target_pos *= 3.0f;
    target_pos += mNavSearchControl->_10;

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild("ジャンプ", &child_params);
}

void NavMoveTarget::leave_() {
    if (!mNavSearchControl)
        return;
    mNavSearchControl->clearPath();
    mNavSearchControl->state = act::NavSearchControl::State::None;
}

bool NavMoveTarget::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void NavMoveTarget::changeToGoStraight() {
    mNavSearchControl->state = act::NavSearchControl::State::None;
    mNavSearchControl->clearPath();
    mRepathTimer.reset(*mRepathTime_s);

    const sead::Vector3f target_pos = getTargetPos();
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild("直進", &child_params);
}

bool NavMoveTarget::isTargetReachable() {
    const sead::Vector3f target_pos = getTargetPos();
    auto* character = mActor->getNavMeshCharacter();
    const f32 radius = character ? character->getRadius() : 0.0f;
    return act::checkNavMeshLineOfSightTo(mActor, target_pos, nullptr, radius, -1);
}

bool NavMoveTarget::isTargetReachableWithRadius() {
    const sead::Vector3f target_pos = getTargetPos();
    auto* character = mActor->getNavMeshCharacter();
    const f32 radius = character ? character->getRadius() : 0.0f;
    return act::checkNavMeshLineOfSightFromActor(mActor, target_pos, nullptr, radius, 10.0f);
}

void NavMoveTarget::updateTargetPos(sead::Vector3f* pos) {
    if (pos)
        pos->set(*mTargetPos_d);
}

inline bool NavMoveTarget::isOnNavMesh() const {
    auto* character = mActor->getNavMeshCharacter();
    return character && character->getMaterial() != 23;
}

inline void NavMoveTarget::changeToMove(const sead::Vector3f& pos) {
    mNavSearchControl->state = act::NavSearchControl::State::None;
    mRepathTimer.reset(*mRepathTime_s);

    const sead::Vector3f target_pos = pos;
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild("移動", &child_params);
}

inline f32 NavMoveTarget::getDistanceToTarget() {
    sead::Vector3f diff = getTargetPos();
    diff -= mActor->getMtx().getTranslation();
    if (isCurrentChild("直進"))
        diff.y = 0;
    return diff.length();
}

inline bool NavMoveTarget::isTargetNearNavMesh() {
    auto* character = mActor->getNavMeshCharacter();
    if (!character)
        return false;
    sead::Vector3f closest_pos;
    return character->sub_7100F760F0(&closest_pos, getTargetPos(), 3.5f).isValid();
}

inline bool NavMoveTarget::isTargetOnNavMesh() {
    const sead::Vector3f target_pos = getTargetPos();
    auto* character = mActor->getNavMeshCharacter();
    if (!character)
        return false;
    sead::Vector3f closest_pos;
    return character->findClosestPos(&closest_pos, target_pos, 3.0f).isValid();
}

inline bool NavMoveTarget::isTargetTooFar() const {
    auto* character = mActor->getNavMeshCharacter();
    return character && character->getRemainingDistance() >= *mTooFarDist_s;
}

}  // namespace uking::ai
