#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

// TODO: incomplete
class DynamicActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(DynamicActor, ksys::act::Actor)
public:
    explicit DynamicActor(const CreateArg& arg);
    ~DynamicActor() override;

    // FIXME: figure out the remaining return types and parameters
    // 0x00000071006dd92c
    void setRagdollMode(bool on);

    virtual f32 getFallHighestPosY();
    virtual void clearElementState();
    virtual void clearAllElementStates();
    virtual bool hasElementState(s32 type);
    virtual bool hasAnyElementState();
    virtual f32 getIceBreakDamageRatio();
    virtual bool isIceBreakableByAtk();
    virtual bool isElecCancelableByAtk();
    virtual void initLife();
    virtual bool createDamageMgr(sead::Heap* heap);
    virtual void destroyDamageMgr();
    virtual void* getElementState();
    virtual void calcDamage();
    virtual void updateMtxFromControllerMaybe();
    virtual bool isForceSmallRagdoll();

private:
    /* 0x83c */ u8 _83c[0xb90 - 0x83c];
};
KSYS_CHECK_SIZE_NX150(DynamicActor, 0xb90);

}  // namespace uking::act
