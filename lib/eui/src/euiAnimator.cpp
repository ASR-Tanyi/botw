#include "eui/euiAnimator.h"
#include <nn/ui2d/ui2d_AnimResource.h>
#include <nn/ui2d/ui2d_Group.h>
#include <random/seadGlobalRandom.h>
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"

namespace eui {

Animator::Animator() = default;

Animator::~Animator() = default;

void Animator::SetupBasic(const nn::ui2d::AnimResource& resource, LayoutEx* layout, bool enabled) {
    mTagName = resource.GetTagName();
    mLayout = layout;
    SetEnabled(enabled);
}

void Animator::SetupWithGroup(const nn::ui2d::AnimResource& resource, LayoutEx* layout,
                              nn::ui2d::Group* group, bool enabled) {
    BindGroup(group);
    SetupBasic(resource, layout, enabled);
}

void Animator::SetupWithGroupAll(const nn::ui2d::AnimResource& resource, LayoutEx* layout,
                                 nn::ui2d::GroupContainer* container, bool enabled) {
    const u16 num_groups = resource.GetGroupCount();
    for (u16 i = 0; i < num_groups; ++i)
        BindGroup(container->FindGroupByName(resource.GetGroupArray()[i].name));
    SetupBasic(resource, layout, enabled);
}

void Animator::Play(PlayType type, f32 speed) {
    if (!(-GetFrameMax() <= speed && GetFrameMax() >= speed)) {
        // Animations that consist of a single frame can be played at any speed.
        const bool can_play = IsWaitData() && type == PlayType_OneShot;
        if (!can_play) {
            IsWaitData();
            return;
        }
    }

    mPlayType = type;
    mSpeed = speed;
    mFlags.reset(cUpdateFlags);

    if (speed >= 0.0f) {
        if (mFlags.isOn(Flag_SkipFirstFrame))
            m_Frame = GetFrameSize() == 0 ? 0.0f : speed;
        else
            m_Frame = 0.0f;
    } else {
        if (mFlags.isOn(Flag_SkipFirstFrame) && GetFrameSize() != 0)
            m_Frame = GetFrameMax() + speed;
        else
            m_Frame = GetFrameMax();
    }

    if (type == PlayType_OneShot && mFlags.isOn(Flag_SoundLink))
        mLayout->getScreen()->invokeSoundLink2AnimPlayEvent(this, "_play");
    SetEnabled(true);
}

void Animator::PlayAuto(f32 speed) {
    Play(IsLoopData() ? PlayType_Loop : PlayType_OneShot, speed);
}

void Animator::PlayFromCurrent(PlayType type, f32 speed) {
    if (!(-GetFrameMax() <= speed && GetFrameMax() >= speed)) {
        // Animations that consist of a single frame can be played at any speed.
        const bool can_play = IsWaitData() && type == PlayType_OneShot;
        if (!can_play) {
            IsWaitData();
            return;
        }
    }

    mPlayType = type;
    mSpeed = speed;
    mFlags.reset(cUpdateFlags);

    if (mFlags.isOn(Flag_SkipFirstFrame) && GetFrameSize() != 0) {
        if (speed >= 0.0f) {
            if (m_Frame < speed)
                m_Frame = speed;
        } else {
            const f32 frame = GetFrameMax() + speed;
            if (m_Frame > frame)
                m_Frame = frame;
        }
    }
    SetEnabled(true);
}

void Animator::PlayFromFrame(f32 frame, PlayType type, f32 speed) {
    m_Frame = frame;
    PlayFromCurrent(type, speed);
}

void Animator::PlayRandom(PlayType type, f32 speed) {
    const u16 last_frame = GetFrameSize();
    m_Frame = sead::GlobalRandom::instance()->getU32(last_frame + 1);
    PlayFromCurrent(type, speed);
}

void Animator::Synchronize(const Animator& other) {
    if (other.IsPlaying())
        PlayFromFrame(other.GetFrame(), PlayType(other.mPlayType), other.mSpeed);
    else
        Stop(other.GetFrame());
}

void Animator::Stop(f32 frame) {
    mFlags.reset(cUpdateFlags);
    mSpeed = 0.0f;
    m_Frame = frame;
    SetEnabled(true);
}

void Animator::StopCurrent() {
    mFlags.reset(cUpdateFlags);
    mSpeed = 0.0f;
    SetEnabled(true);
}

void Animator::StopAtMin() {
    mFlags.reset(cUpdateFlags);
    mSpeed = 0.0f;
    m_Frame = 0.0f;
    SetEnabled(true);
}

void Animator::StopAtMax() {
    mSpeed = 0.0f;
    m_Frame = GetFrameMax();
    mFlags.reset(cUpdateFlags);
    SetEnabled(true);
}

void Animator::SetEnabled(bool enabled) {
    AnimTransform::SetEnabled(enabled);
    if (enabled) {
        if (!mActiveLink.IsLinked())
            mLayout->getScreen()->setAnimatorActive(this);
    } else {
        mSpeed = 0.0f;
    }
}

void Animator::DisableAndEraseFromActiveList() {
    Disable();
    if (mActiveLink.IsLinked())
        mLayout->getScreen()->eraseAnimatorFromActiveList(this);
}

void Animator::UpdateFrame(f32 progress_frame) {
    mFlags.reset(cUpdateFlags);
    if (mSpeed == 0.0f)
        return;

    f32 frame = m_Frame + mSpeed * progress_frame;
    if (mSpeed > 0.0f) {
        if (frame >= GetFrameMax()) {
            switch (mPlayType) {
            case PlayType_OneShot:
                frame = GetFrameMax();
                mSpeed = 0.0f;
                mFlags.set(Flag_Finished);
                break;
            case PlayType_Loop:
                frame -= GetFrameMax();
                mFlags.set(Flag_PassedMax);
                break;
            case PlayType_RoundTrip:
                frame = GetFrameMax() - (frame - GetFrameMax());
                mSpeed = -mSpeed;
                mFlags.set(Flag_PassedMax);
                break;
            }
        }
    } else {
        if (frame <= 0.0f) {
            switch (mPlayType) {
            case PlayType_OneShot:
                frame = 0.0f;
                mSpeed = 0.0f;
                mFlags.set(Flag_Finished);
                break;
            case PlayType_Loop:
                frame += GetFrameMax();
                mFlags.set(Flag_PassedMin);
                break;
            case PlayType_RoundTrip:
                frame = -frame;
                mSpeed = -mSpeed;
                mFlags.set(Flag_PassedMin);
                break;
            }
        }
    }
    m_Frame = frame;
}

}  // namespace eui
