#include "eui/euiSoundLink2User.h"
#include <xlink2/xlink2UserInstanceSLink.h>

namespace eui {

sead::Matrix34f* SoundLink2User::getBoneWorldMtxPtr(const char* name) const {
    return nullptr;
}

u32 SoundLink2User::getNumBone() const {
    return 0;
}

const char* SoundLink2User::getBoneName(s32 bone_idx) const {
    return sead::SafeString::cEmptyString.cstr();
}

u32 SoundLink2User::getNumAction(s32 slot_idx) const {
    return 0;
}

char* SoundLink2User::getActionName(s32 slot_idx, s32 action_idx) const {
    return const_cast<char*>(sead::SafeString::cEmptyString.cstr());
}

void SoundLink2User::captureScreen(const char* name) {}

f32 SoundLink2User::getSortKey(const sead::Vector3f& pos) const {
    return 0.0f;
}

// NON_MATCHING: this returns the matrix by value
sead::Matrix34f* SoundLink2User::getAutoInputMtxSource() const {
    return const_cast<sead::Matrix34f*>(&sead::Matrix34f::ident);
}

void SoundLink2User::destroy() {
    if (mUserInstance)
        mUserInstance->destroy();
}

void SoundLink2User::calc() {
    if (auto* user = mUserInstance) {
        user->preCalc();
        user->postCalc();
    }
}

void SoundLink2User::activate() {
    if (mUserInstance)
        mUserInstance->setIsActive(true);
}

void SoundLink2User::deactivate() {
    if (mUserInstance)
        mUserInstance->setIsActive(false);
}

void SoundLink2User::setDrawTarget(s32 target) {
    if (mUserInstance)
        mUserInstance->setPropertyValue(0, target);
}

void SoundLink2User::setButtonProperty(s32 value) {
    if (mUserInstance)
        mUserInstance->setPropertyValue(1, value);
}

}  // namespace eui
