#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Guardian;
struct GuardianMoveDirInfo;

/// Decides where a guardian moves to.
class GuardianMoveDirCalc {
public:
    virtual void calcMoveDir(GuardianMoveDirInfo* info, Guardian* guardian);
};

// TODO: incomplete
class GuardianMoveController {
public:
    void setMoveDirCalc(GuardianMoveDirCalc* calc) { mMoveDirCalc = calc; }

private:
    u8 _0[0x50];
    GuardianMoveDirCalc* mMoveDirCalc;
};

// TODO: incomplete
class Guardian : public Enemy {
    SEAD_RTTI_OVERRIDE(Guardian, Enemy)
public:
    explicit Guardian(const CreateArg& arg);
    ~Guardian() override;

    void setMode(s32 mode);
    s32 getMode() const { return mMode; }
    f32 getModeTimeMaybe() const { return mModeTimeMaybe; }
    GuardianMoveController* getMoveController() const { return mMoveController; }

protected:
    /* 0x14c8 */ u8 _14c8[0x14d8 - 0x14c8];
    /* 0x14d8 */ s32 mMode;
    /* 0x14dc */ f32 mModeTimeMaybe;
    /* 0x14e0 */ u8 _14e0[0x15b0 - 0x14e0];
    /* 0x15b0 */ GuardianMoveController* mMoveController;
    /* 0x15b8 */ u8 _15b8[0x1950 - 0x15b8];
};
KSYS_CHECK_SIZE_NX150(Guardian, 0x1950);

}  // namespace uking::act
