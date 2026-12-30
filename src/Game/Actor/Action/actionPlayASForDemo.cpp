#include "Game/Actor/Action/actionPlayASForDemo.h"
#include <cmath>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Ik/physIkControllerBase.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

PlayASForDemo::PlayASForDemo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PlayASForDemo::~PlayASForDemo() = default;

bool PlayASForDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PlayASForDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* physics = mActor->getPhysics())
        physics->resetFrozenState();

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    mHasBaseMtx = false;
    mIsMotionTypeSaved = false;
    if (actor->get7d0())
        mHasBaseMtx = true;
    initBaseMtx();

    if (getAnimeDrivenSettings() == 1) {
        if (auto* list = mActor->getASList())
            list->startAnimDrivenMotionMaybe("Root");
    }

    playDemoAS();
    _a8 = mSlot < ksys::as::getNumSlotsMaybe(as_list->getSlots()) &&
          as_list->getSlots()[mSlot].sub_71011653C4();

    if (getAnimeDrivenSettings() == 1 && mHasBaseMtx && _a8) {
        auto* target = mActor;
        if (auto* physics = target->getPhysics())
            physics->updateMotionTypeRelatedFlags();
        target->sub_71011DAC3C(2, true);
        target->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_10);
    }

    if (auto* physics = mActor->getPhysics()) {
        physics->clothVisibleStuff();
        physics->clothVisibleStuff_0(*mClothWarpMode_d);
        physics->setInDemo();
    }

    if (auto* ik_controller = actor->getIkController())
        ik_controller->reset();
}

void PlayASForDemo::initBaseMtx() {
    sead::Matrix34f mtx;
    mtx.makeZero();
    if (mHasBaseMtx && mActor->get7d0()) {
        const sead::Matrix34f& base = *mActor->get7d0();
        const f32 x = base(0, 2);
        const f32 z = base(2, 2);
        sead::Vector3f translation;
        base.getTranslation(translation);
        if (mActor->getName() != "TwnObj_HyruleCastleAncientPole_Past_A_01" ||
            mActor->getMapObject()) {
            sead::Matrix34f rotate, translate;
            rotate.makeR({0, std::atan2(x, z), 0});
            translate.makeT(translation);
            mtx.setMul(translate, rotate);
        }
    }
    mBaseMtx = mtx;
}

void PlayASForDemo::calc_() {
    if (getAnimeDrivenSettings() != 1) {
        act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
        act::reduceAngularVelocityByRatio(mActor, 0);
    }

    if (isFailed())
        return;

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    if (shouldSyncFrame()) {
        const f32 frame = getSyncFrame();
        if (frame >= 0.0f)
            as_list->setFrameMaybe(frame, mSlot, 0);
    }

    if (mHasBaseMtx) {
        if (getAnimeDrivenSettings() == 1)
            applyAnimDrivenMotion();
    } else if (getAnimeDrivenSettings() == 1) {
        if (as_list->checkEventOnAnySlot(0xd, nullptr, &ksys::as::ASPlayer::checkHoldEvent, true)) {
            if (!mIsMotionTypeSaved) {
                mIsMotionTypeSaved = true;
                mCCAccessor.saveMotionType(mCCAccessor.getCharacterController(actor));
            }
            act::ensureFreeMovingState(actor);
        } else if (act::isInFreeMovingState(actor)) {
            mIsMotionTypeSaved = false;
            mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(actor));
        }
        applyAnimDrivenMotionForDemo();
    }

    if (isFinishedAS(mSlot, getSeqBank()))
        setFinished();
}

void PlayASForDemo::applyAnimDrivenMotion() {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list || !mHasBaseMtx || !actor->get7d0())
        return;

    sead::Matrix34f anim_mtx;
    as_list->sub_710115D4A4(getSyncFrame(), &anim_mtx, true);
    sead::Matrix34f mtx;
    mtx.setMul(mBaseMtx, anim_mtx);

    auto* controller = actor->getCharacterController();
    auto* body = actor->getMainBody();
    if (controller) {
        controller->setLinearVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
    } else if (body) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    } else {
        actor->setPhysicsMtx(mtx);
        return;
    }

    actor->setMtx(mtx, true, false);
    actor->nullsub_4648();
}

