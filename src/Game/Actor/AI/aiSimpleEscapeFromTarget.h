#pragma once

#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleEscapeFromTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleEscapeFromTarget, ksys::act::ai::Ai)
public:
    explicit SimpleEscapeFromTarget(const InitArg& arg);
    ~SimpleEscapeFromTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    virtual bool onEscapeDestNotFound();
    virtual void finishWithResult(bool success);
    virtual void calcEscapeDir(sead::Vector3f* dir);
    virtual void updateEscapeTargetPos();
    virtual void rotateEscapeDir(sead::Vector3f* dir, s32 idx);
    virtual bool isEscapeDirReachable(const sead::Vector3f& dir);
    void changeToBackwardMove();
    bool isFarFromTargetPosXZ() const;
    bool calcEscapeDestPos(sead::Vector3f* pos);

    // static_param at offset 0x38
    const int* mKeepTime_s{};
    // static_param at offset 0x40
    const int* mWeaponIdx_s{};
    // static_param at offset 0x48
    const float* mSpaceDist_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    act::RandomTimer mKeepTimer;
};

}  // namespace uking::ai
