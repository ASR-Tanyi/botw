#pragma once

#include <container/seadObjArray.h>
#include <eui/euiMessageString.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

/// Shows the balloons of characters that are talking.
class ScreenMessage3D : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMessage3D, ScreenBaseEx)
public:
    ScreenMessage3D();

    enum class Result {
        Ok = 0,
        MessageSetNotFound = 1,
        MessageNotFound = 2,
    };

    bool isEnableControl() const override { return true; }

    Result setMessage(const sead::SafeString& file, const sead::SafeString& label);
    /// Shows the current message above an actor.
    void openBalloon(act::BaseProc* proc, f32 a2, bool a3);
    /// @param reset  Whether the actor is released.
    void closeBalloon(act::BaseProc* proc, bool reset);
    void closeAllBalloons(bool reset);
    bool hasBalloon(act::BaseProc* proc) const;

protected:
    static constexpr s32 cNumBalloons = 4;

    struct Balloon {
        enum class State {
            Init = 0,
            Closing = 5,
            Closed = 6,
        };

        virtual ~Balloon() = default;

        void close();
        void reset();
        bool isClosing() const { return state == State::Closing || state == State::Closed; }

        /* 0x08 */ eui::LayoutEx* layout = nullptr;
        /* 0x10 */ nn::ui2d::Pane* pane = nullptr;
        /* 0x18 */ eui::TextBoxEx* text_box = nullptr;
        /* 0x20 */ eui::Animator* animator = nullptr;
        /* 0x28 */ void* _28 = nullptr;
        /* 0x30 */ void* _30 = nullptr;
        /* 0x38 */ act::BaseProcLink link;
        /* 0x48 */ State state = State::Closed;
        /* 0x4c */ s32 _4c = -1;
        /* 0x50 */ s32 _50 = 0;
        /* 0x54 */ f32 _54 = 0.0;
        /* 0x58 */ bool _58 = false;
        /* 0x59 */ bool _59 = false;
        /* 0x5a */ bool _5a = false;
        /* 0x5b */ bool _5b = false;
        /* 0x60 */ eui::MessageString message;
        /* 0x70 */ sead::Vector2f _70;
        /* 0x78 */ f32 _78 = 0.0;
        /* 0x7c */ f32 _7c = 0.0;
        /* 0x80 */ f32 _80 = 0.0;
        /* 0x84 */ f32 _84 = 0.0;
        /* 0x88 */ u8 _88[0xa8 - 0x88];
        /* 0xa8 */ bool _a8 = false;
        /* 0xac */ u32 _ac = 0;
        /* 0xb0 */ f32 _b0 = 0.0;
        /* 0xb8 */ u8 _b8[0xd0 - 0xb8];
    };
    static_assert(sizeof(Balloon) == 0xd0);

    const char* getLayoutName_() const override { return "Message3D_00"; }
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    void onBeforeStageGen_() override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onCloseEnd_() override;

private:
    /* 0x300 */ sead::FixedObjArray<Balloon, cNumBalloons> mBalloons;
    /* 0x680 */ eui::MessageString mMessage;
    /* 0x690 */ s32 mMessagePage = 0;
    /* 0x698 */ sead::CriticalSection mCS;
};
static_assert(sizeof(ScreenMessage3D) == 0x6d8);

}  // namespace ksys::ui
