#include "Game/Actor/Damage/actDamageReactionTable.h"
#include <resource/seadResource.h>
#include <utility/aglParameter.h>
#include <utility/aglResParameter.h>
#include "KingSystem/Resource/resLoadRequest.h"

namespace uking::act {

static const char* const sTypeNames[] = {"Edge", "Blunt", "Arrow"};
static const char* const sFlagNames[] = {
    "Damage", "Effect", "Vibrate", "SoundEffect", "EquipDamage", "InvincibleDodge",
};

/// @return a null object if the list does not contain the object.
static agl::utl::ResParameterObj findObj(const agl::utl::ResParameterList& list,
                                         const sead::SafeString& name) {
    const s32 idx = list.searchObjIndex(agl::utl::ParameterBase::calcHash(name));
    if (idx == -1)
        return {nullptr};
    return list.getResParameterObj(idx);
}

DamageReactionTable::DamageReactionTable() = default;

DamageReactionTable::~DamageReactionTable() = default;

bool DamageReactionTable::load(sead::Heap* heap) {
    ksys::res::Handle handle;
    ksys::res::LoadRequest request;
    request.mRequester = "DamageInfoMgr";
    request._22 = false;
    sead::FixedSafeString<128> path;
    path.format("DamageParam/DamageReactionTable.bxml");

    auto* resource = sead::DynamicCast<sead::DirectResource>(handle.load(path, &request));
    if (!resource)
        return false;

    const agl::utl::ResParameterArchive archive{resource->getRawData()};
    const auto root = archive.getRootList();
    if (root.getResParameterListNum() == 0)
        return true;

    mItems.tryAllocBuffer(root.getResParameterListNum(), heap);
    for (auto it = root.listBegin(); it != root.listEnd(); ++it) {
        const auto list = it.getList();
        mItems[it.getIndex()].mNameHash = list.ptr()->getParameterListNameHash();
        for (s32 type = 0; type < 3; ++type) {
            const auto obj = findObj(list, sTypeNames[type]);
            for (const char* flag_name : sFlagNames) {
                const s32 idx = obj.searchIndex(agl::utl::ParameterBase::calcHash(flag_name));
                if (idx < 0)
                    continue;
                const bool value = *obj.getParameterData<u32>(idx) != 0;
                u8& flags = mItems[it.getIndex()].mCanTakeDamageFromType[type];
                if (value)
                    flags |= 1 << idx;
                else
                    flags &= ~(1 << idx);
            }
        }
    }
    return true;
}

void DamageReactionTable::freeBuffer() {
    mItems.freeBuffer();
}

void DamageReactionTable::nullsub1() {}

bool DamageReactionTable::isReady() const {
    return true;
}

void DamageReactionTable::nullsub2() {}

s32 DamageReactionTable::findItem(const sead::SafeString& name) const {
    const u32 hash = agl::utl::ParameterBase::calcHash(name);
    for (s32 i = 0; i < mItems.size(); ++i) {
        if (mItems[i].mNameHash == hash)
            return i;
    }
    return -1;
}

}  // namespace uking::act
