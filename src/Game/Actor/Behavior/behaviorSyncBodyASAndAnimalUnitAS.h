#pragma once

#include "Game/Actor/actListenerNode.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SyncBodyASAndAnimalUnitAS : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SyncBodyASAndAnimalUnitAS, ksys::act::ai::Behavior)
public:
    explicit SyncBodyASAndAnimalUnitAS(const InitArg& arg);
    ~SyncBodyASAndAnimalUnitAS() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    class Listener : public uking::act::ListenerNodeMaybe {
    public:
        void call(ksys::act::Actor* actor) override;
        void syncASFromGearSlot(ksys::act::Actor* actor);

        const s32* mSeqBank_s{};
        const s32* mTargetBone_s{};
        sead::SafeString mPreFix_s{};
        s32 _40 = -1;
    };

    Listener mListener;
};
KSYS_CHECK_SIZE_NX150(SyncBodyASAndAnimalUnitAS, 0x70);

}  // namespace uking::behavior
