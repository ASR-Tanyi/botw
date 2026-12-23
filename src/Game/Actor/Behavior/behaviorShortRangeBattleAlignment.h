#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ShortRangeBattleAlignment : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ShortRangeBattleAlignment, ksys::act::ai::Behavior)
public:
    explicit ShortRangeBattleAlignment(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mMode_s{};
    const f32* mOffsetY_s{};
};
KSYS_CHECK_SIZE_NX150(ShortRangeBattleAlignment, 0x38);

}  // namespace uking::behavior
