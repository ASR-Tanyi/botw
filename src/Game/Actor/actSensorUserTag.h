#pragma once

#include <basis/seadTypes.h>
#include <container/seadTList.h>
#include "Game/Actor/Damage/actTgtHitFilter.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// User tag for bodies that can deal damage.
// TODO: incomplete
class AtkSensor : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(AtkSensor, ksys::act::PhysicsUserTag)
public:
    explicit AtkSensor(ksys::act::Actor* actor);

    /// @param type Attack type flags
    /// @param impact Impact size flags
    /// @param power Attack power
    void setAttackParams(s32 type, s32 impact, s32 power, s32 a4, f32 a5, s32 a6, s32 a7, s32 a8,
                         bool a9, s32 a10, s32 a11);

    /// Allows actors that have already been hit to be hit again.
    void startNewAttackMaybe() {
        ++mAttackCountMaybe;
        _49 = true;
    }

private:
    /* 0x18 */ s32 mType = 0;
    /* 0x1c */ s32 mImpact = 0;
    /* 0x20 */ s32 _20 = -1;
    /* 0x24 */ s32 mPower = 0;
    /* 0x28 */ s32 _28 = 0;
    /* 0x2c */ f32 _2c = 0;
    /* 0x30 */ s32 _30 = 0;
    /* 0x34 */ s32 _34 = 1;
    /* 0x38 */ s32 _38 = -1;
    /* 0x3c */ s32 _3c = 1;
    /* 0x40 */ s32 _40 = -1;
    /* 0x44 */ s32 mAttackCountMaybe = 0;
    /* 0x48 */ bool _48 = false;
    /* 0x49 */ bool _49 = false;
    /* 0x4a */ bool _4a = false;
};
KSYS_CHECK_SIZE_NX150(AtkSensor, 0x50);

/// User tag for bodies that can receive damage.
// TODO: incomplete
class TgtSensor : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(TgtSensor, ksys::act::PhysicsUserTag)
public:
    explicit TgtSensor(ksys::act::Actor* actor);
    ~TgtSensor() override;

    void addHitFilter(TgtHitFilter* filter) { mHitFilters.pushBack(filter); }
    void removeHitFilter(TgtHitFilter* filter) { filter->erase(); }

    void reset38() { _38 = false; }

private:
    /* 0x18 */ u32 _18 = 0x1f01f;
    /* 0x1c */ u16 _1c = 0xffff;
    /* 0x20 */ sead::TList<TgtHitFilter*> mHitFilters;
    /* 0x38 */ bool _38 = false;
};
KSYS_CHECK_SIZE_NX150(TgtSensor, 0x40);

}  // namespace uking::act
