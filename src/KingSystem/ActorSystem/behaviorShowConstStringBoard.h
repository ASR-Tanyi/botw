#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/StringBoard.h"

namespace ksys::act::ai {

class ShowConstStringBoard : public Behavior {
    SEAD_RTTI_OVERRIDE(ShowConstStringBoard, Behavior)
public:
    explicit ShowConstStringBoard(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    struct BoardArg {
        s32 _0 = 3;
        sead::SafeString text;
        f32 text_scale = 1.0f;
        f32 _1c = 0.0f;
        sead::Color4f text_color = sead::Color4f::cBlack;
        sead::Color4f text_shadow_color = sead::Color4f::cBlack;
        sead::Vector2f text_shadow_offset{0.0f, 0.0f};
        sead::Vector2f bg_scale{1.0f, 1.0f};
        sead::Color4f bg_color = sead::Color4f::cBlue;
        sead::Vector3f bg_center_offset{0.0f, 0.0f, 0.0f};
        sead::Vector2f _6c{0.0f, 0.0f};
        f32 bg_rotate_radian = 0.0f;
        sead::Vector3f pos{0.0f, 0.0f, 0.0f};
        sead::Color4f line_color = sead::Color4f::cBlack;
    };

    const f32* mTextScale_s{};
    const f32* mBGRotateRadian_s{};
    const f32* mBGAlpha_s{};
    const f32* mLineAlpha_s{};
    sead::SafeString mText_s{};
    const sead::Vector3f* mTextColor_s{};
    const sead::Vector3f* mTextShadowOffset_s{};
    const sead::Vector3f* mTextShadowColor_s{};
    const sead::Vector3f* mBGScale_s{};
    const sead::Vector3f* mBGCenterOffset_s{};
    const sead::Vector3f* mBGColor_s{};
    const sead::Vector3f* mLineColor_s{};
    void* _90 = nullptr;
    BoardArg mBoardArg;
    StringBoard mStringBoard;
};
KSYS_CHECK_SIZE_NX150(ShowConstStringBoard, 0x138);

}  // namespace ksys::act::ai
