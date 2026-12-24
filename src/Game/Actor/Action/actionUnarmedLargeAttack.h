#pragma once

#include "Game/Actor/Action/actionUnarmedAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class UnarmedLargeAttack : public UnarmedAttack {
    SEAD_RTTI_OVERRIDE(UnarmedLargeAttack, UnarmedAttack)
public:
    explicit UnarmedLargeAttack(const InitArg& arg);
    ~UnarmedLargeAttack() override;

protected:
protected:
    s32 getAttackType() const override { return 0x4002; }
};

}  // namespace uking::action
