#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EnemyNoticeMasqueradeFlagSetter : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(EnemyNoticeMasqueradeFlagSetter, ksys::act::ai::Behavior)
public:
    explicit EnemyNoticeMasqueradeFlagSetter(const InitArg& arg);
    ~EnemyNoticeMasqueradeFlagSetter() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mTiming_s{};
    const bool* mIsOn_s{};
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeMasqueradeFlagSetter, 0x38);

}  // namespace uking::behavior
