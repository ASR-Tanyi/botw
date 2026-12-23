#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::act {

// FIXME: implement
void AcceptLSwordDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

// FIXME: implement
void AcceptOnlyBombDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

void AppearFromTargetDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (*a4 == 15) {
        *a4 = -1;
        *a5 = -1;
        *a1 = 0;
    }
}

void EnemyLiftedDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    const s32 reaction = *a5;
    if (reaction != -1 && reaction <= 21)
        *a5 = 2;
}

void ThroughArrowDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (*a4 == 3) {
        *a5 = -1;
        *a1 = 0;
    }
}

void GuardJustDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if ((*a5 == 7 || *a5 == 8) && *a1 == 0)
        *a1 = mDamage;
}

void DefenselessDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    switch (*a5) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 15:
    case 17:
    case 21:
        *a5 = 22;
        break;
    default:
        break;
    }
}

// FIXME: implement
void AllNoDamageDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

void FixedNoActionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (*a5 != u32(-1))
        *a5 = 1;
}

// FIXME: implement
void IgnoreHorseDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

void IgnoreDrownDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (*a5 == 32) {
        *a5 = -1;
        *a4 = -1;
    }
}

void IgnoreGustDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (*a5 == 20) {
        *a5 = -1;
        *a1 = 0;
        *a4 = -1;
    }
}

// FIXME: implement
void IgnoreMultiDamageDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

// FIXME: implement
void IgnoreReboundDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

// FIXME: implement
void IgnoreSmallHitDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

void NoReactionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (s32(*a5) >= 3)
        *a5 = 2;
}

// FIXME: implement
void NoWeakHitReactionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

// FIXME: implement
// FIXME: implement
void PillarCrackDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

void PopPoolDamageAttrDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {}

void UnderSelectedReactionNoActionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                       u64 a6) {
    if (s32(*a5) != -1 && s32(*a5) < mReactionId)
        *a5 = 2;
}

}  // namespace uking::act
