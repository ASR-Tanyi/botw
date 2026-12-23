#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseSetCollarBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseSetCollarBehavior, ksys::act::ai::Behavior)
public:
    explicit HorseSetCollarBehavior(const InitArg& arg);
    ~HorseSetCollarBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mHorseShoeFrame_s{};
};
KSYS_CHECK_SIZE_NX150(HorseSetCollarBehavior, 0x30);

}  // namespace uking::behavior
