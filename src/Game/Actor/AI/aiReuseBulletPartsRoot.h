#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ReuseBulletPartsRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ReuseBulletPartsRoot, ksys::act::ai::Ai)
public:
    explicit ReuseBulletPartsRoot(const InitArg& arg);
    ~ReuseBulletPartsRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    act::MessageReceiverRepairParts _38;
    bool _88 = false;
};

}  // namespace uking::ai
