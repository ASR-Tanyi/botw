#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtOrderParam.h"

namespace ksys {
// TODO: move this to a header.
s32 getSceneStatus();
}  // namespace ksys

namespace ksys::evt {

Event* Event::sCurrentEvent;

Event::Event() {}

BaseProcLinkForEvent* Event::getBaseProcLink() const {
    return &mContext->getLink();
}

bool Event::isFlag1000000Set() const {
    return mFlags.isOn(Flag::_1000000);
}

bool Event::calc() {
    sCurrentEvent = this;
    const bool finished = mHandler->calc();
    sCurrentEvent = nullptr;
    ++mNumFrames;
    return finished;
}

bool Event::sub_7100DB6C64() const {
    if (mFlags.isOn(Flag::_200000000))
        return s32(Type(mType)) != Type::_3;
    return mFlags.isOn(Flag::_1000000);
}

void Event::updateStatus() {
    mHandler->updateStatus();
}

void Event::setupActors() {
    mActorManager->setResource(mResource);
    mActorManager->allocActors(mResource->getFlowchart(), mHeap, mEventFlow);
    mFlags.set(Flag::_1);
}

void Event::initActors() {
    mActorManager->sub_7100DA2618(mResource->getFlowchart());
}

void Event::setFlag4() {
    mFlags.set(Flag::_4);
}

void Event::onNextEvent(Event* next) {
    mHandler->onNextEvent(next);
    if ((next->getType() == 0 && next->hasFlag(Flag::_2000)) ||
        (next->getType() != 0 && next->hasFlag(Flag::_1000000000000))) {
        mFlags.set(Flag::_800000000000);
    } else {
        mFlags.reset(Flag::_800000000000);
    }
}

const char* Event::getStatus() {
    return mHandler->getStatus();
}

bool Event::isPlaying() {
    return mHandler->isPlaying();
}

void Event::printStatus(sead::BufferedSafeString* status) {
    if (mHandler->isPlaying())
        status->format("%5.2f", getFrameCount());
    else
        status->format("%s", mHandler->getStatus());
}

void Event::sub_7100DB8AB4() {
    mActorManager->sub_7100DA3698();
}

void Event::sub_7100DB8ABC() {
    mNumFrames = 0;
    mFlags.set(Flag::_1000);
    mFlags.set(Flag::_2000);
    mActorManager->sub_7100DA375C();
    mFlags.reset(Flag::_1000);
    mFlags.reset(Flag::_2000000000);
}

bool Event::sub_7100DB8B04() const {
    if (mType == Type::_3)
        return false;
    if (mFlags.isOn(Flag::_20) || mFlags.isOn(Flag::_40))
        return false;
    if (getSceneStatus() == 4)
        return false;
    return mFlags.isOff(Flag::_1000000000);
}

void Event::exit() {
    mFlags.set(Flag::_40);
    if (mResource)
        mResource->sub_7100DC3698();
}

void Event::cancel(bool x) {
    mFlags.set(Flag::_20);
    mFlags.change(Flag::_80, x);
    if (mResource)
        mResource->sub_7100DC3698();
}

bool Event::loadResource(bool x) {
    return mResource ? mResource->load(x) : true;
}

}  // namespace ksys::evt
