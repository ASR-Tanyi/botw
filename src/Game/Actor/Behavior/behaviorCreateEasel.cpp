#include "Game/Actor/Behavior/behaviorCreateEasel.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

CreateEasel::CreateEasel(const InitArg& arg) : CreateEaselFromMapUnit(arg) {}

CreateEasel::~CreateEasel() = default;

bool CreateEasel::init_(sead::Heap* heap) {
    return CreateEaselFromMapUnit::init_(heap);
}

void CreateEasel::enter() {
    CreateEaselFromMapUnit::enter();
}

void CreateEasel::calc() {
    CreateEaselFromMapUnit::calc();
}

void CreateEasel::leave() {
    CreateEaselFromMapUnit::leave();
}

void CreateEasel::loadParams() {
    CreateEaselFromMapUnit::loadParams();
}

// FIXME: implement
bool CreateEasel::shouldWakeCreatedActor() const {
    return mActor->getASList()->checkEvent(0x46, nullptr, 0, 0,
                                           &ksys::as::ASPlayer::checkTriggerEvent, true);
}

}  // namespace uking::behavior
