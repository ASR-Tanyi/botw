/**
 * @brief Basic types of the 2D UI library.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_MathTypes.h>

namespace nn::ui2d {

class ControlCreator;
class Layout;
class Pane;
class TextSearcher;
struct BuildResSet;
struct ResExtUserDataList;

struct Size {
    void Set(f32 width_, f32 height_) {
        width = width_;
        height = height_;
    }

    f32 width;
    f32 height;
};

/// Arguments that are passed to the constructors of panes.
struct BuildArgSet {
    /* 0x00 */ util::Float2 magnify;
    /* 0x08 */ util::Float2 _8;
    /* 0x10 */ ControlCreator* pControlCreator;
    /* 0x18 */ TextSearcher* pTextSearcher;
    /// The layout that is being built.
    /* 0x20 */ Layout* pLayout;
    /* 0x28 */ Layout* pBodyLayout;
    /* 0x30 */ const BuildResSet* pCurrentBuildResSet;
    /* 0x38 */ const BuildResSet* pOverrideBuildResSet;
    /* 0x40 */ u16 overrideUsageFlag;
    /* 0x42 */ u16 overrideBasicUsageFlag;
    /* 0x44 */ u16 overrideMaterialUsageFlag;
    /* 0x48 */ const void* pOverridePaneBasicInfo;
    /* 0x50 */ Pane* pParentPane;
    /* 0x58 */ void* pGetUserShaderInformationFromUserDataCallback;
    /* 0x60 */ const ResExtUserDataList* pExtUserDataList;
    /* 0x68 */ bool _68;
    /* 0x69 */ bool _69;
};
static_assert(sizeof(BuildArgSet) == 0x70);

}  // namespace nn::ui2d
