#include "eui/euiUtil.h"
#include <arm_neon.h>
#include <cmath>
#include <cstring>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_DrawInfo.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_Group.h>
#include <nn/ui2d/ui2d_Layout.h>
#include <nn/ui2d/ui2d_Material.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <nn/ui2d/ui2d_TextureInfo.h>
#include "eui/euiAlignPane.h"
#include "eui/euiBoundingEx.h"
#include "eui/euiCapturePane.h"
#include "eui/euiDirection.h"
#include "eui/euiDynamicCapturePane.h"
#include "eui/euiDynamicCaptureUsePictureEx.h"
#include "eui/euiDynamicCaptureUseWindowEx.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiMassDrawPane.h"
#include "eui/euiMessageString.h"
#include "eui/euiMessageTag.h"
#include "eui/euiMultiFilterPictureEx.h"
#include "eui/euiMultiFilterWindowEx.h"
#include "eui/euiPartsEx.h"
#include "eui/euiPictureEx.h"
#include "eui/euiRootPane.h"
#include "eui/euiScalableFontTextBoxEx.h"
#include "eui/euiScissorPane.h"
#include "eui/euiScreen.h"
#include "eui/euiTextBoxEx.h"
#include "eui/euiWindowEx.h"

namespace eui {

using nn::ui2d::DynamicCast;

// NON_MATCHING: the position is adjusted with conditional selects instead of branches
void CalcPaneBoundBox(sead::BoundBox2f* bound, const nn::ui2d::Pane& pane) {
    const f32 width = sead::Mathf::abs(pane.GetSize().width * pane.GetGlobalMatrix().m[0][0]);
    const f32 height = sead::Mathf::abs(pane.GetSize().height * pane.GetGlobalMatrix().m[1][1]);
    sead::Vector2f center;
    GetPanePosition(&center, pane);
    const f32 half_width = width * 0.5f;
    const f32 half_height = height * 0.5f;
    if (pane.GetBasePositionX() == nn::ui2d::Pane::HorizontalPosition_Left)
        center.x += half_width;
    else if (pane.GetBasePositionX() == nn::ui2d::Pane::HorizontalPosition_Right)
        center.x -= half_width;
    if (pane.GetBasePositionY() == nn::ui2d::Pane::VerticalPosition_Top)
        center.y -= half_height;
    else if (pane.GetBasePositionY() == nn::ui2d::Pane::VerticalPosition_Bottom)
        center.y += half_height;
    bound->setMin({center.x - half_width, center.y - half_height});
    bound->setMax({center.x + half_width, center.y + half_height});
}

const nn::ui2d::ResExtUserData* FindExtUserDataFromList(const nn::ui2d::ResExtUserDataList* list,
                                                        const char* name) {
    if (!list)
        return nullptr;

    const nn::ui2d::ResExtUserData* data = list->GetArray();
    const size_t count = list->GetCount();
    for (size_t i = 0; i < count; ++i, ++data) {
        if (std::strcmp(name, data->GetName()) == 0)
            return data;
    }
    return nullptr;
}

f32 GetRadAngleOfDirection(Direction direction) {
    switch (direction.value()) {
    case Direction::Up:
        return sead::Mathf::piHalf();
    case Direction::Down:
        return -sead::Mathf::piHalf();
    case Direction::Left:
        return sead::Mathf::pi();
    default:
        return 0.0f;
    }
}

void AdjustPaneSizeToTextSize(nn::ui2d::Pane* pane, LayoutEx* layout) {
    const auto* text_box_name = pane->FindExtUserDataByName("AdjustToTextOn");
    if (!text_box_name)
        return;

    const char* name = text_box_name->GetString();
    auto* text_box = DynamicCast<TextBoxEx*>(layout->GetRootPane()->FindPaneByName(name, true));
    if (!text_box)
        return;

    sead::Vector2f margin = sead::Vector2f::zero;
    bool is_width_only = false;
    if (const auto* data = pane->FindExtUserDataByName("AdjustToTextMargin")) {
        margin.x = data->GetFloatArray()[0];
        if (data->GetCount() >= 2)
            margin.y = data->GetFloatArray()[1];
        else
            is_width_only = true;
    }

    sead::Vector2f min_size = sead::Vector2f::zero;
    if (auto* window = DynamicCast<WindowEx*>(pane)) {
        const auto& frame_size = window->GetFrameSize();
        const f32 left = frame_size.left;
        const f32 right = frame_size.right;
        const f32 top = frame_size.top;
        const f32 bottom = frame_size.bottom;
        const bool no_content =
            window->GetWindowKind() == nn::ui2d::Window::WindowKind_HorizontalNoContent;
        const f32 width = left + right;
        min_size.x = no_content ? right * 2.0f : width;
        min_size.y = top + bottom;
    }
    if (const auto* data = pane->FindExtUserDataByName("AdjustToTextMinSize")) {
        if (data->GetCount() > 0) {
            min_size.x = sead::Mathf::max(min_size.x, data->GetFloatArray()[0]);
            if (data->GetCount() > 1)
                min_size.y = sead::Mathf::max(min_size.y, data->GetFloatArray()[1]);
        }
    }

    const auto rect = text_box->GetTextDrawRect();
    nn::ui2d::Size size;
    size.width = sead::Mathf::max(rect.GetWidth() + margin.x * 2.0f, min_size.x);
    if (is_width_only)
        size.height = pane->GetSize().height;
    else
        size.height = sead::Mathf::max(rect.top - rect.bottom + margin.y * 2.0f, min_size.y);
    pane->SetSize(size);
    layout->setAdjustPaneSizeToText();
}

// NON_MATCHING: regalloc
void CenteringPanePair(nn::ui2d::Pane* pane) {
    const auto* left_name = pane->FindExtUserDataByName("CenteringPairLeft");
    if (!left_name)
        return;
    const auto* right_name = pane->FindExtUserDataByName("CenteringPairRight");
    if (!right_name)
        return;

    auto* left = pane->FindPaneByName(left_name->GetString(), true);
    auto* right = pane->FindPaneByName(right_name->GetString(), true);
    if (!left || !right)
        return;

    // One of the panes must be a text box whose text is next to the other pane.
    nn::ui2d::Pane* other;
    TextBoxEx* text_box;
    f32 sign;
    if (auto* right_text = DynamicCast<TextBoxEx*>(right)) {
        if (right_text->GetTextPositionX() != nn::ui2d::Pane::HorizontalPosition_Left)
            return;
        other = left;
        text_box = right_text;
        sign = 1.0f;
    } else if (auto* left_text = DynamicCast<TextBoxEx*>(left)) {
        if (left_text->GetTextPositionX() != nn::ui2d::Pane::HorizontalPosition_Right)
            return;
        other = right;
        text_box = left_text;
        sign = -1.0f;
    } else {
        return;
    }

    const auto* margin_data = pane->FindExtUserDataByName("CenteringPairMargin");
    const f32 margin = margin_data ? margin_data->GetFloatArray()[0] : 0.0f;
    const f32 text_width = text_box->GetTextDrawRect().GetWidth();
    const f32 width = margin + (other->GetSize().width + text_width);
    other->SetTranslateX(sign * (other->GetSize().width - width) * 0.5f);
    text_box->SetTranslateX(sign * ((width + text_box->GetSize().width) * 0.5f - text_width));
}

void ApplyTextureInfoToMaterial(nn::ui2d::Pane* pane, const nn::ui2d::TextureInfo& info,
                                s32 tex_map_idx) {
    const s32 num_materials = pane->GetMaterialCount();
    for (s32 i = 0; i < num_materials; ++i) {
        auto* material = pane->GetMaterial(i);
        if (tex_map_idx < material->GetTexMapCount())
            material->GetTexMapArray()[tex_map_idx].pTextureInfo = &info;
    }
}

void ApplyCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (!DynamicCast<PictureEx*>(pane) && !DynamicCast<WindowEx*>(pane))
        return;

