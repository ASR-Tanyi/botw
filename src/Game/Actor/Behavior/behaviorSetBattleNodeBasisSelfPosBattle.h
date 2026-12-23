#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetBattleNodeBasisSelfPosBattle : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetBattleNodeBasisSelfPosBattle, ksys::act::ai::Behavior)
public:
    explicit SetBattleNodeBasisSelfPosBattle(const InitArg& arg);
    ~SetBattleNodeBasisSelfPosBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mSetFlag_s{};
};
KSYS_CHECK_SIZE_NX150(SetBattleNodeBasisSelfPosBattle, 0x30);

}  // namespace uking::behavior
