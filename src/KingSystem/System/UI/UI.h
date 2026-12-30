#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace ksys::ui {

// TODO: incomplete
class UI : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(UI)
    UI() = default;
    virtual ~UI();

public:
    f32 getRubyScale() const;
    f32 getRubyBaseLineOffset() const;

private:
    /* 0x28 */ bool _28 = true;
    /* 0x29 */ bool _29 = false;
    /* 0x30 */ void* _30 = nullptr;
    /* 0x38 */ void* _38 = nullptr;
    /* 0x40 */ sead::FixedSafeString<64> _40;
    /* 0x98 */ s32 _98 = -1;
    /* 0x9c */ s32 _9c = -1;
    /* 0xa0 */ s32 _a0 = -1;
    /* 0xa4 */ s32 _a4 = 0;
    /* 0xa8 */ f32 _a8 = 10.0;
};
static_assert(sizeof(UI) == 0xb0);

}  // namespace ksys::ui
