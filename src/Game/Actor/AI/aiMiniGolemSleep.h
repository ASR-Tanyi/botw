#pragma once

#include "Game/Actor/AI/aiSleepNormal.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MiniGolemSleep : public SleepNormal {
    SEAD_RTTI_OVERRIDE(MiniGolemSleep, SleepNormal)
public:
    explicit MiniGolemSleep(const InitArg& arg);
    ~MiniGolemSleep() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    // aitree_variable at offset 0x60
    void* mGolemChemicalController_a{};
    act::MessageReceiverEnemyNotice _68;
};

}  // namespace uking::ai
