#include "Game/Actor/Player/Action/actionPlayerLookAtObject.h"

namespace uking::action {

PlayerLookAtObject::PlayerLookAtObject(const InitArg& arg) : TurnAndLookToObjBase(arg) {}

PlayerLookAtObject::~PlayerLookAtObject() = default;

bool PlayerLookAtObject::init_(sead::Heap* heap) {
    return TurnAndLookToObjBase::init_(heap);
}

void PlayerLookAtObject::loadParams_() {
    TurnAndLookToObjBase::loadParams_();
}

void PlayerLookAtObject::initLookAtParams() {
    TurnAndLookToObjBase::initLookAtParams();
    if (mObjectId == 4)
        mObjectId = 5;
}

void PlayerLookAtObject::applyLookAtToLinkedProc() {
    if (getPlayer()->_ea8.hasProc()) {
        getPlayer()->setLookAtTarget(mIsValid, 1, sead::Vector3f::zero, &getPlayer()->_ea8,
                                     sead::Vector3f::zero);
    }
}

void PlayerLookAtObject::applyLookAt(ksys::act::BaseProcLink* link, const sead::Vector3f& offset) {
    switch (mObjectId) {
    case 0:
        if (link)
            getPlayer()->setLookAtTarget(mIsValid, 1, _68, link, sead::Vector3f::zero);
        else
            getPlayer()->setLookAtTarget(mIsValid, 2, sead::Vector3f::zero, nullptr, offset);
        break;
    case 1:
        getPlayer()->setLookAtTarget(mIsValid, 2, sead::Vector3f::zero, nullptr, offset);
        break;
    case 2:
        getPlayer()->setLookAtTarget(mIsValid, 3, sead::Vector3f::zero, nullptr, offset);
        break;
    case 3:
        getPlayer()->setLookAtTarget(mIsValid, 1, _68, link, sead::Vector3f::zero);
        break;
    default:
        break;
    }
}

}  // namespace uking::action
