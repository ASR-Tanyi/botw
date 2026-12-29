#include "Game/gameControllerEnableMgr.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(ControllerEnableMgr)

void ControllerEnableMgr::init(sead::Heap* heap) {
    mRequesterStates.tryAllocBuffer(Requester::size(), heap);
    for (s32 i = 0; i < mRequesterStates.size(); ++i) {
        mRequesterStates[i].requester = i;
        mRequesterStates[i].enabled_controllers = 0xffffffff;
    }
}

void ControllerEnableMgr::calc() {}

bool ControllerEnableMgr::isEnabled(ControllerType type) const {
    return mEnabledControllers.isOnBit(type);
}

inline bool ControllerEnableMgr::isEnabledByAllRequesters(ControllerType type) const {
    for (const auto& state : mRequesterStates) {
        if (!state.enabled_controllers.isOnBit(type))
            return false;
    }
    return true;
}

inline void ControllerEnableMgr::updateEnabled(ControllerType type) {
    mEnabledControllers.changeBit(type, isEnabledByAllRequesters(type));
}

// NON_MATCHING: the original reads the controller type a few more times
void ControllerEnableMgr::setEnabled(ControllerType type, bool enabled, Requester requester) {
    mRequesterStates.get(requester)->enabled_controllers.changeBit(type, enabled);
    if (!mOverriddenControllers.isOnBit(type))
        updateEnabled(type);
}

// NON_MATCHING: the original reads the controller type a few more times
void ControllerEnableMgr::setEnabledOverride(ControllerType type, bool enabled) {
    mOverriddenControllers.setBit(type);
    mEnabledControllers.changeBit(type, enabled);
}

// NON_MATCHING: the original reads the controller type a few more times
void ControllerEnableMgr::clearEnabledOverride(ControllerType type) {
    mOverriddenControllers.resetBit(type);
    updateEnabled(type);
}

}  // namespace uking
