#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

// TODO: incomplete
class DynamicActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(DynamicActor, ksys::act::Actor)
public:
    explicit DynamicActor(const CreateArg& arg);
    ~DynamicActor() override;

    // 0x00000071006dd944
    ksys::act::Actor* m31() override;
    // 0x00000071006dda64
    ksys::act::Actor* m48() override;
    // 0x00000071006dcef0
    void initMaybe() override;
    // 0x00000071006dd73c
    void postSensorCalc() override;
    // 0x00000071006dcf80
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;

    // 0x00000071006e3fb4
    static bool isFlagA69Set(const ksys::act::ActorLinkConstDataAccess& accessor);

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
    /* 0x83c */ u8 _83c[0xa69 - 0x83c];
    /* 0xa69 */ sead::Atomic<bool> _a69;
    /* 0xa6a */ u8 _a6a[0xb90 - 0xa6a];
};
KSYS_CHECK_SIZE_NX150(DynamicActor, 0xb90);

}  // namespace uking::act
