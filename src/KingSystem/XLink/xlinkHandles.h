#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2Util.h>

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
    // 0x000000710123051c
    void setAssetInfoReader(aal::IAssetInfoReadable* reader);
    // 0x0000007101230c88
    void sleep(s32 x);
    void setFlag800() { mFlags.set(0x800); }
    /// @param force Whether to set the value even if the property is not assigned
    // 0x0000007101231468
    void setProperty(u32 property_idx, f32 value, bool force);
    // 0x00000071012311e4
    void prepareAIChangeMaybe();
    // 0x0000007101231500
    void calcMaybe();
    // 0x00000071012311d8
    void sub_71012311D8(bool a1);
    void setFlag8(bool on) { mFlags.change(8, on); }
    void setFlag80000(bool on) { mFlags.change(0x80000, on); }
    void setFlag4(bool on) {
        mFlags.setDirect(on ? mFlags.getDirect() | 4 : mFlags.getDirect() & ~4);
    }

    bool isSoundDisabledMaybe() const { return mFlags.isOn(0x100); }

private:
    u8 _0[0x48];
    /* 0x48 */ xlink2::UserInstanceELink* mELink;
    /* 0x50 */ xlink2::UserInstanceSLink* mSLink;
    u8 _58[0xcc - 0x58];
    /* 0xcc */ sead::BitFlag32 mFlags;
};

inline bool isHandleActive(const xlink2::Handle& handle_) {
    auto& handle = const_cast<xlink2::Handle&>(handle_);
    return handle.getEvent() && s32(handle.getEvent()->getCreateId()) == handle.getCreateId();
}

inline const char* getHandleKeyName(xlink2::Handle& handle) {
    return xlink2::solveOffset<const char>(handle.getEvent()->getAssetCallTable()->keyNamePos);
}

// FIXME: Event should provide a way to change its flags.
inline void resetEventFlag2(xlink2::Event* event) {
    const_cast<sead::BitFlag32&>(event->getBitFlag()).reset(2);
}

inline void killHandle(xlink2::HandleELink& handle) {
    if (!isHandleActive(handle))
        return;
    auto* user_instance = handle.getEvent()->getUserInstance();
    user_instance->checkAndErrorCallInCalc("HandleELink::kill(%s)", getHandleKeyName(handle));
    user_instance->printLogFadeOrKill(handle.getEvent(), "HandleELink::kill(%s)",
                                      getHandleKeyName(handle));
    handle.getEvent()->kill();
}

inline void fadeHandle(xlink2::HandleELink& handle, s32 frames = -1) {
    if (!isHandleActive(handle))
        return;
    auto* user_instance = handle.getEvent()->getUserInstance();
    user_instance->checkAndErrorCallInCalc("HandleELink::fade(%s)", getHandleKeyName(handle));
    user_instance->printLogFadeOrKill(handle.getEvent(), "HandleELink::fade(%s)",
                                      getHandleKeyName(handle));
    handle.getEvent()->fade(frames);
}

inline void fadeHandle(xlink2::HandleSLink& handle, s32 frames = -1) {
    if (!isHandleActive(handle))
        return;
    auto* user_instance = handle.getEvent()->getUserInstance();
    user_instance->checkAndErrorCallInCalc("HandleSLink::fade(%s)", getHandleKeyName(handle));
    user_instance->printLogFadeOrKill(handle.getEvent(), "HandleSLink::fade(%s)",
                                      getHandleKeyName(handle));
    handle.getEvent()->fade(frames);
}

// FIXME: EventELink should provide access to its parameters.
inline xlink2::EventELink::DelayEmitParam& getELinkParam(xlink2::Event* event) {
    constexpr size_t offset =
        sizeof(xlink2::EventELink) - sizeof(xlink2::EventELink::DelayEmitParam);
    return *reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                  offset);
}

/// Sets the transform of an effect. The handle must be active.
inline void setELinkMtx(xlink2::HandleELink& handle, const sead::Matrix34f& mtx,
                        const sead::Vector3f& scale) {
    auto& param = getELinkParam(handle.getEvent());
    param.matrix34f = mtx;
    param.scale = scale;
    param.flag1.set(8);
}

// `handles` is always optional. It is only used for the specified link type.

void xlinkSearchAndEmit(act::Actor* actor, const char* name, LinkType type, Handles* handles);
void xlinkSearchAndEmit(XLink* xlink, const char* name, LinkType type, Handles* handles);
void xlinkSearchAndHold(act::Actor* actor, const char* name, LinkType type, Handles* handles);
void xlinkKillAll(act::Actor* actor, LinkType type);
/// @param force Whether to set the value even if the property is not assigned
void xlinkSetProperty(act::Actor* actor, u32 property_idx, f32 value, bool force);

}  // namespace ksys::xlink