    const auto* name = pane->FindExtUserDataByName("CaptureUseName");
    if (!name)
        return;
    const auto* index = pane->FindExtUserDataByName("CaptureUseIndex");
    if (!index)
        return;

    auto* capture_pane =
        DynamicCast<CapturePane*>(FindPaneByPath(name->GetString(), layout, nullptr));
    if (capture_pane)
        ApplyTextureInfoToMaterial(pane, *capture_pane->getTextureInfo(), index->GetIntArray()[0]);
}

nn::ui2d::Pane* FindPaneByPath(const char* path, LayoutEx* layout, LayoutEx** pane_layout) {
    if (path[0] == '/') {
        while (layout->getParentLayout())
            layout = layout->getParentLayout();
        ++path;
    }

    if (path[0] == '\0')
        return nullptr;

    const sead::SafeString path_string = path;
    sead::FixedSafeString<64> name;
    const sead::SafeString parent_name = "..";
    auto it = path_string.tokenBegin("/");
    const auto end = path_string.tokenEnd("/");
    do {
        it.getAndForward(&name);
        if (it == end) {
            if (pane_layout)
                *pane_layout = layout;
            return layout->GetRootPane()->FindPaneByName(name.cstr(), true);
        }

        if (name == parent_name)
            layout = layout->getParentLayout();
        else
            layout = layout->findPartsLayout(name.cstr());
    } while (layout);
    return nullptr;
}

void ApplyDynamicCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout) {
    auto* picture = DynamicCast<DynamicCaptureUsePictureEx*>(pane);
    auto* window = DynamicCast<DynamicCaptureUseWindowEx*>(pane);
    if (!picture && !window)
        return;

    const auto* name = pane->FindExtUserDataByName("DynamicCaptureUseName");
    if (!name)
        return;
    const auto* index = pane->FindExtUserDataByName("DynamicCaptureUseIndex");
    if (!index)
        return;

    auto* capture_pane =
        DynamicCast<DynamicCapturePane*>(FindPaneByPath(name->GetString(), layout, nullptr));
    if (!capture_pane)
        return;

    if (picture)
        picture->setupDynamicCapture(capture_pane, index->GetIntArray()[0]);
    else if (window)
        window->setupDynamicCapture(capture_pane, index->GetIntArray()[0]);
}

void IteratePaneForRequestCapture(nn::ui2d::Pane* pane) {
    if (auto* capture_pane = DynamicCast<CapturePane*>(pane))
        capture_pane->requestCapture();

    for (auto& child : pane->GetChildList())
        IteratePaneForRequestCapture(&child);
}

void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = DynamicCast<PartsEx*>(pane))
        layout = static_cast<LayoutEx*>(parts->GetLayout());

    SetupPaneForCapture(pane, layout);

    for (auto& child : pane->GetChildList())
        IteratePaneForSetupPaneAfterBuild(&child, layout);
}

void SetupPaneForCapture(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* capture_pane = DynamicCast<CapturePane*>(pane)) {
        auto* screen = layout->getScreen();
        const char* name = screen ? screen->getName().cstr() : layout->GetName();
        capture_pane->initializeCaptureTextureData_(name);
    }
    ApplyCaptureUse(pane, layout);
}

void IteratePaneForFreeCapture(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = DynamicCast<PartsEx*>(pane))
        layout = static_cast<LayoutEx*>(parts->GetLayout());

    FreeCapture(pane);

    for (auto& child : pane->GetChildList())
        IteratePaneForFreeCapture(&child, layout);
}

void FreeCapture(nn::ui2d::Pane* pane) {
    if (auto* capture_pane = DynamicCast<CapturePane*>(pane))
        capture_pane->freeDynamicTexture();
}

static nn::util::MatrixT4x4fType ToNnMatrix(const sead::Matrix44f& mtx) {
    nn::util::MatrixT4x4fType result;
    const auto row0 = vld1q_f32(mtx.m[0]);
    const auto row1 = vld1q_f32(mtx.m[1]);
    const auto row2 = vld1q_f32(mtx.m[2]);
    const auto row3 = vld1q_f32(mtx.m[3]);
    vst1q_f32(result.m[0], row0);
    vst1q_f32(result.m[1], row1);
    vst1q_f32(result.m[2], row2);
    vst1q_f32(result.m[3], row3);
    return result;
}

