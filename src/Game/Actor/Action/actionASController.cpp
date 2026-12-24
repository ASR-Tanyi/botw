#include "Game/Actor/Action/actionASController.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

bool ASController::getStaticParam(sead::SafeString* value, const sead::SafeString& key) const {
    return mAction->getStaticParam(value, key);
}

bool ASController::getStaticParam(const s32** value, const sead::SafeString& key) const {
    return mAction->getStaticParam(value, key);
}

bool ASController::getStaticParam(const f32** value, const sead::SafeString& key) const {
    return mAction->getStaticParam(value, key);
}

bool ASController::getStaticParam(const sead::Vector3f** value, const sead::SafeString& key) const {
    return mAction->getStaticParam(value, key);
}

bool ASController::getStaticParam(const bool** value, const sead::SafeString& key) const {
    return mAction->getStaticParam(value, key);
}

bool ASController::getDynamicParam(s32** value, const sead::SafeString& key) const {
    return mAction->getDynamicParam_2(value, key);
}

bool ASController::getDynamicParam(sead::Vector3f** value, const sead::SafeString& key) const {
    return mAction->getDynamicParam(value, key);
}

bool ASController::getDynamicParam(ksys::act::BaseProcHandle*** value,
                                   const sead::SafeString& key) const {
    return mAction->getDynamicParam(value, key);
}

}  // namespace uking::action
