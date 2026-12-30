#pragma once

#include <eui/euiLetterAnimControl.h>
#include <eui/euiMessageString.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::act {
class Actor;
}

namespace ksys::ui {

class TagProcessor;

/// Shows what characters say.
class ScreenMessageDialog : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageDialog, ScreenBaseEx)
public:
    enum class Result {
        Ok = 0,
        MessageSetNotFound = 1,
        MessageNotFound = 2,
    };

    enum class State {
        _3 = 3,
        _6 = 6,
        _7 = 7,
        Closed = 10,
    };

    /// The frame that is displayed around the message depends on this.
    enum class ViewType {
        Normal = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
        _4 = 4,
        _5 = 5,
    };

    explicit ScreenMessageDialog(bool is_special);

    bool isEnableControl() const override { return true; }

    Result setMessage(const sead::SafeString& file, const sead::SafeString& label);
    void start();
    s32 getChoiceNum() const;
    u16 getChoiceLabel(s32 idx) const;
    void setName(ViewType type, const eui::MessageString& name);
    void setActor(act::Actor* actor);
    void startActorAnimation();
    void updateMouthType();
    bool isEnding() const;
    void sub_71010B34A0(bool x);
    void setPlacedItemStockNum(bool is_placed, s32 num);

    State getState() const { return mState; }
    const sead::SafeString& getMessageFile() const { return mMessageFile; }
    const sead::SafeString& getMessageLabel() const { return mMessageLabel; }
    act::Actor* getActor() const { return mActor; }
    s32 getSelectedChoice() const { return mSelectedChoice; }
    s32 getTradeItemNum() const { return mTradeItemNum; }
    void set5e4(f32 value) { _5e4 = value; }
    void set718(s32 value) { _718 = value; }
    void set76c(bool value) { _76c = value; }

protected:
    const char* getLayoutName_() const override {
        if (mIsSpecial)
            return "MessageSp_00";
        return "Message_00";
    }
    eui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onOpenStart_() override;
    void onOpenEnd_() override;
    void onCloseEnd_() override;
    void onButtonDownStart_(eui::AnimButton* button) override;
    void onButtonDownEnd_(eui::AnimButton* button) override;

private:
    using TagInfo = sead::MessageSet<char16>::TagInfo;

    void handleAppTag_(const TagInfo* tag);
    /// @return whether a flag is set.
    bool isFlagOn_(const char16* name, u16 length);
    bool getItemName_(const TagInfo* tag, void* message);

    /* 0x300 */ eui::LetterAnimControl* mLetterControl = nullptr;
    /* 0x308 */ eui::LetterAnimControl* mShadowLetterControl = nullptr;
    /* 0x310 */ sead::Delegate1<ScreenMessageDialog, const TagInfo*> mAppTagDelegate;
    /* 0x330 */ sead::Delegate2R<ScreenMessageDialog, const char16*, u16, bool> mFlagDelegate;
    /* 0x350 */ State mState = State::Closed;
    /* 0x358 */ void* _358 = nullptr;
    /* 0x360 */ void* _360 = nullptr;
    /* 0x368 */ eui::Animator* _368 = nullptr;
    /* 0x370 */ eui::Animator* mNameAnimator = nullptr;
    /* 0x378 */ eui::Animator* _378 = nullptr;
    /* 0x380 */ void* _380 = nullptr;
    /* 0x388 */ void* _388 = nullptr;
    /* 0x390 */ void* _390 = nullptr;
    /* 0x398 */ void* _398 = nullptr;
    /* 0x3a0 */ eui::MessageString mMessage;
    /* 0x3b0 */ sead::FixedSafeString<256> mMessageFile;
    /* 0x4c8 */ sead::FixedSafeString<256> mMessageLabel;
    /// The next page. -1 if there are no pages left.
    /* 0x5e0 */ s32 mNextPage = -1;
    /* 0x5e4 */ f32 _5e4 = 0.0;
    /* 0x5e8 */ s32 _5e8 = 0;
    /* 0x5ec */ s32 mSelectedChoice = -1;
    /* 0x5f0 */ u8 _5f0[0x718 - 0x5f0];
    /* 0x718 */ s32 _718 = 0;
    /* 0x720 */ act::Actor* mActor = nullptr;
    /* 0x728 */ act::BaseProcLink mActorLink;
    /* 0x738 */ s32 mPlacedItemStockNum = -1;
    /* 0x73c */ s32 mTradeItemNum = 0;
    /* 0x740 */ f32 mSmallTextOffset = 3.0;
    /* 0x744 */ s32 _744 = 0;
    /* 0x748 */ sead::Delegate2R<ScreenMessageDialog, const TagInfo*, void*, bool>
        mItemNameDelegate;
    /* 0x768 */ s16 _768 = -1;
    /* 0x76a */ bool mIsSpecial;
    /* 0x76b */ bool _76b = false;
    /* 0x76c */ bool _76c = false;
    /* 0x76d */ bool _76d = false;
    /* 0x76e */ bool _76e = false;
    /* 0x76f */ bool _76f = false;
    /* 0x770 */ bool _770 = false;
    /* 0x771 */ bool _771 = false;
    /// See ViewType.
    /* 0x772 */ u8 mViewType = u8(ViewType::Normal);
    /* 0x773 */ u8 _773 = 0;
    /* 0x774 */ s32 mMouthType = 0;
    /* 0x778 */ TagProcessor* mMessageTagProcessor = nullptr;
    /* 0x780 */ f32 _780 = 0.0;
    /* 0x784 */ f32 _784 = 0.0;
};
static_assert(sizeof(ScreenMessageDialog) == 0x788);

}  // namespace ksys::ui
