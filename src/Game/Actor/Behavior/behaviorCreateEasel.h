#pragma once

#include "Game/Actor/Behavior/behaviorCreateEaselFromMapUnit.h"

namespace uking::behavior {

class CreateEasel : public CreateEaselFromMapUnit {
    SEAD_RTTI_OVERRIDE(CreateEasel, CreateEaselFromMapUnit)
public:
    explicit CreateEasel(const InitArg& arg);
    ~CreateEasel() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool shouldWakeCreatedActor() const override;
};
KSYS_CHECK_SIZE_NX150(CreateEasel, 0x58);

}  // namespace uking::behavior
