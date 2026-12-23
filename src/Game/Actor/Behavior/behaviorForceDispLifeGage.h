#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ForceDispLifeGage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ForceDispLifeGage, ksys::act::ai::Behavior)
public:
    explicit ForceDispLifeGage(const InitArg& arg);
    ~ForceDispLifeGage() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    bool isTargetPlayerOrDamage() const;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIsOnlyPlayer_s{};
};
KSYS_CHECK_SIZE_NX150(ForceDispLifeGage, 0x30);

}  // namespace uking::behavior
