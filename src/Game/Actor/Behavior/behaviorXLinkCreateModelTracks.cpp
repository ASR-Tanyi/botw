#include "Game/Actor/Behavior/behaviorXLinkCreateModelTracks.h"

namespace uking::behavior {

XLinkCreateModelTracks::XLinkCreateModelTracks(const InitArg& arg) : XLinkCreateBase(arg) {}

XLinkCreateModelTracks::~XLinkCreateModelTracks() = default;

bool XLinkCreateModelTracks::init_(sead::Heap* heap) {
    return XLinkCreateBase::init_(heap);
}

// FIXME: implement
void XLinkCreateModelTracks::enter() {}

void XLinkCreateModelTracks::calc() {
    XLinkCreateBase::calc();
}

void XLinkCreateModelTracks::leave() {
    XLinkCreateBase::leave();
}

void XLinkCreateModelTracks::loadParams() {
    XLinkCreateBase::loadParams();
}

// FIXME: implement
void XLinkCreateModelTracks::getXLinkEndPos(sead::Vector3f* pos) {}

// FIXME: implement
void XLinkCreateModelTracks::getXLinkStartPos(sead::Vector3f* pos) {}

}  // namespace uking::behavior
