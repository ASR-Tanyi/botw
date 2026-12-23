#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ChangeEnemyNoticeUIState : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ChangeEnemyNoticeUIState, ksys::act::ai::Behavior)
public:
    explicit ChangeEnemyNoticeUIState(const InitArg& arg);
    ~ChangeEnemyNoticeUIState() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mKey_s{};
};
KSYS_CHECK_SIZE_NX150(ChangeEnemyNoticeUIState, 0x30);

}  // namespace uking::behavior
