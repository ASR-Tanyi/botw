#include "Game/Actor/Action/actionPlaceIgniteActorASController.h"
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::action {

PlaceIgniteActorASController::PlaceIgniteActorASController(ksys::act::ai::ActionBase* action)
    : ASController(action) {}

PlaceIgniteActorASController::~PlaceIgniteActorASController() {
    if (!mMemoryPartsName_s.isEmpty()) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mAction->getActor()))
            enemy->getPartsActors().removePart(mMemoryPartsName_s);
    }
}

bool PlaceIgniteActorASController::init(sead::Heap* heap) {
    if (!mMemoryPartsName_s.isEmpty()) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mAction->getActor()))
            enemy->getPartsActors().addPart(mMemoryPartsName_s, heap);
    }
    return true;
}

void PlaceIgniteActorASController::enter(ksys::act::ai::InlineParamPack* params) {
    _30 = false;
}

void PlaceIgniteActorASController::calc() {
    if (mAction->getActor()->getASList()->checkEvent(
            0x47, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent, true)) {
        placeActor(*mIgniteHandle_d);
    }
}

void PlaceIgniteActorASController::placeActor(ksys::act::BaseProcHandle* handle) {
    if (!handle)
        return;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(handle->getProc());
    if (!actor)
        return;

    sead::Vector3f pos;
    getIgnitePos(&pos);
    const sead::Vector3f rotate{
        0, sead::GlobalRandom::instance()->getF32Range(-sead::Mathf::pi(), sead::Mathf::pi()), 0};
    actor->setTransformMaybe(pos, &rotate, nullptr);
    const sead::Vector3f velocity = sead::Vector3f::zero;
    actor->setVelocity(&velocity, &velocity);
    act::copyEntityGroupHandler(actor, mAction->getActor());

    actor = sead::DynamicCast<ksys::act::Actor>(handle->releaseAndWakeProc());
    if (!mMemoryPartsName_s.isEmpty()) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mAction->getActor()))
            enemy->getPartsActors().setPartActor(mMemoryPartsName_s, actor);
    }
    onActorPlaced(actor);
}

void PlaceIgniteActorASController::leave() {}

void PlaceIgniteActorASController::loadParams() {
    getStaticParam(&mMemoryPartsName_s, "MemoryPartsName");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
}

bool PlaceIgniteActorASController::handleMessage(const ksys::Message& message) {
    return true;
}

void PlaceIgniteActorASController::getIgnitePos(sead::Vector3f* pos) {
    mAction->getActor()->getMtx().getTranslation(*pos);
}

}  // namespace uking::action
