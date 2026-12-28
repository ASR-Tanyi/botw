#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::act {

struct ChemicalAttackInfo;
struct SensorAttackInfo;

/// The status manager of swarms, whose members have a chemical object each.
class SwarmDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(SwarmDamageStatus, DamageStatus)
public:
    using DamageStatus::DamageStatus;

    bool init() override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;
    void setChemicalImmune(bool immune) override;
    void startStatus(s32 type) override;
    void endStatus(s32 type) override;

    /// @param idx The index of the member of the swarm.
    void clearChemicalStatusDamage(s32 type, s32 idx);
    void clearChemicalStatusDamageAll(s32 type);

private:
    void updateStatusDamageFromChemicalContacts();
    void applyStatusDamageFromChemicalHit();
    void applyElectricStatusDamage(s32 idx);
    bool checkChemicalAttackStatusDamage(ChemicalAttackInfo* info, s32* idx);
    bool getChemicalAttackFromAttackInfo(ChemicalAttackInfo* info, bool* has_tag, s32* idx);

    s32 getBurnDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mBurnDamage.ref() : 0;
    }
    s32 getIceDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mIceDamage.ref() : 0;
    }
    s32 getElectricDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mElectricDamage.ref() : 0;
    }
    ksys::act::Chemical* getMemberChemical(s32 idx) const {
        if (idx < 0)
            return nullptr;
        auto* chemicals = mActor->getChemical();
        return chemicals ? chemicals->sub_7100E380FC(idx) : nullptr;
    }

    void applyGerudoHeroElectricShock();
    bool isAttacked(s32 status, s32* idx);
    void startBurn(s32 idx);
    void startIce(s32 idx);
    s32 getMemberIdx(const ksys::phys::RigidBody* body) const;
    void setAttackInfo(ChemicalAttackInfo* info, bool* has_tag, s32* idx,
                       SensorAttackInfo* attack_info, s32 attack_info_idx);

    /* 0x1c */ s32 mIceMemberIdx = -1;
    /* 0x20 */ s32 mBurnMemberIdx = -1;
    /* 0x24 */ s32 mElectricMemberIdx = -1;
    /* 0x28 */ sead::BitFlag8 _28;
    /* 0x30 */ MessageReceiverGerudoHeroShockMaybe mGerudoHeroReceiver;
};
KSYS_CHECK_SIZE_NX150(SwarmDamageStatus, 0x68);

}  // namespace uking::act
