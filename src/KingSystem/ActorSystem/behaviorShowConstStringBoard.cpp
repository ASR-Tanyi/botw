#include "KingSystem/ActorSystem/behaviorShowConstStringBoard.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act::ai {

ShowConstStringBoard::ShowConstStringBoard(const InitArg& arg) : Behavior(arg) {}

void ShowConstStringBoard::enter() {}

void ShowConstStringBoard::calc() {
    mBoardArg.line_color =
        sead::Color4f(mLineColor_s->x, mLineColor_s->y, mLineColor_s->z, *mLineAlpha_s);
    mBoardArg.bg_center_offset.set(*mBGCenterOffset_s);
    mBoardArg.bg_color = sead::Color4f(mBGColor_s->x, mBGColor_s->y, mBGColor_s->z, *mBGAlpha_s);
    mBoardArg.bg_rotate_radian = *mBGRotateRadian_s;
    mBoardArg.bg_scale.set(mBGScale_s->x, mBGScale_s->y);
    mBoardArg._0 = 0;
    mBoardArg.text_color = sead::Color4f(mTextColor_s->x, mTextColor_s->y, mTextColor_s->z, 1.0f);
    mBoardArg.text_scale = *mTextScale_s;
    mBoardArg.text_shadow_color =
        sead::Color4f(mTextShadowColor_s->x, mTextShadowColor_s->y, mTextShadowColor_s->z, 1.0f);
    mBoardArg.text_shadow_offset.set(mTextShadowOffset_s->x, mTextShadowOffset_s->y);
    getStaticParam(&mText_s, "Text");
    mBoardArg.text = mText_s;
    mActor->getMtx().getTranslation(mBoardArg.pos);
}

void ShowConstStringBoard::leave() {}

void ShowConstStringBoard::loadParams() {
    getStaticParam(&mTextScale_s, "TextScale");
    getStaticParam(&mBGRotateRadian_s, "BGRotateRadian");
    getStaticParam(&mBGAlpha_s, "BGAlpha");
    getStaticParam(&mLineAlpha_s, "LineAlpha");
    getStaticParam(&mText_s, "Text");
    getStaticParam(&mTextColor_s, "TextColor");
    getStaticParam(&mTextShadowOffset_s, "TextShadowOffset");
    getStaticParam(&mTextShadowColor_s, "TextShadowColor");
    getStaticParam(&mBGScale_s, "BGScale");
    getStaticParam(&mBGCenterOffset_s, "BGCenterOffset");
    getStaticParam(&mBGColor_s, "BGColor");
    getStaticParam(&mLineColor_s, "LineColor");
}

}  // namespace ksys::act::ai
