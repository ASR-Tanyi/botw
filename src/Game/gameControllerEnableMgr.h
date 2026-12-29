#pragma once

#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Keeps track of which controllers may be used. A controller is only enabled if none of the
/// requesters has disabled it.
class ControllerEnableMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ControllerEnableMgr)
    ControllerEnableMgr() = default;
    virtual ~ControllerEnableMgr() = default;

public:
    // TODO: figure out the names of the other controllers.
    SEAD_ENUM(ControllerType, _0, Player, _2, _3, _4, _5, _6)
    // TODO: figure out the names.
    SEAD_ENUM(Requester, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9)

    void init(sead::Heap* heap);
    void calc();

    bool isEnabled(ControllerType type) const;
    void setEnabled(ControllerType type, bool enabled, Requester requester);
    /// Ignore the requesters and enable or disable a controller until the override is cleared.
    void setEnabledOverride(ControllerType type, bool enabled);
    void clearEnabledOverride(ControllerType type);

private:
    struct RequesterState {
        Requester requester;
        sead::BitFlag32 enabled_controllers;
    };

    bool isEnabledByAllRequesters(ControllerType type) const;
    void updateEnabled(ControllerType type);

    /* 0x28 */ sead::BitFlag32 mEnabledControllers = 0xffffffff;
    /* 0x2c */ sead::BitFlag32 mOverriddenControllers;
    /* 0x30 */ sead::Buffer<RequesterState> mRequesterStates;
};
KSYS_CHECK_SIZE_NX150(ControllerEnableMgr, 0x40);

}  // namespace uking
