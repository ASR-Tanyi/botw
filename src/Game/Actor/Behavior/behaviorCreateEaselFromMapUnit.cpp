#include "Game/Actor/Behavior/behaviorCreateEaselFromMapUnit.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

CreateEaselFromMapUnit::CreateEaselFromMapUnit(const InitArg& arg) : CreateEaselBase(arg) {}

CreateEaselFromMapUnit::~CreateEaselFromMapUnit() = default;

bool CreateEaselFromMapUnit::init_(sead::Heap* heap) {
    return CreateEaselBase::init_(heap);
}

void CreateEaselFromMapUnit::enter() {
    CreateEaselBase::enter();
}

void CreateEaselFromMapUnit::calc() {
    CreateEaselBase::calc();
}

void CreateEaselFromMapUnit::leave() {
    CreateEaselBase::leave();
}

void CreateEaselFromMapUnit::loadParams() {
    CreateEaselBase::loadParams();
}

const char* CreateEaselFromMapUnit::getActorName() const {
    const char* name;
    if (mActor->getMapObjIter().tryGetParamStringByKey(&name, "ActorName"))
        return name;
    return sead::SafeString::cEmptyString.cstr();
}

}  // namespace uking::behavior
