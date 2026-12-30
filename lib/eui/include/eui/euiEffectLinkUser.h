#pragma once

#include <arm_neon.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <xlink2/xlink2IUser.h>
#include <xlink2/xlink2UserInstanceELink.h>
#include "eui/euiAnimator.h"
#include "eui/euiLinkUser.h"
#include "eui/euiUtil.h"

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;

/// Plays the effects of a screen. Effects are attached to panes and controlled by animations.
class EffectLinkUser : public xlink2::IUser, public IELinkUser {
public:
    /// A pane that effects can be attached to.
    struct Bone {
        /* 0x00 */ nn::ui2d::Pane* pane = nullptr;
        /* 0x08 */ LayoutEx* layout = nullptr;
        /* 0x10 */ const char* name = nullptr;
        /// The transposed global matrix of the pane.
        /* 0x20 */ alignas(0x10) sead::Matrix44f mtx;
    };
    static_assert(sizeof(Bone) == 0x60);

    /// An animation that controls effects.
    struct ActionSlot {
        /* 0x00 */ Animator* animator = nullptr;
        /* 0x08 */ const char* name = nullptr;
        /* 0x10 */ bool is_playing = false;
    };
    static_assert(sizeof(ActionSlot) == 0x18);

    enum Action {
        Action_Normal = 0,
        Action_Reverse = 1,
    };

    EffectLinkUser() = default;

    void initialize(sead::Heap* heap, s32 num_bones, LayoutEx* layout, const char* screen_name);

    sead::Matrix34f* getBoneWorldMtxPtr(const char* name) const override {
        for (const auto& bone : mBones) {
            if (IsEqualName(name, bone.name, 128))
                return const_cast<sead::Matrix34f*>(
                    reinterpret_cast<const sead::Matrix34f*>(&bone.mtx));
        }
        return nullptr;
    }
    const char* getActionSlotName(s32 slot_idx) const override {
        return mActionSlots[slot_idx].name;
    }
    void getReservedAssetName(xlink2::ToolConnectionContext* ctx) const override {
        const auto end = actionSlotEnd_();
        for (auto it = mActionSlots.begin(); it != end; ++it) {
            ctx->addLabel(it->name);
        }
    }
    u32 getNumBone() const override { return mBones.size(); }
    const char* getBoneName(s32 bone_idx) const override { return mBones[bone_idx].name; }
    u32 getNumAction(s32 slot_idx) const override { return 2; }
    char* getActionName(s32 slot_idx, s32 action_idx) const override {
        switch (action_idx) {
        case Action_Normal:
            return const_cast<char*>("normal");
        case Action_Reverse:
            return const_cast<char*>("reverse");
        default:
            return const_cast<char*>("");
        }
    }
    void captureScreen(const char* name) override {}
    f32 getSortKey(const sead::Vector3f& pos) const override { return 0.0f; }
    // NON_MATCHING: this returns the matrix by value
    sead::Matrix34f* getAutoInputMtxSource() const override {
        return const_cast<sead::Matrix34f*>(&sead::Matrix34f::ident);
    }

    void destroy() override { mUserInstance->destroy(); }
    void preCalc() override {
        const auto end = actionSlotEnd_();
        for (auto it = mActionSlots.begin(); it != end; ++it) {
            const auto* animator = it->animator;
            if (!animator)
                continue;

            if (animator->IsEnabled()) {
                f32 anim_frame;
                if (!(animator->GetSpeed() >= 0.0f))
                    anim_frame = animator->GetFrameMax() - animator->GetFrame();
                else
                    anim_frame = animator->GetFrame();

                const s32 frame = anim_frame;
                if (it->is_playing)
                    mUserInstance->setActionFrame(frame, it.getIndex());
                else
                    mUserInstance->changeAction(getActionName(0, animator->GetSpeed() >= 0.0f ?
                                                                     Action_Normal :
                                                                     Action_Reverse),
                                                frame, it.getIndex());
                it->is_playing = true;
            } else {
                if (it->is_playing)
                    mUserInstance->stopAction(it.getIndex());
                it->is_playing = false;
            }
        }
    }
    void calc() override {
        for (auto& bone : mBones)
            storeTransposed_(&bone.mtx, bone.pane->GetGlobalMatrix());
        auto* user = mUserInstance;
        user->preCalc();
        user->postCalc();
    }
    void activate() override {
        mUserInstance->setIsActive(true);
        const auto end = actionSlotEnd_();
        for (auto it = mActionSlots.begin(); it != end; ++it) {
            it->is_playing = false;
        }
    }
    void deactivate() override { mUserInstance->setIsActive(false); }

private:
    /// Collects the bones of a layout.
    struct BoneCollector {
        BoneCollector(LayoutEx* layout, sead::Heap* heap, sead::Buffer<Bone>* bones);

        /// The layouts that contain the current pane.
        /* 0x00 */ sead::SafeArray<LayoutEx*, 6> layouts;
        /* 0x30 */ s32 num_bones;
        /* 0x38 */ sead::Heap* heap;
        /* 0x40 */ sead::Buffer<Bone>* bones;
    };

    static void storeTransposed_(sead::Matrix44f* out, const nn::util::MatrixT4x3fType& mtx) {
        const auto rows01 = vzipq_f32(vld1q_f32(mtx.m[0]), vld1q_f32(mtx.m[1]));
        const auto rows23 = vzipq_f32(vld1q_f32(mtx.m[2]), vdupq_n_f32(0.0f));
        const auto col0 = vcombine_f32(vget_low_f32(rows01.val[0]), vget_low_f32(rows23.val[0]));
        const auto col1 = vcombine_f32(vget_high_f32(rows01.val[0]), vget_high_f32(rows23.val[0]));
        const auto col2 = vcombine_f32(vget_low_f32(rows01.val[1]), vget_low_f32(rows23.val[1]));
        const auto col3 = vcombine_f32(vget_high_f32(rows01.val[1]), vget_high_f32(rows23.val[1]));
        vst1q_f32(out->m[0], col0);
        vst1q_f32(out->m[1], col1);
        vst1q_f32(out->m[2], col2);
        vst1q_f32(out->m[3], col3);
    }

    /// @param depth  The number of parts layouts that contain the pane.
    /// @return the number of animations that control effects.
    static s32 collectBones(nn::ui2d::Pane* pane, s32 depth, BoneCollector* collector);
    /// @return the number of slots that are used.
    static u32 setupActionSlots(sead::Buffer<ActionSlot>* slots, const sead::Buffer<Bone>& bones,
                                sead::Heap* heap);
    static u8 getDefaultGroup(const LayoutEx* layout);

    sead::Buffer<ActionSlot>::constIterator actionSlotEnd_() const {
        return sead::Buffer<ActionSlot>::constIterator(mActionSlots.getBufferPtr(),
                                                       mNumActionSlots);
    }
    sead::Buffer<ActionSlot>::iterator actionSlotEnd_() {
        return sead::Buffer<ActionSlot>::iterator(mActionSlots.getBufferPtr(), mNumActionSlots);
    }

    /* 0x10 */ xlink2::UserInstanceELink* mUserInstance = nullptr;
    /* 0x18 */ sead::Buffer<Bone> mBones;
    /* 0x28 */ sead::Buffer<ActionSlot> mActionSlots;
    /* 0x38 */ u16 mNumActionSlots = 0;
};
static_assert(sizeof(EffectLinkUser) == 0x40);

}  // namespace eui