static nn::util::MatrixT4x3fType ToNnMatrix(const sead::Matrix34f& mtx) {
    nn::util::MatrixT4x3fType result;
    vst1q_f32(result.m[0], vld1q_f32(mtx.m[0]));
    vst1q_f32(result.m[1], vld1q_f32(mtx.m[1]));
    vst1q_f32(result.m[2], vld1q_f32(mtx.m[2]));
    return result;
}

// NON_MATCHING: the destructors are equivalent but have other names in the symbol table
void SetupDrawInfoOrtho(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size) {
    const f32 half_width = size.width * 0.5f;
    const f32 half_height = size.height * 0.5f;
    const sead::OrthoProjection projection(0.0f, 300.0f, half_height, -half_height, -half_width,
                                           half_width);
    sead::OrthoCamera camera(projection);
    camera.updateViewMatrix();

    const auto projection_mtx = ToNnMatrix(projection.getDeviceProjectionMatrix());
    draw_info->SetProjectionMtx(projection_mtx);
    draw_info->SetViewMtx(ToNnMatrix(camera.getMatrix()));
}

// NON_MATCHING: the destructors are equivalent but have other names in the symbol table
void SetupDrawInfoPerspective(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size, f32 fovy) {
    const f32 half_width = size.width * 0.5f;
    const f32 half_height = size.height * 0.5f;
    const f32 distance = half_height / std::tan(fovy * 0.5f);
    const sead::PerspectiveProjection projection(1.0f, 10000.0f, fovy, half_width / half_height);
    sead::LookAtCamera camera(sead::Vector3f(0.0f, 0.0f, distance), sead::Vector3f::zero,
                              sead::Vector3f::ey);
    camera.updateViewMatrix();

    const auto projection_mtx = ToNnMatrix(projection.getDeviceProjectionMatrix());
    draw_info->SetProjectionMtx(projection_mtx);
    draw_info->SetViewMtx(ToNnMatrix(camera.getMatrix()));
}

nn::ui2d::Pane* ClonePaneTree(const nn::ui2d::Pane* pane, LayoutEx* layout, bool is_root) {
    using nn::ui2d::Layout;

    nn::ui2d::Pane* clone;
    if (auto* capture = DynamicCast<const CapturePane*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<CapturePane>(*capture, layout);
    } else if (auto* dynamic_capture = DynamicCast<const DynamicCapturePane*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<DynamicCapturePane>(*dynamic_capture, layout);
    } else if (auto* scissor = DynamicCast<const ScissorPane*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<ScissorPane>(*scissor);
    } else if (auto* mass_draw = DynamicCast<const MassDrawPane*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<MassDrawPane>(*mass_draw);
    } else if (auto* filter_picture = DynamicCast<const MultiFilterPictureEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<MultiFilterPictureEx>(*filter_picture, layout);
    } else if (auto* filter_window = DynamicCast<const MultiFilterWindowEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<MultiFilterWindowEx>(*filter_window, layout);
    } else if (auto* use_picture = DynamicCast<const DynamicCaptureUsePictureEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<DynamicCaptureUsePictureEx>(*use_picture);
    } else if (auto* use_window = DynamicCast<const DynamicCaptureUseWindowEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<DynamicCaptureUseWindowEx>(*use_window);
    } else if (auto* scalable_text = DynamicCast<const ScalableFontTextBoxEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<ScalableFontTextBoxEx>(*scalable_text, layout);
    } else if (auto* picture = DynamicCast<const PictureEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<PictureEx>(*picture);
    } else if (auto* window = DynamicCast<const WindowEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<WindowEx>(*window);
    } else if (auto* text_box = DynamicCast<const TextBoxEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<TextBoxEx>(*text_box, layout);
    } else if (auto* bounding = DynamicCast<const BoundingEx*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<BoundingEx>(*bounding);
    } else if (auto* parts = DynamicCast<const PartsEx*>(pane)) {
        if (is_root) {
            auto* new_parts = Layout::AllocateAndConstructAligned<PartsEx>(*parts);
            new_parts->SetLayout(layout);
            layout->SetRootPane(new_parts);
            clone = new_parts;
        } else {
            // The panes of parts layouts are cloned along with the layout.
            const auto& parts_layout = *static_cast<const LayoutEx*>(parts->GetLayout());
            auto* new_layout = new (Layout::AllocateMemory(sizeof(LayoutEx), 0x10))
                LayoutEx(parts_layout, parts->GetName(), layout);
            DynamicCast<PartsEx*>(new_layout->GetRootPane())->SetLayout(new_layout);
            return new_layout->GetRootPane();
        }
    } else if (auto* align = DynamicCast<const AlignPane*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<AlignPane>(*align, layout);
    } else if (auto* root = DynamicCast<const RootPane*>(pane)) {
        clone = Layout::AllocateAndConstructAligned<RootPane>(*root, layout);
    } else {
        clone = Layout::AllocateAndConstructAligned<nn::ui2d::Pane>(*pane);
    }

    for (const auto& child : pane->GetChildList())
        clone->AppendChild(ClonePaneTree(&child, layout, false));
    return clone;
}

