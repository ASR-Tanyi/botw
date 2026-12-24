#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actMessageSender.h"
#include "Game/Actor/aiSharedAITreeVariable.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// A link that is shared by the actions of an AI tree.
class ActorLink : public SharedAITreeVariableBaseMaybe {
    SEAD_RTTI_OVERRIDE(ActorLink, SharedAITreeVariableBaseMaybe)
public:
    using Value = ActorLink;

    ksys::act::BaseProcLink link;
    s32 ref_count = 0;
};
KSYS_CHECK_SIZE_NX150(ActorLink, 0x20);

}  // namespace uking

namespace uking::act {

class MessageSenderBeamStart : public MessageSender {
public:
    explicit MessageSenderBeamStart(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000038)) {}

    void* getUserData() override { return nullptr; }
};

class MessageSenderBeamStop : public MessageSender {
public:
    explicit MessageSenderBeamStop(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000039)) {}

    void* getUserData() override { return nullptr; }
};

/// Creates a beam actor and controls it.
class BeamHelper {
public:
    explicit BeamHelper(ksys::act::Actor* actor);
    ~BeamHelper();

    bool createBeamActor(sead::Heap* heap, const sead::SafeString& actor_name,
                         const sead::SafeString& actor_key, const sead::SafeString& bone_name,
                         const sead::Vector3f& muzzle_offset, const sead::Vector3f& direction,
                         f32 range, f32 speed, s32 max_length_time);
    /// @return whether the beam has been registered.
    bool registerInSoundShieldingArea(ksys::act::Actor* actor);
    void update();

    ksys::act::BaseProcLink& getActorLink();

    void sendStartMessage(bool on_processing_thread);
    void sendStopMessage(bool on_processing_thread);
    void requestCollisionGroupSyncMaybe();
    void setDirection(const sead::Vector3f& dir);
    f32 getLineBeamLength();

private:
    f32 _0 = 0;
    f32 _4 = 0;
    ksys::act::Actor* mActor;
    sead::Vector3f _10 = sead::Vector3f::zero;
    sead::Vector3f _1c = sead::Vector3f::ez;
    sead::FixedSafeString<64> mActorKey;
    SharedAITreeVariable<ActorLink> mSharedLink;
    MessageSenderBeamStart mStartSender;
    MessageSenderBeamStop mStopSender;
    bool mIsInSoundShieldingArea = false;
};
KSYS_CHECK_SIZE_NX150(BeamHelper, 0xc0);

}  // namespace uking::act
