#include "Game/Actor/Behavior/behaviorXLinkCreateModelTracks.h"
#include <gsys/gsysModel.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

XLinkCreateModelTracks::XLinkCreateModelTracks(const InitArg& arg) : XLinkCreateBase(arg) {}

XLinkCreateModelTracks::~XLinkCreateModelTracks() = default;

bool XLinkCreateModelTracks::init_(sead::Heap* heap) {
    return XLinkCreateBase::init_(heap);
}

void XLinkCreateModelTracks::enter() {
    getXLinkEndPos(&_78);
    XLinkCreateBase::enter();
}

void XLinkCreateModelTracks::calc() {
    XLinkCreateBase::calc();
}

void XLinkCreateModelTracks::leave() {
    XLinkCreateBase::leave();
}

void XLinkCreateModelTracks::loadParams() {
    XLinkCreateBase::loadParams();
}

void XLinkCreateModelTracks::getXLinkEndPos(sead::Vector3f* pos) {
    if (auto* model = mActor->getModel())
        model->getMatrix().getTranslation(*pos);
    else
        mActor->getMtx().getTranslation(*pos);
}

void XLinkCreateModelTracks::getXLinkStartPos(sead::Vector3f* pos) {
    *pos = _78;
}

}  // namespace uking::behavior
