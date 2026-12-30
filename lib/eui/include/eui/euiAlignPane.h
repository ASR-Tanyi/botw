#pragma once

#include <nn/ui2d/ui2d_Pane.h>

namespace eui {

class LayoutEx;

/// A pane that places its children next to each other.
class AlignPane : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    enum AlignType : u8 {
        AlignType_Center = 0,
        AlignType_Left = 1,
        AlignType_Right = 2,
    };

    AlignPane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg);
    AlignPane(const AlignPane& other, LayoutEx* layout);
    ~AlignPane() override;

    void Calculate(nn::ui2d::DrawInfo& draw_info, CalculateContext& context,
                   bool force_dirty) override;

    void requestAlign() { mIsAlignRequested = true; }

private:
    struct Bound {
        f32 min = 0.0f;
        f32 max = 0.0f;
    };

    struct ChildInfo {
        nn::ui2d::Pane* pane = nullptr;
        f32 width = 0.0f;
        /// The distance to the previous child.
        f32 margin = 0.0f;
        /// The distance between the center of the contents and the center of the pane.
        f32 offset = 0.0f;
    };

    void doAlign_();
    bool getAlignInfo_(nn::ui2d::Pane* pane, f32* width, f32* margin, f32* offset);

    static void calcPartsBound_(nn::ui2d::Pane* pane, Bound* bound, f32 pos);

    /* 0xdc */ f32 mDefaultMargin;
    /* 0xe0 */ u8 mAlignType;
    /* 0xe1 */ bool mIsAlignRequested;
    /// The last child is resized to fill the pane.
    /* 0xe2 */ bool mIsExtendEdge;
};
static_assert(sizeof(AlignPane) == 0xf0);

}  // namespace eui
