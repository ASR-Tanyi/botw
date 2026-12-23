#include "Game/Actor/Behavior/behaviorXLinkCreateToParts.h"

namespace uking::behavior {

XLinkCreateToParts::XLinkCreateToParts(const InitArg& arg) : XLinkCreateBase(arg) {}

XLinkCreateToParts::~XLinkCreateToParts() = default;

bool XLinkCreateToParts::init_(sead::Heap* heap) {
    return XLinkCreateBase::init_(heap);
}

void XLinkCreateToParts::enter() {
    XLinkCreateBase::enter();
}

void XLinkCreateToParts::calc() {
    XLinkCreateBase::calc();
}

void XLinkCreateToParts::leave() {
    XLinkCreateBase::leave();
}

void XLinkCreateToParts::loadParams() {
    XLinkCreateBase::loadParams();
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mOffset_s, "Offset");
}

// FIXME: implement
void XLinkCreateToParts::getXLinkEndPos(sead::Vector3f* pos) {}

// FIXME: implement
void XLinkCreateToParts::getXLinkStartPos(sead::Vector3f* pos) {}

}  // namespace uking::behavior
