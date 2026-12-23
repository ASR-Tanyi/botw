#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ForceFixed : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ForceFixed, ksys::act::ai::Behavior)
public:
    explicit ForceFixed(const InitArg& arg);
    ~ForceFixed() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    bool _28 = false;
    bool _29 = false;
    bool _2a = false;
    bool _2b = false;
};
KSYS_CHECK_SIZE_NX150(ForceFixed, 0x30);

}  // namespace uking::behavior
