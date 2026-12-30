#pragma once

#include <xlink2/xlink2HandleSLink.h>
#include <xlink2/xlink2IUser.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "eui/euiLinkUser.h"

namespace sead {
class Heap;
}

namespace eui {

/// Plays the sounds of a screen.
class SoundLink2User : public xlink2::IUser, public ISLinkUser {
public:
    using SetPropertyDefinitionCallback = void (*)(void* user_data,
                                                   xlink2::UserInstanceSLink* user);

    SoundLink2User() = default;

    void initialize(sead::Heap* heap, const char* screen_name, s32 local_property_num, void* a4,
                    SetPropertyDefinitionCallback set_property_definition, void* user_data);

    sead::Matrix34f* getBoneWorldMtxPtr(const char* name) const override;
    u32 getNumBone() const override;
    const char* getBoneName(s32 bone_idx) const override;
    u32 getNumAction(s32 slot_idx) const override;
    char* getActionName(s32 slot_idx, s32 action_idx) const override;
    void captureScreen(const char* name) override;
    f32 getSortKey(const sead::Vector3f& pos) const override;
    sead::Matrix34f* getAutoInputMtxSource() const override;

    void destroy() override;
    void calc() override;
    void activate() override;
    void deactivate() override;
    void setDrawTarget(s32 target) override;
    void setButtonProperty(s32 value) override;

    xlink2::HandleSLink searchAndEmit(const char* name) {
        if (!mUserInstance)
            return {};
        return mUserInstance->searchAndEmit(name);
    }
    xlink2::UserInstanceSLink* getUserInstance() const { return mUserInstance; }

private:
    xlink2::UserInstanceSLink* mUserInstance = nullptr;
};
static_assert(sizeof(SoundLink2User) == 0x18);

}  // namespace eui
