#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateTrgDrop.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::behavior {

OnChangeXLinkCreateTrgDrop::OnChangeXLinkCreateTrgDrop(const InitArg& arg)
    : OnChangeXLinkCreate(arg) {}

OnChangeXLinkCreateTrgDrop::~OnChangeXLinkCreateTrgDrop() = default;

bool OnChangeXLinkCreateTrgDrop::init_(sead::Heap* heap) {
    return OnChangeXLinkCreate::init_(heap);
}

void OnChangeXLinkCreateTrgDrop::enter() {
    OnChangeXLinkCreate::enter();
}

void OnChangeXLinkCreateTrgDrop::calc() {
    OnChangeXLinkCreate::calc();
}

void OnChangeXLinkCreateTrgDrop::leave() {
    OnChangeXLinkCreate::leave();
}

void OnChangeXLinkCreateTrgDrop::loadParams() {
    OnChangeXLinkCreate::loadParams();
    mActor->getRootAi()->getAITreeVariable2(&mIsDrop_a, "IsDrop");
}

// FIXME: implement
void OnChangeXLinkCreateTrgDrop::emitXLink() {}

}  // namespace uking::behavior