nn::ui2d::Group* CloneGroup(const nn::ui2d::Group& group, nn::ui2d::Pane* root_pane) {
    auto* new_group = nn::ui2d::Layout::AllocateAndConstruct<nn::ui2d::Group>(group.GetName());
    for (const auto& link : group.GetPaneLinkList())
        new_group->AppendPane(root_pane->FindPaneByName(link.target->GetName(), true));
    return new_group;
}

void CreateLayoutItemUniqueName(sead::StringBuilderBase<char>* builder, const char* name,
                                const LayoutEx* layout) {
    builder->clear();
    AppendLayoutItemUniqueName(builder, name, layout);
}

void AppendLayoutItemUniqueName(sead::StringBuilderBase<char>* builder, const char* name,
                                const LayoutEx* layout) {
    if (layout) {
        const LayoutEx* layouts[5];
        s32 num_layouts = 0;
        while (const auto* parent = layout->getParentLayout()) {
            layouts[num_layouts++] = layout;
            if (num_layouts >= 5)
                break;
            layout = parent;
        }
        for (s32 i = 0; i < num_layouts; ++i) {
            builder->append(layouts[num_layouts - 1 - i]->GetRootPane()->GetName(), -1);
            builder->append("-", -1);
        }
    }
    builder->append(name, -1);
}

void CreateLayoutItemUniqueNameByPath(sead::StringBuilderBase<char>* builder, const char* path,
                                      const LayoutEx* layout) {
    builder->clear();
    if (path[0] == '\0')
        return;

    if (path[0] == '/') {
        builder->copy(path + 1, -1);
        builder->replaceChar('/', '-');
        return;
    }

    const sead::SafeString path_string = path;
    sead::FixedSafeString<64> name;
    auto it = path_string.tokenBegin("/");
    const auto end = path_string.tokenEnd("/");
    it.getAndForward(&name);
    CreateLayoutItemUniqueName(builder, name.cstr(), layout);
    while (end != it) {
        it.getAndForward(&name);
        builder->append("-", -1);
        builder->append(name.cstr(), -1);
    }
}

void ProcessMessageAppTag(const MessageString& message,
                          sead::IDelegate1<const sead::MessageSet<char16>::TagInfo*>* callback) {
    const char16* text = message.getText();
    if (!text)
        return;

    const s32 length = message.getLength();
    for (s32 i = 0; i < length;) {
        const char16* next = text + i;
        if (!IsMessageTag(*next)) {
            ++i;
            continue;
        }

        const auto* tag = GetMessageTag(&next, next);
        if (tag->group > MessageTagGroup_Eui)
            callback->invoke(tag);
        i = CalcTextLength(text, next);
    }
}

void SetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout) {
    AdjustPaneSizeToTextSize(pane, layout);
    CenteringPanePair(pane);
    ApplyDynamicCaptureUse(pane, layout);
}

sead::Heap* GetNwAllocatorHeap() {
    return static_cast<sead::Heap*>(nn::ui2d::GetAllocatorUserData());
}

void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map) {
    const auto* src = tex_map.pTextureInfo;
    info->ResetTextureDescriptorSlot();
    info->GetTextureDescriptorSlot() = src->GetTextureDescriptorSlot();
}

}  // namespace eui
