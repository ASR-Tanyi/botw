#include "eui/euiLayoutEx.h"
#include <container/seadSafeArray.h>
#include <devenv/seadEnvUtil.h>
#include <heap/seadFrameHeap.h>
#include <nn/font/font_ScalableFont.h>
#include <nn/ui2d/ui2d_AnimResource.h>
#include <nn/ui2d/ui2d_DrawInfo.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_Group.h>
#include <nn/ui2d/ui2d_Material.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadStringBuilder.h>
#include "eui/euiAlignPane.h"
#include "eui/euiAnimator.h"
#include "eui/euiAnimatorSet.h"
#include "eui/euiArcResourceMgr.h"
#include "eui/euiBoundingEx.h"
#include "eui/euiCapturePane.h"
#include "eui/euiDynamicCapturePane.h"
#include "eui/euiDynamicCaptureUsePictureEx.h"
#include "eui/euiDynamicCaptureUseWindowEx.h"
#include "eui/euiFontMgr.h"
#include "eui/euiMassDrawPane.h"
#include "eui/euiMessageString.h"
#include "eui/euiMultiArcResourceAccessor.h"
#include "eui/euiMultiFilterPictureEx.h"
#include "eui/euiMultiFilterWindowEx.h"
#include "eui/euiPartsEx.h"
#include "eui/euiPictureEx.h"
#include "eui/euiRootPane.h"
#include "eui/euiScalableFontTextBoxEx.h"
#include "eui/euiScissorPane.h"
#include "eui/euiScreen.h"
#include "eui/euiTagProcessor.h"
#include "eui/euiTextBoxEx.h"
#include "eui/euiTextSearcher.h"
#include "eui/euiUtil.h"
#include "eui/euiWindowEx.h"

namespace nn::ui2d {

struct ResFontList {
    const char* GetFontName(u16 idx) const {
        return nameOffsets[idx] + reinterpret_cast<const char*>(nameOffsets);
    }

    u8 _0[0xc];
    u32 nameOffsets[1];
};

struct BuildResSet {
    const void* pTextureList;
    const ResFontList* pFontList;
};

struct ResTextBox {
    u8 _0[0x5a];
    u16 fontIdx;
};

}  // namespace nn::ui2d

