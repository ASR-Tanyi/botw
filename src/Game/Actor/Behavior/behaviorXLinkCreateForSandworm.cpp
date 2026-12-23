#include "Game/Actor/Behavior/behaviorXLinkCreateForSandworm.h"

namespace uking::behavior {

XLinkCreateForSandworm::XLinkCreateForSandworm(const InitArg& arg) : OnStateXLinkCreate(arg) {}

XLinkCreateForSandworm::~XLinkCreateForSandworm() = default;

bool XLinkCreateForSandworm::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

// FIXME: implement
void XLinkCreateForSandworm::enter() {}

// FIXME: implement
void XLinkCreateForSandworm::updateEmitterPosition() {}

// FIXME: implement
void XLinkCreateForSandworm::calc() {}

// FIXME: implement
void XLinkCreateForSandworm::leave() {}

void XLinkCreateForSandworm::loadParams() {
    OnStateXLinkCreate::loadParams();
    getStaticParam(&mPosType_s, "PosType");
    getStaticParam(&mBoneKey_s, "BoneKey");
}

}  // namespace uking::behavior
