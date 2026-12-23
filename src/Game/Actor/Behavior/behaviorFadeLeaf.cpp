#include "Game/Actor/Behavior/behaviorFadeLeaf.h"

namespace uking::behavior {

FadeLeaf::FadeLeaf(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

FadeLeaf::~FadeLeaf() = default;

// FIXME: implement
bool FadeLeaf::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void FadeLeaf::enter() {}

void FadeLeaf::calc() {
    updateModelAlphaByCameraCollision();
}

// FIXME: implement
void FadeLeaf::updateModelAlphaByCameraCollision() {}

void FadeLeaf::leave() {}

void FadeLeaf::loadParams() {
    getStaticParam(&mAlphaLower_s, "AlphaLower");
    getStaticParam(&mAlphaSpeed_s, "AlphaSpeed");
}

}  // namespace uking::behavior
