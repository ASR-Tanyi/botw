#include "Game/Actor/Action/actionAreaActorObserveByActorTag.h"
#include <codec/seadHashCRC32.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

AreaActorObserveByActorTag::AreaActorObserveByActorTag(const InitArg& arg)
    : AreaActorObserve(arg) {}

AreaActorObserveByActorTag::~AreaActorObserveByActorTag() = default;

bool AreaActorObserveByActorTag::init_(sead::Heap* heap) {
    updateActorTagHash();
    return AreaActorObserve::init_(heap);
}

void AreaActorObserveByActorTag::applyParams() {
    updateActorTagHash();
}

void AreaActorObserveByActorTag::updateActorTagHash() {
    const char* tag = mActorTag_m.cstr();
    mActorTagHash = sead::HashCRC32::calcStringHash(tag ? mActorTag_m.cstr() : "");
}

void AreaActorObserveByActorTag::loadMapUnitParams() {
    getMapUnitParam(&mActorTag_m, "ActorTag");
}

bool AreaActorObserveByActorTag::isObserveTarget(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    return accessor.hasTag(mActorTagHash);
}

}  // namespace uking::action
