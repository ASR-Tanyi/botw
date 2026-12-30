#include "eui/euiEffectLinkUser.h"
#include <heap/seadHeap.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_Parts.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadSafeString.h>
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"
#include "eui/euiScreenMgr.h"

namespace eui {

EffectLinkUser::BoneCollector::BoneCollector(LayoutEx* layout, sead::Heap* heap,
                                             sead::Buffer<Bone>* bones)
    : num_bones(0), heap(heap), bones(bones) {
    layouts[0] = layout;
}

s32 EffectLinkUser::collectBones(nn::ui2d::Pane* pane, s32 depth, BoneCollector* collector) {
    s32 num_slots = 0;

    if (const auto* data = pane->FindExtUserDataByName("EffectLinkOn")) {
        auto* bone = collector->bones->get(collector->num_bones);
        bone->pane = pane;
        bone->layout = collector->layouts[depth];

        if (depth == 0) {
            bone->name = pane->GetName();
        } else {
            const auto& layouts = collector->layouts;
            sead::FixedSafeString<128> parts_name;
            switch (depth) {
            case 1:
                parts_name = layouts(1)->GetRootPane()->GetName();
                break;
            case 2:
                parts_name.format("%s/%s", layouts(1)->GetRootPane()->GetName(),
                                  layouts(2)->GetRootPane()->GetName());
                break;
            case 3:
                parts_name.format("%s/%s/%s", layouts(1)->GetRootPane()->GetName(),
                                  layouts(2)->GetRootPane()->GetName(),
                                  layouts(3)->GetRootPane()->GetName());
                break;
            case 4:
                parts_name.format("%s/%s/%s/%s", layouts(1)->GetRootPane()->GetName(),
                                  layouts(2)->GetRootPane()->GetName(),
                                  layouts(3)->GetRootPane()->GetName(),
                                  layouts(4)->GetRootPane()->GetName());
                break;
            default:
                break;
            }

            sead::FixedSafeString<128> name;
            name.format("%s/%s", parts_name.cstr(), pane->GetName());

            const u32 size = name.calcLength() + 1u;
            sead::BufferedSafeString bone_name(
                static_cast<char*>(collector->heap->tryAlloc(size, 8)), size);
            bone_name.copy(name);
            bone->name = bone_name.cstr();
        }
        ++collector->num_bones;

        num_slots = 1;
        for (const char* c = data->GetString(); *c; ++c) {
            if (*c == ',')
                ++num_slots;
        }
    }

    if (auto* parts = nn::ui2d::DynamicCast<nn::ui2d::Parts*>(pane)) {
        ++depth;
        if (u32(depth) >= u32(collector->layouts.size()))
            return num_slots;
        collector->layouts(depth) = static_cast<LayoutEx*>(parts->GetLayout());
    }

    for (auto& child : pane->GetChildList())
        num_slots += collectBones(&child, depth, collector);
    return num_slots;
}

static bool isAnimatorRegistered(const EffectLinkUser::ActionSlot* slot, u32 num_slots,
                                 const Animator* animator) {
    for (u32 i = 0; i < num_slots; ++i, ++slot) {
        if (slot->animator == animator)
            return true;
    }
    return false;
}

u32 EffectLinkUser::setupActionSlots(sead::Buffer<ActionSlot>* slots,
                                     const sead::Buffer<Bone>& bones, sead::Heap* heap) {
    u32 num_slots = 0;

    for (const auto& bone : bones) {
        const auto* data = bone.pane->FindExtUserDataByName("EffectLinkOn");
        if (!data)
            continue;

        const sead::SafeString tag_names = data->GetString();
        auto it = tag_names.tokenBegin(",");
        const auto end = tag_names.tokenEnd(",");
        while (end != it) {
            sead::FixedSafeString<64> tag_name;
            const s32 tag_name_length = it.getAndForward(&tag_name);
            if (tag_name_length < 1)
                continue;

            auto* animator = bone.layout->findAnimator(tag_name.cstr());
            if (!animator)
                continue;

            if (isAnimatorRegistered(slots->getBufferPtr(), num_slots, animator))
                continue;

            auto* slot = slots->get(num_slots);
            slot->animator = animator;
            if (!bone.layout->getParentLayout()) {
                const s32 size = tag_name_length + 1;
                sead::BufferedSafeString name(static_cast<char*>(heap->tryAlloc(size, 8)), size);
                name.copy(tag_name);
                slot->name = name.cstr();
            } else {
                // Replace the name of the pane with the name of the animation.
                const s32 prefix_length = sead::SafeString(bone.name).calcLength() -
                                          sead::SafeString(bone.pane->GetName()).calcLength();
                const s32 size = prefix_length + tag_name_length + 1;
                sead::BufferedSafeString name(static_cast<char*>(heap->tryAlloc(size, 8)), size);
                name.copy(bone.name, prefix_length);
                name.append(tag_name, tag_name_length);
                slot->name = name.cstr();
            }
            ++num_slots;
        }
    }

    return num_slots;
}

u8 EffectLinkUser::getDefaultGroup(const LayoutEx* layout) {
    const auto* screen = layout->getScreen();
    const auto* screen_mgr = screen->getScreenMgr();
    return screen_mgr->getEffectGroupBase() + screen->getDrawUnitId();
}

}  // namespace eui
