#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {

class BaseProcHandle;
class InstParamPack;

// TODO: incomplete
class WeaponBase : public Actor {
    SEAD_RTTI_OVERRIDE(WeaponBase, Actor)
public:
    bool areExtraActorsReady() const;

    static void requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                         f32 scale, sead::Heap* heap,
                                         ksys::act::BaseProcHandle* handle, s32 life,
                                         ksys::act::InstParamPack* params, s32 task_lane_id);

private:
    /* 0x83c */ u8 _83c[0xab8 - 0x83c];
};
KSYS_CHECK_SIZE_NX150(WeaponBase, 0xab8);

}  // namespace ksys::act
