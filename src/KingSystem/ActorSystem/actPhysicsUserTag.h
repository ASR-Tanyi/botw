#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class BaseProcAccessor;

class PhysicsUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(PhysicsUserTag, phys::UserTag)

public:
    explicit PhysicsUserTag(Actor* actor);
    ~PhysicsUserTag() override;

    Actor* getActor(BaseProcAccessor* accessor, Actor* other_actor) const;
    bool acquireActor(BaseProcAccessor* accessor) const;

    Actor* getActor() const { return mActor; }

    void setThrownMaybe(s32 a1, u8 a2, bool a3, bool a4, bool a5, bool a6) {
        _10 = a1;
        _14 = a2;
        if (a3)
            _15.set(1);
        if (a4)
            _15.set(4);
        if (a5)
            _15.set(8);
        if (a6)
            _15.set(0x10);
    }

    void resetThrownMaybe() {
        _10 = -1;
        _14 = 0;
        _15.reset(1 | 4 | 8 | 0x10);
    }

    void onMaxPositionExceeded(phys::RigidBody* body) override;
    void onImpulse(phys::RigidBody* body_a, phys::RigidBody* body_b, float impulse_a) override;
    void onBodyShapeChanged(phys::RigidBody* body) override;
    void m5() override;
    const sead::SafeString& getName() const override;
    void m7(phys::RigidBody* rigid_body, int a) override;
    const sead::SafeString& getName(phys::RigidBody* rigid_body) const override;

private:
    Actor* mActor = nullptr;
    int _10 = -1;
    u8 _14 = 0;
    sead::BitFlag8 _15 = 0;
};
KSYS_CHECK_SIZE_NX150(PhysicsUserTag, 0x18);

}  // namespace ksys::act
