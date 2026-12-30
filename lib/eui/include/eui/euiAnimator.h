#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_AnimTransform.h>
#include <prim/seadBitFlag.h>

namespace nn::ui2d {
class AnimResource;
class GroupContainer;
}  // namespace nn::ui2d

namespace eui {

class LayoutEx;

/// An animation that can be played independently of the other animations of a layout.
class Animator : public nn::ui2d::AnimTransformBasic {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::AnimTransformBasic)

    enum PlayType {
        PlayType_OneShot = 0,
        PlayType_Loop = 1,
        PlayType_RoundTrip = 2,
    };

    enum Flag : u8 {
        /// The animation has reached its last frame.
        Flag_Finished = 1 << 0,
        Flag_1 = 1 << 1,
        /// The last update went past the last frame (loops and round trips).
        Flag_PassedMax = 1 << 2,
        /// The last update went past the first frame (loops and round trips).
        Flag_PassedMin = 1 << 3,
        /// The first frame is not displayed when the animation is started.
        Flag_SkipFirstFrame = 1 << 4,
        /// Sounds are played along with the animation.
        Flag_SoundLink = 1 << 5,
    };

    Animator();
    ~Animator() override;

    void SetupBasic(const nn::ui2d::AnimResource& resource, LayoutEx* layout, bool enabled);
    void SetupWithGroup(const nn::ui2d::AnimResource& resource, LayoutEx* layout,
                        nn::ui2d::Group* group, bool enabled);
    void SetupWithGroupAll(const nn::ui2d::AnimResource& resource, LayoutEx* layout,
                           nn::ui2d::GroupContainer* container, bool enabled);

    void UpdateFrame(f32 progress_frame) override;
    void SetEnabled(bool enabled) override;

    virtual void Play(PlayType type, f32 speed);
    virtual void PlayAuto(f32 speed);
    virtual void PlayFromCurrent(PlayType type, f32 speed);
    virtual void Stop(f32 frame);
    virtual void StopCurrent();
    virtual void StopAtMin();
    virtual void StopAtMax();

    void PlayFromFrame(f32 frame, PlayType type, f32 speed);
    void PlayRandom(PlayType type, f32 speed);
    void Synchronize(const Animator& other);
    void DisableAndEraseFromActiveList();

    /// Stops the animation without resetting it.
    void Disable() {
        AnimTransform::SetEnabled(false);
        mSpeed = 0.0f;
    }

    f32 GetSpeed() const { return mSpeed; }
    bool IsPlaying() const { return mSpeed != 0.0f; }
    bool IsFinished() const { return mFlags.isOn(Flag_Finished); }
    bool IsFrameMin() const { return GetFrame() == 0.0f; }
    bool IsFrameMax() const { return GetFrame() == GetFrameMax(); }
    void SetSkipFirstFrame(bool on) { mFlags.change(Flag_SkipFirstFrame, on); }
    void SetSoundLink(bool on) { mFlags.change(Flag_SoundLink, on); }
    LayoutEx* GetLayout() const { return mLayout; }
    const char* GetTagName() const { return mTagName; }

    /* 0x40 */ nn::util::IntrusiveListNode mActiveLink;

private:
    friend class Screen;

    static constexpr u8 cUpdateFlags = Flag_Finished | Flag_1 | Flag_PassedMax | Flag_PassedMin;

    /* 0x50 */ f32 mSpeed = 0.0f;
    /* 0x54 */ u16 _54 = 0;
    /* 0x56 */ u8 mPlayType = PlayType_OneShot;
    /* 0x57 */ sead::BitFlag8 mFlags{Flag_SoundLink};
    /* 0x58 */ LayoutEx* mLayout = nullptr;
    /* 0x60 */ const char* mTagName = nullptr;
};
static_assert(sizeof(Animator) == 0x68);

}  // namespace eui
