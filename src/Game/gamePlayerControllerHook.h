#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

// FIXME: figure out what this is
class PlayerControllerHookMaybe {
    SEAD_RTTI_BASE(PlayerControllerHookMaybe)
public:
    PlayerControllerHookMaybe();
    virtual ~PlayerControllerHookMaybe();

private:
    /* 0x08 */ u32 _8 = 0;
    /* 0x10 */ void* _10 = nullptr;
};

}  // namespace uking
