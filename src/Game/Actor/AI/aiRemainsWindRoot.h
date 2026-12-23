#pragma once

#include "Game/Actor/AI/aiRemainsRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class RemainsWindRoot : public RemainsRoot {
    SEAD_RTTI_OVERRIDE(RemainsWindRoot, RemainsRoot)
public:
    explicit RemainsWindRoot(const InitArg& arg);
    ~RemainsWindRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    ksys::act::BaseProcLink _50;
    s32 _60 = 0;
    s32 _64 = 0;
    s32 _68 = 0;
    s32 _6c = 0;
    bool _70 = false;
};

}  // namespace uking::ai