namespace eui {

namespace {

constexpr s32 cMaxMaterialNum = 9;

LayoutEx* getPartsLayout(const nn::ui2d::Parts& parts) {
    return static_cast<LayoutEx*>(parts.GetLayout());
}

// TODO: remove this when sead::FrameHeap has these functions.
class FrameHeapAccessor : public sead::FrameHeap {
public:
    static const State& getState(const sead::FrameHeap& heap) {
        return heap.*(&FrameHeapAccessor::mState);
    }
    static HeapDirection getDirection(const sead::FrameHeap& heap) {
        return heap.*(&FrameHeapAccessor::mDirection);
    }
};

}  // namespace

LayoutEx::LayoutEx(Screen* screen) : mScreen(screen) {}

LayoutEx::LayoutEx(const LayoutEx& other, const char* name, LayoutEx* parent)
    : mScreen(other.mScreen), mParentLayout(parent ? parent : other.mParentLayout),
      mFlags(other.mFlags) {
    m_LayoutSize = other.m_LayoutSize;
    m_pName = other.m_pName;
    m_pResourceAccessor = other.m_pResourceAccessor;

    m_pRootPane = ClonePaneTree(other.m_pRootPane, this, true);
    if (name)
        m_pRootPane->SetName(name);

    m_pGroupContainer = AllocateAndConstruct<nn::ui2d::GroupContainer>();
    for (const auto& group : other.m_pGroupContainer->GetGroupList())
        m_pGroupContainer->AppendGroup(CloneGroup(group, m_pRootPane));

    if (mParentLayout) {
        if (auto* parts = nn::ui2d::DynamicCast<PartsEx*>(m_pRootPane))
            mParentLayout->m_PartsPaneList.push_back(*parts);
    }

    doInitializeDefalutAnimator_();
}

Animator* LayoutEx::createAnimatorAuto(const char* tag_name, bool enabled) {
    return tryCreateAnimatorAuto(tag_name, enabled);
}

Animator* LayoutEx::tryCreateAnimatorAuto(const char* tag_name, bool enabled) {
    const void* data = GetAnimResourceData(tag_name);
    if (!data)
        return nullptr;

    const nn::ui2d::AnimResource resource(data);
    if (resource.GetGroupCount() == 0)
        return nullptr;

    auto* animator = CreateAnimTransform<Animator>(GetGfxDevice(), resource);
    animator->SetupWithGroupAll(resource, this, GetGroupContainer(), enabled);
    return animator;
}

AnimatorSet* LayoutEx::createAnimatorSet(const char* const* tag_names, u32 num, bool enabled) {
    void* memory = AllocateMemory(sizeof(AnimatorSet) + sizeof(Animator*) * num);
    auto* set = memory ? new (memory) AnimatorSet : nullptr;
    if (!set)
        return nullptr;

    set->setBuffer(num, reinterpret_cast<Animator**>(set + 1));
    for (u32 i = 0; i < num; ++i) {
        if (tag_names[i] && tag_names[i][0] != '\0')
            set->setAnimator(i, tryCreateAnimatorAuto(tag_names[i], i == 0 && enabled));
    }
    return set;
}

const void* LayoutEx::GetAnimResourceData(const char* tag_name) {
    if (auto* accessor = nn::ui2d::DynamicCast<MultiArcResourceAccessor*>(GetResourceAccessor())) {
        return accessor->findAnimationResource(GetName(), tag_name, nullptr);
    }
    return Layout::GetAnimResourceData(tag_name);
}

Animator* LayoutEx::createAnimatorWithGroup(const char* tag_name, nn::ui2d::Group* group,
                                            bool enabled) {
    const nn::ui2d::AnimResource resource(GetAnimResourceData(tag_name));
    auto* animator = CreateAnimTransform<Animator>(GetGfxDevice(), resource);
    animator->SetupWithGroup(resource, this, group, enabled);
    return animator;
}

Animator* LayoutEx::createUnbindedAnimator(const char* tag_name, bool enabled) {
    const nn::ui2d::AnimResource resource(GetAnimResourceData(tag_name));
    auto* animator = CreateAnimTransform<Animator>(GetGfxDevice(), resource);
    animator->SetupBasic(resource, this, enabled);
    return animator;
}

Animator* LayoutEx::createUnbindedAnimatorWithAnimNumMultiple(const char* tag_name, s32 num,
                                                              bool enabled) {
    const nn::ui2d::AnimResource resource(GetAnimResourceData(tag_name));
    const nn::ui2d::ResAnimationBlock* block = resource.GetResourceBlock();
    if (!block)
        return nullptr;

    auto* animator = AllocateAndConstruct<Animator>();
    if (animator) {
        m_AnimTransformList.push_back(*animator);
        animator->SetResource(GetGfxDevice(), GetResourceAccessor(), block,
                              resource.GetResourceBlock()->animContNum * num);
    }
    animator->SetupBasic(resource, this, enabled);
    return animator;
}

Animator* LayoutEx::tryCreateAnimatorAutoWithWarning(const char* tag_name, bool enabled) {
    return tryCreateAnimatorAuto(tag_name, enabled);
}

s32 LayoutEx::setMessageStringForEachId(const char* id, const MessageString& message,
                                        bool adjust_pane_size, void* user_data) {
    const s32 num =
        setMessageStringForEachIdRecursive_(GetRootPane(), id, message, nullptr, -1, user_data);
    if (num != 0 && adjust_pane_size && mFlags.isOn(Flag_AdjustPaneSizeToText))
        adjustPaneSizeToTextSizeRecursive_(GetRootPane());
    return num;
}

s32 LayoutEx::setMessageStringForEachIdRecursive_(nn::ui2d::Pane* pane, const char* id,
                                                  const MessageString& message, bool* has_page,
                                                  s32 page, void* user_data) {
    s32 num = 0;

    if (auto* text_box = nn::ui2d::DynamicCast<TextBoxEx*>(pane)) {
        const char* text_id = text_box->GetTextId();
        if (text_id && text_id[0] == '@' && IsEqualName(id, text_id + 1, 24)) {
            if (page < 0)
                text_box->setMessageString(message, user_data);
            else
                text_box->setMessageStringWithPage(message, has_page, page, true, user_data);

            if (mScreen && mScreen->mFlags.isOn(Screen::Flag_HasAlignPane)) {
                for (auto* parent = pane->GetParent(); parent; parent = parent->GetParent()) {
                    if (auto* align_pane = nn::ui2d::DynamicCast<AlignPane*>(parent)) {
                        align_pane->requestAlign();
                        break;
                    }
                }
            }
            num = 1;
        }
    }

    for (auto& child : pane->GetChildList()) {
        if (nn::ui2d::DynamicCast<nn::ui2d::Parts*>(&child))
            continue;
        num += setMessageStringForEachIdRecursive_(&child, id, message, has_page, page, user_data);
    }

    return num;
}

void LayoutEx::adjustPaneSizeToTextSizeRecursive_(nn::ui2d::Pane* pane) {
    AdjustPaneSizeToTextSize(pane, this);

    for (auto& child : pane->GetChildList()) {
        if (!nn::ui2d::DynamicCast<nn::ui2d::Parts*>(&child))
            adjustPaneSizeToTextSizeRecursive_(&child);
    }
}

s32 LayoutEx::setMessageStringForEachIdWithPage(const char* id, const MessageString& message,
                                                bool* has_page, u32 page, bool adjust_pane_size,
                                                void* user_data) {
    const s32 num =
        setMessageStringForEachIdRecursive_(GetRootPane(), id, message, has_page, page, user_data);
    if (num != 0 && adjust_pane_size && mFlags.isOn(Flag_AdjustPaneSizeToText))
        adjustPaneSizeToTextSizeRecursive_(GetRootPane());
    return num;
}

LayoutEx* LayoutEx::findPartsLayout(const char* name) {
    auto* parts = FindPartsPaneByName(name);
    if (!parts)
        return nullptr;
    return getPartsLayout(*parts);
}

Animator* LayoutEx::findAnimator(const char* tag_name) {
    for (auto& anim : m_AnimTransformList) {
        auto* animator = nn::ui2d::DynamicCast<Animator*>(&anim);
        if (animator && IsEqualName(animator->GetTagName(), tag_name))
            return animator;
    }
    return nullptr;
}

inline void LayoutEx::invokeSoundLink2AnimEvent_(const char* suffix) {
    if (!mScreen || !mScreen->mSLinkUser)
        return;

    // Only the parts layouts that are directly below the main layout play sounds.
    if (!mParentLayout || mParentLayout->GetRootPane()->GetParent())
        return;

    const char* pane_name = GetRootPane()->GetName();
    sead::FixedStringBuilder<64> name;
    name.copy(pane_name);
    name.append(suffix, -1);
    const char* event_name = name.cstr();
    mScreen->invokeSoundLink2Event_(event_name);
}

void LayoutEx::startAnimOpenImpl_(bool parts, OpenAnim anim, bool a3) {
    // Whether the layout was closed by playing the open animation backwards.
    const bool is_reverse = mOpenAnimator && !mCloseAnimator && mOpenAnimator->GetSpeed() < 0.0f;

    if (parts || a3) {
        if (mOpenAnimator) {
            if (mCloseAnimator)
                mCloseAnimator->Disable();

            switch (anim) {
            case OpenAnim_Skip:
                mOpenAnimator->StopAtMax();
                mAnimState = AnimState_Opened;
                break;
            case OpenAnim_2:
                mOpenAnimator->StopAtMin();
                mAnimState = AnimState_Closed;
                break;
            default:
                if (is_reverse)
                    mOpenAnimator->PlayFromCurrent(Animator::PlayType_OneShot, 1.0f);
                else
                    mOpenAnimator->PlayAuto(1.0f);
                invokeSoundLink2AnimEvent_("_open");
                mAnimState = AnimState_Opening;
                break;
            }
        } else if (mCloseAnimator) {
            mCloseAnimator->StopAtMin();
        }
    }

    if (mLoopAnimator && !is_reverse && (!mOpenAnimator || a3 || parts)) {
        if (mFlags.isOn(Flag_LoopRandom))
            mLoopAnimator->PlayRandom(Animator::PlayType_Loop, 1.0f);
        else
            mLoopAnimator->PlayAuto(1.0f);
    }

    for (auto& pane : m_PartsPaneList)
        getPartsLayout(pane)->startAnimOpenImpl_(parts, anim, false);
}

void LayoutEx::startAnimCloseImpl_(bool parts, bool skip) {
    if (mCloseAnimator) {
        if (mOpenAnimator)
            mOpenAnimator->Disable();

        if (skip) {
            mCloseAnimator->StopAtMax();
            mAnimState = AnimState_Closed;
        } else {
            mCloseAnimator->PlayAuto(1.0f);
            invokeSoundLink2AnimEvent_("_close");
            mAnimState = AnimState_Closing;
        }
    } else if (mOpenAnimator) {
        if (skip) {
            mOpenAnimator->StopAtMin();
            mAnimState = AnimState_Closed;
        } else {
            if (mOpenAnimator->GetSpeed() > 0.0f)
                mOpenAnimator->PlayFromCurrent(Animator::PlayType_OneShot, -1.0f);
            else
                mOpenAnimator->PlayAuto(-1.0f);
            invokeSoundLink2AnimEvent_("_close");
            mAnimState = AnimState_Closing;
        }
    } else {
        disableLoopAnimator_(isPartsLayout() && !parts);
    }

    if (parts) {
        for (auto& pane : m_PartsPaneList)
            getPartsLayout(pane)->startAnimCloseImpl_(true, skip);
    }
}

void LayoutEx::disableLoopAnimator_(bool parts) {
    if (mLoopAnimator)
        mLoopAnimator->Disable();

    if (parts) {
        for (auto& pane : m_PartsPaneList)
            getPartsLayout(pane)->disableLoopAnimator_(true);
    }
}

bool LayoutEx::isAnimOpenEnd(bool parts) const {
    if (mOpenAnimator && !mOpenAnimator->IsFrameMax())
        return false;

    if (parts) {
        for (const auto& pane : m_PartsPaneList) {
            if (!getPartsLayout(pane)->isAnimOpenEnd(true))
                return false;
        }
    }
    return true;
}

// NON_MATCHING: an extra block for returning true
bool LayoutEx::isAnimCloseEnd(bool parts) const {
    if (mCloseAnimator) {
        if (mCloseAnimator->GetFrame() != mCloseAnimator->GetFrameMax())
            return false;
        if (mCloseAnimator->IsEnabled())
            return false;
    } else if (mOpenAnimator) {
        if (mOpenAnimator->GetFrame() != 0.0f)
            return false;
        if (mOpenAnimator->IsEnabled())
            return false;
    }

    if (parts) {
        for (const auto& pane : m_PartsPaneList) {
            if (!getPartsLayout(pane)->isAnimCloseEnd(true))
                return false;
        }
    }
    return true;
}

void LayoutEx::setDrawTargetAnim(DrawTarget target) {
    if (mDrawTargetAnimator)
        mDrawTargetAnimator->Stop(s32(target));

    for (auto& pane : m_PartsPaneList)
        getPartsLayout(pane)->setDrawTargetAnim(target);
}

void LayoutEx::animatorDisableCallback(Animator* animator) {
    if ((mCloseAnimator == animator && animator->IsFrameMax()) ||
        (mOpenAnimator == animator && animator->IsFrameMin())) {
        if (mAnimState != AnimState_Closed) {
            if (mAnimState != AnimState_Closing)
                return;
            mAnimState = AnimState_Closed;
        }
        disableLoopAnimator_(isPartsLayout());
    } else if (mOpenAnimator == animator && animator->IsFrameMax()) {
        if (mAnimState == AnimState_Opening)
            mAnimState = AnimState_Opened;
    }
}

void LayoutEx::CalculateImpl(nn::ui2d::DrawInfo& draw_info, bool force_dirty) {
    if (!GetRootPane())
        return;

    nn::ui2d::Pane::CalculateContext context;
    context.Set(draw_info, this);
    draw_info.SetLayout(this);
    GetRootPane()->Calculate(draw_info, context, force_dirty);
    draw_info.SetLayout(nullptr);
}

bool LayoutEx::BuildImpl(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                         const void* resource, nn::ui2d::ResourceAccessor* accessor,
                         const nn::ui2d::BuildArgSet& arg, const PartsBuildDataSet* parts_data) {
    const bool result = Layout::BuildImpl(info, device, resource, accessor, arg, parts_data);
    if (result)
        doInitializeDefalutAnimator_();
    return result;
}

// NON_MATCHING: sead::EnvUtil::getRegionLanguageFromString should be used for the language
nn::ui2d::Pane* LayoutEx::BuildPaneObj(nn::ui2d::BuildResultInformation* info,
                                       nn::gfx::Device* device, u32 kind, const void* block,
                                       const void* override_block,
                                       const nn::ui2d::BuildArgSet& arg) {
    // A pane can replace another pane if the region matches.
    const auto* replace_data =
        FindExtUserDataFromList(arg.pExtUserDataList, "LocalizeReplaceTarget");
    s32 material_num = 0;
    sead::SafeArray<const char*, cMaxMaterialNum> material_names;

    if (replace_data) {
        sead::RegionID region = 0;
        sead::RegionLanguageID region_language = 0;
        if (region.fromText(replace_data->GetString())) {
            if (region != sead::EnvUtil::getRegion())
                return nullptr;
        } else if (region_language.fromText(replace_data->GetString())) {
            if (region_language != sead::EnvUtil::getRegionLanguage())
                return nullptr;
        } else {
            return nullptr;
        }

        replace_data = FindExtUserDataFromList(arg.pExtUserDataList, "LocalizeReplaceOn");
        if (arg.pParentPane) {
            auto* original = arg.pParentPane->FindPaneByName(replace_data->GetString(), true);
            if (original) {
                const bool has_materials = nn::font::IsDerivedFrom<PictureEx>(original) ||
                                           nn::font::IsDerivedFrom<WindowEx>(original);
                material_num = original->GetMaterialCount();
                for (s32 i = 0; i < material_num; ++i)
                    material_names[i] = original->GetMaterial(i)->GetName();

                original->Finalize(device);
                arg.pParentPane->RemoveChild(original);
                delete original;

                auto* heap = sead::DynamicCast<sead::FrameHeap>(GetNwAllocatorHeap());
                const bool is_viewer = mScreen && mScreen->getViewerType() != 0;
                if (!has_materials && heap && !is_viewer) {
                    // Reuse the memory of the original pane.
                    auto state = FrameHeapAccessor::getState(*heap);
                    if (FrameHeapAccessor::getDirection(*heap) ==
                        sead::Heap::cHeapDirection_Forward)
                        state.mHeadPtr = original;
                    else
                        state.mTailPtr = original;
                    heap->restoreState(state);
                }
            }
        }
    }

    auto* pane = buildPaneObjImpl_(info, kind, block, override_block, arg);
    if (replace_data) {
        pane->SetName(replace_data->GetString());
        for (s32 i = 0; i < material_num; ++i)
            pane->GetMaterial(i)->SetName(material_names[i]);
    }

    afterBuildPane_(pane, arg);
    if (mScreen)
        mScreen->afterBuildPane(pane, this, arg);
    return pane;
}

nn::ui2d::Pane* LayoutEx::buildPaneObjImpl_(nn::ui2d::BuildResultInformation* info, u32 kind,
                                            const void* block, const void* override_block,
                                            const nn::ui2d::BuildArgSet& arg) {
    const auto has_user_data = [&arg](const char* name) {
        return FindExtUserDataFromList(arg.pExtUserDataList, name) != nullptr;
    };

    switch (kind) {
    case '1nap': {
        const auto* res = static_cast<const nn::ui2d::ResPane*>(block);
        if (has_user_data("CaptureOn"))
            return AllocateAndConstructAligned<CapturePane>(res, arg);
        if (has_user_data("DynamicCaptureOn"))
            return AllocateAndConstructAligned<DynamicCapturePane>(res, arg);
        if (has_user_data("ScissorOn"))
            return AllocateAndConstructAligned<ScissorPane>(res, arg);
        if (has_user_data("AlignOn"))
            return AllocateAndConstructAligned<AlignPane>(res, arg);
        if (arg.pParentPane)
            return AllocateAndConstructAligned<nn::ui2d::Pane>(res, arg);
        return AllocateAndConstructAligned<RootPane>(res, arg);
    }

    case '1cip': {
        const auto* res = static_cast<const nn::ui2d::ResPicture*>(block);
        const auto* override_res = static_cast<const nn::ui2d::ResPicture*>(override_block);
        if (has_user_data("FrameBufferUse"))
            return AllocateAndConstructAligned<MultiFilterPictureEx>(res, override_res, arg);
        if (has_user_data("DynamicCaptureUseName"))
            return AllocateAndConstructAligned<DynamicCaptureUsePictureEx>(res, override_res, arg);
        if (has_user_data("MassDrawOn"))
            return AllocateAndConstructAligned<MassDrawPane>(res, override_res, arg);
        return AllocateAndConstructAligned<PictureEx>(res, override_res, arg);
    }

    case '1txt': {
        const auto* res = static_cast<const nn::ui2d::ResTextBox*>(block);
        const auto* override_res = static_cast<const nn::ui2d::ResTextBox*>(override_block);
        nn::ui2d::TextBox::InitializeStringParam param;
        TextBoxEx* text_box;
        if (isScalableFontTextBox_(res, override_res, arg)) {
            text_box =
                AllocateAndConstructAligned<ScalableFontTextBoxEx>(res, override_res, arg, &param);
        } else {
            text_box = AllocateAndConstructAligned<TextBoxEx>(res, override_res, arg, &param);
        }

        if (mScreen)
            mScreen->beforeInitializeTextBox(text_box, this, arg);
        text_box->InitializeString(info, GetGfxDevice(), arg, param);
        return text_box;
    }

    case '1dnw': {
        const auto* res = static_cast<const nn::ui2d::ResWindow*>(block);
        const auto* override_res = static_cast<const nn::ui2d::ResWindow*>(override_block);
        if (has_user_data("FrameBufferUse"))
            return AllocateAndConstructAligned<MultiFilterWindowEx>(res, override_res, arg);
        if (has_user_data("DynamicCaptureUseName"))
            return AllocateAndConstructAligned<DynamicCaptureUseWindowEx>(res, override_res, arg);
        return AllocateAndConstructAligned<WindowEx>(res, override_res, arg);
    }

    case '1dnb':
        return AllocateAndConstructAligned<BoundingEx>(
            static_cast<const nn::ui2d::ResBounding*>(block),
            static_cast<const nn::ui2d::ResBounding*>(override_block), arg);

    case '1trp':
        return AllocateAndConstructAligned<PartsEx>(
            static_cast<const nn::ui2d::ResParts*>(block),
            static_cast<const nn::ui2d::ResParts*>(override_block), arg);

    default:
        return nullptr;
    }
}

// NON_MATCHING: regalloc (operands of an addition are swapped)
bool LayoutEx::isScalableFontTextBox_(const nn::ui2d::ResTextBox* block,
                                      const nn::ui2d::ResTextBox* override_block,
                                      const nn::ui2d::BuildArgSet& arg) {
    const auto* text_searcher = static_cast<const TextSearcher*>(arg.pTextSearcher);
    if (!text_searcher->getTagProcessor()->getFontMgr()->getScalableFontMgr())
        return false;

    const nn::ui2d::BuildResSet* res_set;
    if (override_block) {
        if (arg.overrideUsageFlag & 1) {
            res_set = arg.pCurrentBuildResSet;
        } else {
            block = override_block;
            res_set = arg.pOverrideBuildResSet;
        }
    } else {
        res_set = arg.pCurrentBuildResSet;
    }

    const char* font_name = res_set->pFontList->GetFontName(block->fontIdx);
    const auto* font = GetResourceAccessor()->AcquireFont(GetGfxDevice(), font_name);
    if (!font)
        return false;
    return nn::font::IsDerivedFrom<nn::font::ScalableFont>(font);
}

void LayoutEx::afterBuildPane_(nn::ui2d::Pane* pane, const nn::ui2d::BuildArgSet& arg) {}

nn::ui2d::Layout* LayoutEx::BuildPartsLayout(nn::ui2d::BuildResultInformation* info,
                                             nn::gfx::Device* device, const char* name,
                                             const PartsBuildDataSet& parts_data,
                                             const nn::ui2d::BuildArgSet& arg) {
    auto* layout = static_cast<LayoutEx*>(arg.pLayout);
    if (layout->mScreen) {
        name = layout->mScreen->replacePartsLayoutName(
            name, static_cast<PartsEx*>(parts_data.pPartsPane), layout);
    }

    attachPartsLayoutArchive_(name);
    const void* resource = GetLayoutResourceData(name);
    auto* parts_layout = doCreatePartsLayout_(name, parts_data, arg);
    parts_layout->mParentLayout = this;
    parts_layout->BuildImpl(info, device, resource, GetResourceAccessor(), arg, &parts_data);
    return parts_layout;
}

LayoutEx* LayoutEx::doCreatePartsLayout_(const char* name, const PartsBuildDataSet& parts_data,
                                         const nn::ui2d::BuildArgSet& arg) {
    auto* screen = mScreen;
    return AllocateAndConstruct<LayoutEx>(screen);
}

bool LayoutEx::attachPartsLayoutArchive_(const sead::SafeString& name) {
    auto* accessor = nn::ui2d::DynamicCast<MultiArcResourceAccessor*>(GetResourceAccessor());
    if (!accessor)
        return true;

    auto* archive = accessor->getArcResourceMgr()->findArcResource(name);
    if (!archive)
        return false;

    if (!accessor->isArchiveAttached(archive->getData()))
        accessor->attachArchive(archive->getData(), archive->getTextureFile());
    return true;
}

void LayoutEx::doInitializeDefalutAnimator_() {
    if (GetAnimResourceData("In")) {
        mOpenAnimator = tryCreateAnimatorAuto("In", mScreen != nullptr);
        if (mOpenAnimator) {
            mOpenAnimator->SetSoundLink(false);
            mAnimState = AnimState_Closed;
        }
    }

    if (GetAnimResourceData("Out")) {
        mCloseAnimator = tryCreateAnimatorAuto("Out", false);
        if (mCloseAnimator)
            mCloseAnimator->SetSoundLink(false);
    }

    if (GetAnimResourceData("LoopRandom")) {
        mLoopAnimator = tryCreateAnimatorAuto("LoopRandom", false);
        mFlags.set(Flag_LoopRandom);
    } else if (GetAnimResourceData("Loop")) {
        mLoopAnimator = tryCreateAnimatorAuto("Loop", false);
    }
    if (mLoopAnimator)
        mLoopAnimator->SetSoundLink(false);

    if (GetAnimResourceData("TvDrc")) {
        mDrawTargetAnimator = tryCreateAnimatorAuto("TvDrc", false);
        if (mDrawTargetAnimator) {
            mDrawTargetAnimator->SetSoundLink(false);
            mDrawTargetAnimator->Stop(mScreen ? f32(s32(mScreen->getDrawTarget())) : 0.0f);
        }
    }

    if (GetAnimResourceData("RegionType")) {
        auto* animator = tryCreateAnimatorAuto("RegionType", false);
        if (animator) {
            animator->SetSoundLink(false);
            if (mScreen) {
                animator->Stop(s32(sead::EnvUtil::getRegion().value()));
                animator->Animate();
            }
        }
    } else if (GetAnimResourceData("RegionLanguageType")) {
        auto* animator = tryCreateAnimatorAuto("RegionLanguageType", false);
        if (animator) {
            animator->SetSoundLink(false);
            if (mScreen) {
                animator->Stop(s32(sead::EnvUtil::getRegionLanguage().value()));
                animator->Animate();
            }
        }
    }
}

}  // namespace eui
