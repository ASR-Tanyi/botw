#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;

/// The state of an actor that is held (carried) by another actor.
// TODO: incomplete
class HeldState {
public:
    // The names are based on how the state is used by the actions of the carrier.
    enum class Type {
        Invalid = -1,
        ThrowMaybe = 0,
        Thrown = 1,
        Held = 2,
        Put = 3,
        Dropped = 4,
    };

    struct Carrier {
        sead::CriticalSection cs;
        BaseProcLink link;
    };

    explicit HeldState(Actor* actor) : mActor(actor) {}

    void reset();

    /// @return false if the actor is already being held.
    bool begin(const sead::SafeString& bone_name, const sead::Matrix34f& relative_mtx);
    /// @param mtx The matrix of the carrier
    void beginFromCarrierMtx(const sead::SafeString& bone_name, const sead::Matrix34f& mtx);

    void setType(Type type, const sead::Vector3f& velocity, bool x);
    /// Multiplies the velocity by a factor that depends on the parameters of the actor.
    void setTypeAndScaledVelocity(Type type, const sead::Vector3f& velocity);
    void setTypeAndTarget(Type type, const sead::Vector3f& target, f32 a, f32 b);
    /// @return false if there is no throw target.
    bool getTarget(sead::Vector3f* target, f32* a, f32* b);
    void setPut();
    void setHeld();
    void setThrowMaybe();

    void setCarrier(Actor* carrier);
    bool acquireCarrier(ActorLinkConstDataAccess* accessor);

    bool isHeld() const { return mIsHeld; }
    Type getType() const { return mType; }
    const sead::Vector3f& getThrowVelocity() const { return mThrowVelocity; }
    const sead::Matrix34f& getRelativeMtx() const { return mRelativeMtx; }
    const sead::SafeString& getBoneName() const { return mBoneName; }

private:
    /* 0x000 */ Actor* mActor;
    /* 0x008 */ sead::CriticalSection mCS;
    /* 0x048 */ sead::FixedSafeString<32> mBoneName;
    /* 0x080 */ sead::Matrix34f mRelativeMtx;
    /* 0x0b0 */ sead::Vector3f _b0;
    /* 0x0bc */ bool mIsHeld = false;
    /* 0x0c0 */ sead::CriticalSection mTypeCS;
    /* 0x100 */ Type mType = Type::Invalid;
    /* 0x104 */ sead::Vector3f mThrowVelocity = sead::Vector3f::zero;
    /* 0x110 */ sead::Vector3f mThrowTarget = sead::Vector3f::zero;
    /* 0x11c */ f32 _11c = 0.0f;
    /* 0x120 */ f32 _120 = 0.0f;
    /* 0x124 */ f32 _124 = 1.0f;
    /* 0x128 */ bool _128 = false;
    /* 0x129 */ bool mHasThrowTarget = false;
    /* 0x130 */ Carrier mCarrier;
};

}  // namespace ksys::act
