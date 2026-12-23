#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SimpleAtvUnitDlgStop : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitDlgStop, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitDlgStop(const InitArg& arg);
    ~SimpleAtvUnitDlgStop() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    void* mSimpleDialogUnit_a{};
    void* _30 = nullptr;
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitDlgStop, 0x38);

}  // namespace uking::behavior
