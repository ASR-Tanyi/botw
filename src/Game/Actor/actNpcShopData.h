#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class Shop;
}

namespace uking::act {

/// Items that can be bought from an NPC.
// TODO: incomplete
class NpcShopData {
public:
    struct Item {
        sead::FixedSafeString<32> name;
        s32 _38 = -1;
        s32 stock_num = 0;
        void* _40 = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(Item, 0x48);

    virtual ~NpcShopData() = default;

    bool initFromBshopMaybe(const ksys::res::Shop* shop, sead::Heap* heap);
    void freeItemBuffer();

    bool giveItem(const ksys::res::Shop* shop, const sead::SafeString& actor_name,
                  const sead::SafeString& table_name, bool is_collected_item);
    bool loadMakeItemNamesFromShopTable(const ksys::res::Shop* shop,
                                        const sead::SafeString& table_name);
    void saveStockToGameData(const sead::SafeString& actor_name);
    bool isAllSoldOut() const;

private:
    sead::Buffer<Item> mItems;
    s32 mNumItems = 0;
};
KSYS_CHECK_SIZE_NX150(NpcShopData, 0x20);

}  // namespace uking::act
