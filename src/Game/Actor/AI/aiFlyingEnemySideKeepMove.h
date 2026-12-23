#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiFlyingEnemyDistanceKeepMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class FlyingEnemySideKeepMove : public FlyingEnemyDistanceKeepMove {
    SEAD_RTTI_OVERRIDE(FlyingEnemySideKeepMove, FlyingEnemyDistanceKeepMove)
public:
    explicit FlyingEnemySideKeepMove(const InitArg& arg);
    ~FlyingEnemySideKeepMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x80
    const int* mSideDirType_s{};
    sead::Vector3f mKeepDir;
    void* _98 = nullptr;
    f32 _a0 = 0.0f;
};

}  // namespace uking::ai
