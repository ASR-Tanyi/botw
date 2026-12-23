#include "Game/Actor/Behavior/behaviorXLinkCreateForSandworm.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

XLinkCreateForSandworm::XLinkCreateForSandworm(const InitArg& arg) : OnStateXLinkCreate(arg) {}

XLinkCreateForSandworm::~XLinkCreateForSandworm() = default;

bool XLinkCreateForSandworm::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

void XLinkCreateForSandworm::enter() {
    if (mActor->getModel() && !mBoneKey_s.isEmpty())
        mBoneAccessKey.search(mActor->getModel(), mBoneKey_s);
    OnStateXLinkCreate::enter();
    updateEmitterPosition();
}

// FIXME: implement
void XLinkCreateForSandworm::updateEmitterPosition() {}

void XLinkCreateForSandworm::calc() {
    OnStateXLinkCreate::calc();
    updateEmitterPosition();
}

void XLinkCreateForSandworm::leave() {
    OnStateXLinkCreate::leave();
    mBoneAccessKey.getKey().reset();
}

void XLinkCreateForSandworm::loadParams() {
    OnStateXLinkCreate::loadParams();
    getStaticParam(&mPosType_s, "PosType");
    getStaticParam(&mBoneKey_s, "BoneKey");
}

}  // namespace uking::behavior