void PlayASForDemo::applyAnimDrivenMotionForDemo() {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    const sead::Vector3f velocity = as_list->getAnimDrivenVelocityMaybe();
    const sead::Vector3f angular_velocity = as_list->getAnimDrivenAngularVelocityMaybe();
    f32 speed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    if (speed < 0.001f)
        speed = 0.0f;

    auto* controller = actor->getCharacterController();
    auto* body = actor->getMainBody();
    if (controller) {
        controller->sub_7100F5EDD8(1.0f);
        if (as_list->checkEventOnAnySlot(0xd, nullptr, &ksys::as::ASPlayer::checkHoldEvent, true)) {
            sead::Vector3f linear_velocity;
            linear_velocity.setRotated(mActor->getMtx(), velocity);
            controller->setLinearVelocity(linear_velocity * 30.0f);
        } else {
            sead::Vector3f dir = sead::Vector3f::zero;
            sead::Matrix34f mtx;
            controller->getTransform(&mtx);
            sead::Vector3f front{mtx(0, 2), 0, mtx(2, 2)};
            front.normalize();

            f32 angle;
            if (speed > 0.0f)
                angle = std::atan2(velocity.x, velocity.z) + std::atan2(front.x, front.z);
            else
                angle = std::atan2(front.x, front.z);
            ksys::util::setHorizontalDir(&dir, angle, 1.0f);
            controller->setFrontDir(dir);
            controller->setMoveSpeed(speed * 30.0f);
        }
        controller->setAngularVelocity(angular_velocity * 30.0f);
    } else if (body) {
        sead::Vector3f linear_velocity;
        linear_velocity.setRotated(mActor->getMtx(), velocity);
        body->setLinearVelocity(linear_velocity * 30.0f);
        body->setAngularVelocity(angular_velocity * 30.0f);
    } else {
        const f32 delta = ksys::VFR::instance()->getDeltaFrame();
        sead::Vector3f translation;
        translation.setRotated(mActor->getMtx(), velocity);
        sead::Matrix34f mtx;
        mtx = actor->getMtx();
        sead::Matrix34f rotate;
        rotate.makeR(angular_velocity * delta);
        mtx.setTranslation(mtx.getTranslation() + translation * delta);
        mtx.setMul(mtx, rotate);
        actor->setMtx(mtx, false, false);
    }
}

s32 PlayASForDemo::getSeqBank() const {
    return *mTargetIndex_d == -1 ? 0 : *mSeqBank_d;
}

void PlayASForDemo::leave_() {
    auto* actor = mActor;
    if (*mTargetIndex_d == -1) {
        auto* as_list = actor->getASList();
        if (as_list && as_list->isAnimDrivenMotionActiveMaybe()) {
            as_list->sub_710115C11C();
            as_list->sub_710115C278(mSlot);
        }
    }

    if (auto* physics = mActor->getPhysics())
        physics->resetInDemo();

    if (getAnimeDrivenSettings() == 1) {
        if (auto* as_list = mActor->getASList())
            as_list->stopAnimDrivenMotionMaybe();
        if (mHasBaseMtx && _a8) {
            auto* target = mActor;
            if (auto* physics = target->getPhysics())
                physics->triggerScheduledMotionTypeChange();
            if (auto* controller = target->getCharacterController())
                controller->setContactNone();
            target->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_10);
        }
    }

    if (mIsMotionTypeSaved)
        mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(actor));
}

void PlayASForDemo::loadParams_() {
    getStaticParam(&mAnimeDrivenSettings_s, "AnimeDrivenSettings");
    getDynamicParam(&mTargetIndex_d, "TargetIndex");
    getDynamicParam(&mSeqBank_d, "SeqBank");
    getDynamicParam(&mIsEnabledAnimeDriven_d, "IsEnabledAnimeDriven");
    getDynamicParam(&mClothWarpMode_d, "ClothWarpMode");
    getDynamicParam(&mMorphingFrame_d, "MorphingFrame");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mASName_d, "ASName");
}

f32 PlayASForDemo::getSyncFrame() const {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return 0.0f;
    return as_list->callPlayer(0, 0, &ksys::as::ASPlayer::getFrameMaybe);
}

const sead::SafeString& PlayASForDemo::getASName() const {
    auto* as_list = mActor->getASList();
    if (!as_list || mASName_d.isEmpty())
        return sead::SafeString::cEmptyString;

    // The result is unused.
    as_list->hasAnimationMaybe(mASName_d);
    return mASName_d;
}

s32 PlayASForDemo::getTargetIndex() const {
    return *mTargetIndex_d == -1 ? 0 : *mTargetIndex_d;
}

f32 PlayASForDemo::getMorphingFrame() const {
    if (*mTargetIndex_d == -1 && *mMorphingFrame_d >= 0.0f)
        return *mMorphingFrame_d;
    return -1.0f;
}

void PlayASForDemo::playDemoAS() {
    s32 slot;
    if (*mTargetIndex_d == -1) {
        auto* as_list = mActor->getASList();
        if (!as_list)
            return;
        slot = as_list->sub_710115BC28(getASName(), getMorphingFrame());
    } else {
        playAS(getASName().cstr(), *mIsIgnoreSame_d, getTargetIndex(), getSeqBank(), -1.0f);
        slot = getTargetIndex();
    }
    mSlot = slot;
}

}  // namespace uking::action
