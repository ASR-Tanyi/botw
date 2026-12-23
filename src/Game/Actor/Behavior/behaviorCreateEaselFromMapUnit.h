#pragma once

#include "Game/Actor/Behavior/behaviorCreateEaselBase.h"

namespace uking::behavior {

class CreateEaselFromMapUnit : public CreateEaselBase {
    SEAD_RTTI_OVERRIDE(CreateEaselFromMapUnit, CreateEaselBase)
public:
    explicit CreateEaselFromMapUnit(const InitArg& arg);
    ~CreateEaselFromMapUnit() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    const char* getActorName() const override;
};

}  // namespace uking::behavior
