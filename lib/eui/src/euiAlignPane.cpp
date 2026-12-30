#include "eui/euiAlignPane.h"
#include <container/seadRingBuffer.h>
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadSafeString.h>
#include "eui/euiLayoutEx.h"
#include "eui/euiPartsEx.h"
#include "eui/euiPictureEx.h"
#include "eui/euiScreen.h"
#include "eui/euiTextBoxEx.h"
#include "eui/euiUtil.h"
#include "eui/euiWindowEx.h"

namespace eui {

namespace {

constexpr s32 cMaxChildNum = 128;

void SetTranslateXRounded(nn::ui2d::Pane* pane, f32 x) {
    pane->SetTranslateX(s32(x + (x >= 0.0f ? 0.5f : -0.5f)));
}

}  // namespace

AlignPane::AlignPane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg)
    : Pane(block, arg), mDefaultMargin(0.0f), mAlignType(AlignType_Center), mIsAlignRequested(true),
      mIsExtendEdge(false) {
    if (const auto* data = FindExtUserDataByName("AlignOn")) {
        const sead::SafeString type = data->GetString();
        if (type == "Center")
            mAlignType = AlignType_Center;
        else if (type == "Left")
            mAlignType = AlignType_Left;
        else if (type == "Right")
            mAlignType = AlignType_Right;
    }

    if (FindExtUserDataByName("AlignExtendEdge"))
        mIsExtendEdge = true;

    if (const auto* data = FindExtUserDataByName("AlignDefaultMargin"))
        mDefaultMargin = data->GetFloatArray()[0];

    if (auto* screen = static_cast<LayoutEx*>(arg.pLayout)->getScreen())
        screen->setHasAlignPane();
}

AlignPane::AlignPane(const AlignPane& other, LayoutEx* layout)
    : Pane(other), mDefaultMargin(other.mDefaultMargin), mAlignType(other.mAlignType),
      mIsAlignRequested(true), mIsExtendEdge(other.mIsExtendEdge) {
    if (auto* screen = layout->getScreen())
        screen->setHasAlignPane();
}

AlignPane::~AlignPane() = default;

void AlignPane::Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                          bool force_dirty) {
    if (mIsAlignRequested) {
        doAlign_();
        mIsAlignRequested = false;
    }
    Pane::Calculate(draw_info, context, force_dirty);
}

// NON_MATCHING: sead::FixedRingBuffer::pushBack checks the capacity
void AlignPane::doAlign_() {
    sead::FixedRingBuffer<ChildInfo, cMaxChildNum> children;
    f32 total_width = 0.0f;

    s32 idx = 0;
    for (auto& child : GetChildList()) {
        ChildInfo info;
        if (getAlignInfo_(&child, &info.width, &info.margin, &info.offset)) {
            info.pane = &child;
            if (mIsExtendEdge) {
                bool is_edge;
                if (mAlignType <= AlignType_Left) {
                    is_edge = idx == s32(GetChildList().size()) - 1 ||
                              (mAlignType == AlignType_Center && idx == 0);
                } else {
                    is_edge = idx == 0 && mAlignType == AlignType_Right;
                }
                if (is_edge) {
                    info.width = 0.0f;
                    info.offset = 0.0f;
                }
            }
            children.pushBack(info);
            total_width += info.width + info.margin;
        }
        ++idx;
    }

    const s32 num = children.size();
    if (num == 0)
        return;

    if (mAlignType <= AlignType_Left) {
        total_width -= children(0).margin;
        const f32 area_width = mAlignType == AlignType_Center ? total_width : GetSize().width;
        f32 x = area_width * -0.5f;
        for (s32 i = 0; i < num; ++i) {
            if (i != 0)
                x += children(i).margin;
            const auto& info = children(i);
            SetTranslateXRounded(info.pane, x + info.width * 0.5f - info.offset);
            x += children(i).width;
        }

        if (!mIsExtendEdge)
            return;

        if (mAlignType == AlignType_Center) {
            const f32 width = (GetSize().width - total_width) * 0.5f;
            auto& last = children(num - 1);
            last.pane->SetWidth(width);
            if (last.pane->GetBasePositionX() == HorizontalPosition_Right)
                last.pane->SetTranslateX(width + last.pane->GetTranslate().x);
            else if (last.pane->GetBasePositionX() == HorizontalPosition_Center)
                last.pane->SetTranslateX(width * 0.5f + last.pane->GetTranslate().x);

            auto& first = children(0);
            first.pane->SetWidth(width);
            if (first.pane->GetBasePositionX() == HorizontalPosition_Left)
                first.pane->SetTranslateX(first.pane->GetTranslate().x - width);
            else if (first.pane->GetBasePositionX() == HorizontalPosition_Center)
                first.pane->SetTranslateX(first.pane->GetTranslate().x + width * -0.5f);
        } else if (mAlignType == AlignType_Left) {
            const f32 width = GetSize().width - total_width;
            auto& last = children(num - 1);
            last.pane->SetWidth(width);
            if (last.pane->GetBasePositionX() == HorizontalPosition_Right)
                last.pane->SetTranslateX(width + last.pane->GetTranslate().x);
            else if (last.pane->GetBasePositionX() == HorizontalPosition_Center)
                last.pane->SetTranslateX(width * 0.5f + last.pane->GetTranslate().x);
        }
    } else {
        total_width -= children(num - 1).margin;
        f32 x = GetSize().width * 0.5f;
        for (s32 i = num - 1; i >= 0; --i) {
            if (i != num - 1)
                x -= children(i).margin;
            const auto& info = children(i);
            SetTranslateXRounded(info.pane, x - info.width * 0.5f - info.offset);
            x -= children(i).width;
        }

        if (mIsExtendEdge) {
            const f32 width = GetSize().width - total_width;
            auto& first = children(0);
            first.pane->SetWidth(width);
            if (first.pane->GetBasePositionX() == HorizontalPosition_Left)
                first.pane->SetTranslateX(first.pane->GetTranslate().x - width);
            else if (first.pane->GetBasePositionX() == HorizontalPosition_Center)
                first.pane->SetTranslateX(first.pane->GetTranslate().x + width * -0.5f);
        }
    }
}

