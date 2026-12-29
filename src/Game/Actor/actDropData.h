#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actIDropData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class IDamageManager;
}  // namespace ksys::act

namespace ksys::res {
class Drop;
}

namespace uking::act {

/// Information about the items that an actor drops when it dies.
class DropData : public ksys::act::IDropData {
    SEAD_RTTI_OVERRIDE(DropData, ksys::act::IDropData)
public:
    /// The suffix of the drop table names (e.g. Normal_Iced).
    enum class TableType {
        Normal = 0,
        Burnout = 1,
        Iced = 2,
        Electronic = 3,
        Boiled = 4,
        Happy = 5,
        Rain = 6,
    };
    static constexpr s32 NumTables = 7;

    struct Item {
        s16 num;
        u8 approach_type;
        u8 occurrence_speed_type;
        sead::SafeString name;
    };
    KSYS_CHECK_SIZE_NX150(Item, 0x18);
    static constexpr s32 NumItems = 16;

    static void destroy(DropData* data);

    void clearFlags() override { mFlags.makeAllZero(); }
    bool isHappy() const override { return mFlags.isOn(Flag_Happy); }
    bool isFlag1Set() const override { return mFlags.isOn(Flag_1); }
    bool m5() const override { return mFlags.isOn(Flag_80); }
    bool getDropVelocity(const sead::SafeString& item_name, sead::Vector3f* velocity,
                         f32* random) const override;
    bool getDropAngVelFromBomb(f32* ang_vel, f32* random) const override;
    bool preloadDropsMaybe(ksys::act::Actor* actor) override;
    void resetPreloadActorsMaybe(ksys::act::Actor* actor) override;
    void initFromActor(ksys::act::Actor* actor) override;
    /// Gets the items to drop. Happy items are dropped in addition to those of the other table.
    virtual void getTable(sead::Buffer<Item>* items, sead::Buffer<Item>* happy_items,
                          const sead::Vector3f& pos);
    virtual ~DropData() {}

    /// @param drop_actor  If not empty, this actor is dropped and the drop table is ignored.
    void init(ksys::act::Actor* actor, const sead::SafeString& drop_actor);
    void setFlagsFromDamage(ksys::act::IDamageManager* damage_mgr, bool x);

    void setFlag1(bool on) { changeFlag(Flag_1, on); }
    void setFlag4() { mFlags.set(Flag_Burnout); }

private:
    enum Flag {
        Flag_1 = 1 << 0,
        Flag_Happy = 1 << 1,
        Flag_Burnout = 1 << 2,
        Flag_Iced = 1 << 3,
        Flag_Electronic = 1 << 4,
        Flag_Bomb = 1 << 5,
        Flag_Boiled = 1 << 6,
        Flag_80 = 1 << 7,
        Flag_HasItems = 1 << 8,
        Flag_RupeeRabbit = 1 << 9,
    };

    void changeFlag(u16 flag, bool on) {
        mFlags = on ? mFlags.getDirect() | flag : mFlags.getDirect() & ~flag;
    }

    using Table = sead::SafeArray<Item, NumItems>;

    void initTable(const sead::SafeString& table_name, s32 type, const ksys::res::Drop* drop,
                   const sead::Vector3f& pos, ksys::act::Actor* actor,
                   const sead::SafeString& arrow_name);
    bool initActualTable(Table* table, const sead::SafeString& table_name,
                         const ksys::res::Drop* drop, const sead::Vector3f& pos);

    /* 0x0c */ sead::BitFlag16 mFlags;
    /* 0x0e */ sead::BitFlag16 mAvailableTables;
    /* 0x10 */ sead::SafeArray<Table, NumTables> mTables{};
};
KSYS_CHECK_SIZE_NX150(DropData, 0xa90);

/// Returns nullptr if the actor doesn't drop anything.
DropData* makeDropData(ksys::act::Actor* actor, sead::Heap* heap);

void makeNormalDropTableName(sead::BufferedSafeString* name, s32 index);

}  // namespace uking::act
