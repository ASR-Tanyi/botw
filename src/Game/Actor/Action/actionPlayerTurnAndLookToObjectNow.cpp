#include "Game/Actor/Action/actionPlayerTurnAndLookToObjectNow.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerTurnAndLookToObjectNow::PlayerTurnAndLookToObjectNow(const InitArg& arg)
    : PlayerLookAtObjectNow(arg) {}

PlayerTurnAndLookToObjectNow::~PlayerTurnAndLookToObjectNow() = default;

bool PlayerTurnAndLookToObjectNow::init_(sead::Heap* heap) {
    return PlayerLookAtObjectNow::init_(heap);
}

void PlayerTurnAndLookToObjectNow::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnAndLookToObjBase::enter_(params);
    initLookAtParams();

    ksys::act::BaseProcLink link;
    sead::Vector3f pos;
    pos = sead::Vector3f::zero;
    if (mObjectId == 0 && !findLookAtTarget(&link, &pos, mActorName, mUniqueName)) {
        _c8 = true;
        mFaceId = 0;
    }

    if (link.hasProc())
        calcLookAtTargetDir(&link, sead::Vector3f::zero);
    else
        calcLookAtTargetDir(nullptr, pos);

    switch (mFaceId) {
    case 0:
        getPlayer()->setLookAtObjectEnabled(mIsValid);
        break;
    case 1:
        getPlayer()->setLookAtTarget(mIsValid, 0, sead::Vector3f::zero, nullptr,
                                     sead::Vector3f::zero);
        break;
    default:
        break;
    }

    startTurn();
}

void PlayerTurnAndLookToObjectNow::leave_() {
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5EDD8(1.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
    getPlayer()->_2d64 = true;
}

void PlayerTurnAndLookToObjectNow::startTurn() {
    auto* controller = getPlayer()->getCharacterController();
    if (_c8) {
        setFinished();
        return;
    }

    _38.y = 0;
    _38.normalize();

    sead::Vector3f front;
    getPlayer()->getMtx().getBase(front, 2);
    front.y = 0;
    front.normalize();

    if (controller) {
        controller->sub_7100F5EDD8(0.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
}

void PlayerTurnAndLookToObjectNow::updateTurn(ksys::phys::CharacterController* controller) {
    getPlayer()->chaseYawMtxUpVector(_38, 2.0f);
    getPlayer()->actionCommon();
    getPlayer()->switchToAnimSequenceMaybe(_d0.cstr(), true, 0.0f);
    setFinished();
    getPlayer()->stopMoving();
}

void PlayerTurnAndLookToObjectNow::loadParams_() {
    PlayerLookAtObjectNow::loadParams_();
}

// NON_MATCHING: regalloc
void PlayerTurnAndLookToObjectNow::calc_() {
    TurnAndLookToObjBase::calc_();
    auto* controller = getPlayer()->getCharacterController();
    if (isFinished()) {
        if (controller)
            controller->setAngularVelocity(sead::Vector3f::zero);
        return;
    }
    if (isFailed()) {
        if (controller)
            controller->setAngularVelocity(sead::Vector3f::zero);
        return;
    }
    if (controller)
        updateTurn(controller);
}

}  // namespace uking::action