// NON_MATCHING: the conditions of the text position are swapped
bool AlignPane::getAlignInfo_(nn::ui2d::Pane* pane, f32* width, f32* margin, f32* offset) {
    const f32 pane_width = pane->GetSize().width;
    const bool is_visible = pane->IsVisible() && pane->GetAlpha() != 0;
    *offset = 0.0f;

    auto* parts = nn::ui2d::DynamicCast<PartsEx*>(pane);
    const bool has_parts = parts != nullptr;
    bool result = is_visible && !has_parts;
    if (is_visible && has_parts) {
        const auto* layout = static_cast<LayoutEx*>(parts->GetLayout());
        result = layout->getAnimState() != LayoutEx::AnimState_Closed;
    }

    if (auto* text_box = nn::ui2d::DynamicCast<TextBoxEx*>(pane)) {
        *width = text_box->GetTextDrawRect().GetWidth();
        f32 a = 0.0f;
        f32 b = 0.0f;
        bool is_center = true;
        if (text_box->GetTextPositionX() == HorizontalPosition_Right) {
            a = *width;
            b = pane_width;
            is_center = false;
        } else if (text_box->GetTextPositionX() == HorizontalPosition_Left) {
            a = pane_width;
            b = *width;
            is_center = false;
        }
        if (!is_center)
            *offset = -(a * 0.5f - b * 0.5f);
    } else if (parts) {
        Bound bound;
        for (auto& child : pane->GetChildList())
            calcPartsBound_(&child, &bound, 0.0f);
        *width = bound.max - bound.min;
        *offset = bound.min + *width * 0.5f;
        result &= *width != 0.0f;
    } else {
        *width = pane_width * sead::Mathf::abs(pane->GetScale().x);
    }

    switch (pane->GetBasePositionX()) {
    case HorizontalPosition_Left:
        *offset += pane_width * 0.5f;
        break;
    case HorizontalPosition_Right:
        *offset += pane_width * -0.5f;
        break;
    default:
        break;
    }

    if (result) {
        const auto* data = pane->FindExtUserDataByName("AlignMargin");
        *margin = data ? data->GetFloatArray()[0] : mDefaultMargin;
    }
    return result;
}

void AlignPane::calcPartsBound_(nn::ui2d::Pane* pane, Bound* bound, f32 pos) {
    if (!pane->IsVisible())
        return;

    if (pane->GetAlpha() == 0) {
        if (pane->IsInfluencedAlpha())
            return;
    } else if (!pane->FindExtUserDataByName("AlignIgnore")) {
        const f32 width = pane->GetSize().width;
        pos += pane->GetTranslate().x;

        f32 min;
        f32 max;
        if (auto* text_box = nn::ui2d::DynamicCast<TextBoxEx*>(pane)) {
            const f32 text_width = text_box->GetTextDrawRect().GetWidth();
            if (text_box->GetTextPositionX() == HorizontalPosition_Right) {
                max = width * 0.5f + pos;
                min = max - text_width;
            } else if (text_box->GetTextPositionX() == HorizontalPosition_Left) {
                min = pos + width * -0.5f;
                max = min + text_width;
            } else {
                min = pos - text_width * 0.5f;
                max = pos + text_width * 0.5f;
            }
        } else if (nn::font::IsDerivedFrom<PictureEx>(pane) ||
                   nn::font::IsDerivedFrom<WindowEx>(pane)) {
            const f32 half_width = width * 0.5f * sead::Mathf::abs(pane->GetScale().x);
            min = pos - half_width;
            max = pos + half_width;
        } else {
            min = 0.0f;
            max = 0.0f;
        }

        if (min < max) {
            switch (pane->GetBasePositionX()) {
            case HorizontalPosition_Left:
                min += width * 0.5f;
                max += width * 0.5f;
                break;
            case HorizontalPosition_Right:
                min -= width * 0.5f;
                max -= width * 0.5f;
                break;
            default:
                break;
            }
        }

        if (min < bound->min)
            bound->min = min;
        if (bound->max < max)
            bound->max = max;
    }

    for (auto& child : pane->GetChildList())
        calcPartsBound_(&child, bound, pos);
}

}  // namespace eui
