#pragma once

#include "Game/Actor/Damage/actDamageMgr.h"

namespace uking::act {

// TODO: incomplete
class DamageMgrPlayer : public DamageMgr {
    SEAD_RTTI_OVERRIDE(DamageMgrPlayer, DamageMgr)
public:
    explicit DamageMgrPlayer(ksys::act::Actor* actor);
    ~DamageMgrPlayer() override;

    f32 get22c() const { return _22c; }

private:
    /* 0x218 */ u8 _218[0x22c - 0x218];
    /* 0x22c */ f32 _22c;
};

}  // namespace uking::act
