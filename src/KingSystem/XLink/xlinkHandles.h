#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

namespace xlink2 {
class UserInstanceELink;
class UserInstanceSLink;
}  // namespace xlink2

namespace ksys::act {
class Actor;
}

namespace ksys::xlink {

enum class LinkType {
    ELink = 0,
    SLink = 1,
    Both = 2,
};

/// Handles for an effect and the sound that belongs to it.
struct Handles {
    void setPos(const sead::Vector3f& pos);
    void setMtx(const sead::Matrix34f& mtx);
    bool isActive(LinkType type) const;
    bool isActive() const;
    void fade();

    xlink2::HandleELink elink;
    xlink2::HandleSLink slink;
};

// TODO: incomplete
class XLink {
public:
    xlink2::UserInstanceELink* getELink() const { return mELink; }
    xlink2::UserInstanceSLink* getSLink() const { return mSLink; }

    // 0x00000071012302d0
    void toggle(s32 x);
    // 0x0000007101230c88
    void sleep(s32 x);
    void setFlag800() { mFlags.set(0x800); }
    void setFlag4(bool on) {
        mFlags.setDirect(on ? mFlags.getDirect() | 4 : mFlags.getDirect() & ~4);
    }

private:
    u8 _0[0x48];
    /* 0x48 */ xlink2::UserInstanceELink* mELink;
    /* 0x50 */ xlink2::UserInstanceSLink* mSLink;
    u8 _58[0xcc - 0x58];
    /* 0xcc */ sead::BitFlag32 mFlags;
};

// `handles` is always optional. It is only used for the specified link type.

void xlinkSearchAndEmit(act::Actor* actor, const char* name, LinkType type, Handles* handles);
void xlinkSearchAndEmit(XLink* xlink, const char* name, LinkType type, Handles* handles);
void xlinkSearchAndHold(act::Actor* actor, const char* name, LinkType type, Handles* handles);
void xlinkKillAll(act::Actor* actor, LinkType type);
/// @param force Whether to set the value even if the property is not assigned
void xlinkSetProperty(act::Actor* actor, u32 property_idx, f32 value, bool force);

}  // namespace ksys::xlink
