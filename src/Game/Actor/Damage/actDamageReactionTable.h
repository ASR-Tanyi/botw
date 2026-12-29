#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Contains the actor-specific damage reactions of DamageParam/DamageReactionTable.bxml.
class DamageReactionTable {
public:
    struct Item {
        /// The hash of the name of the damage reaction.
        u32 mNameHash;
        /// Flags for every type. See DamageManagerBase::getDamageFromTypeIndex.
        sead::SafeArray<u8, 3> mCanTakeDamageFromType{};
    };

    DamageReactionTable();
    ~DamageReactionTable();

    bool load(sead::Heap* heap);
    void freeBuffer();
    void nullsub1();
    bool isReady() const;
    void nullsub2();

    /// @return the index of the item or -1
    s32 findItem(const sead::SafeString& name) const;

    sead::Buffer<Item>& getItems() { return mItems; }
    const sead::Buffer<Item>& getItems() const { return mItems; }

private:
    ksys::res::Handle mResHandle;
    sead::Buffer<Item> mItems;
};
KSYS_CHECK_SIZE_NX150(DamageReactionTable, 0x60);

}  // namespace uking::act
