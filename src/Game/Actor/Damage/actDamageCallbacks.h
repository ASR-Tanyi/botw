#pragma once

#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::act {

class AcceptLSwordDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AcceptLSwordDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class AcceptOnlyBombDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AcceptOnlyBombDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    bool mIsThroughEffectiveDamage = false;
    bool mIsThroughDieAttribute = false;
};

class AppearFromTargetDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AppearFromTargetDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class EnemyLiftedDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(EnemyLiftedDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class ThroughArrowDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(ThroughArrowDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class BlowOffDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(BlowOffDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class GuardJustDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(GuardJustDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    s32 mDamage = 1;
};

class DefenselessDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(DefenselessDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class AllNoDamageDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AllNoDamageDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    bool _24 = true;
    bool _25 = true;
};

class FixedNoActionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(FixedNoActionDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class MiniGolemLiftedDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(MiniGolemLiftedDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    ksys::act::Actor* mActor = nullptr;
};

class IgnoreHorseDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreHorseDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class IgnoreDrownDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreDrownDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class IgnoreGustDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreGustDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    s32 _24 = 0;
};

class IgnoreMotorcycleDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreMotorcycleDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class IgnoreMultiDamageDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreMultiDamageDamageCallback, ksys::act::DamageCallback)
public:
    enum class EnableFlag : u8 {
        Critical = 1,
        SmallHit = 2,
        MiddleHit = 4,
        LargeHit = 8,
        BlowOff = 0x10,
        Gust = 0x20,
    };

    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    sead::TypedBitFlag<EnableFlag> mEnableFlags;
};

class IgnoreReboundDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreReboundDamageCallback, ksys::act::DamageCallback)
public:
    enum class EnableFlag : u8 {
        Rebound = 1,
        ReboundStrong = 2,
        ReboundSuper = 4,
    };

    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    sead::TypedBitFlag<EnableFlag> mEnableFlags;
};

class IgnoreSmallHitDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreSmallHitDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    bool _24 = false;
};

class PlayerDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(PlayerDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class NoReactionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(NoReactionDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class NoWeakHitReactionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(NoWeakHitReactionDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;
};

class PillarCrackDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(PillarCrackDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    ksys::act::Actor* mActor = nullptr;
    s32 _30 = 0;
    u32 _34 = 0;
};

class PopPoolDamageAttrDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(PopPoolDamageAttrDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    s32 mAttrForSmall = -1;
    s32 mAttrForFinish = -1;
};

class UnderSelectedReactionNoActionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(UnderSelectedReactionNoActionDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
              ksys::act::DamageCallbackDataBase* data) override;

    s32 mReactionId = 0;
};

}  // namespace uking::act
