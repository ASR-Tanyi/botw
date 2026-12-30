#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Chemical/chmElementInstance.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace aal {
class Shape;
}

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class CapsuleRigidBody;
class CylinderRigidBody;
class RigidBody;
class SphereRigidBody;
}  // namespace ksys::phys

namespace ksys::world {

class ElementSpark : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementSpark, chm::Element)
public:
    struct CreateArg {
        act::Actor* owner = nullptr;
        sead::Vector3f pos = sead::Vector3f::zero;
        f32 radius = 1.0f;
        f32 life_frames = 15.0f;
    };

    ElementSpark(const CreateArg& arg, sead::Heap* heap);
    ~ElementSpark() override;

    bool init(const chm::ElementCreateArg& arg, sead::Heap* heap) override;
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;

private:
    phys::SphereRigidBody* mSphereBody = nullptr;
    xlink::Handles mHandles;
    CreateArg mArg;
};
KSYS_CHECK_SIZE_NX150(ElementSpark, 0x90);

class ElementChemiFire : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementChemiFire, chm::Element)
public:
    struct CreateArg {
        /// See chm::ElementCreateArg::id.
        s32 id;
        s32 fire_level;
        phys::RigidBody* body;
    };

    ElementChemiFire(const CreateArg& arg, sead::Heap* heap);

    bool init(const chm::ElementCreateArg& arg, sead::Heap* heap) override;
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;

private:
    void* _48;
    CreateArg mArg;
};
KSYS_CHECK_SIZE_NX150(ElementChemiFire, 0x60);

/// A burning capsule.
class FirePillar {
public:
    FirePillar();
    virtual ~FirePillar();

    /// @param actor  Optional
    void init(const sead::Matrix34f& mtx, sead::Heap* heap, act::Actor* actor, f32 height,
              f32 radius);
    void setMtx(const sead::Matrix34f& mtx);
    void setRadius(f32 radius);
    void setHeight(f32 height);
    void activate(s32 fire_level);
    void deactivate(bool immediately);

private:
    void updateEffect();

    ElementChemiFire* mElement = nullptr;
    phys::CapsuleRigidBody* mBody = nullptr;
    /// See chm::ElementCreateArg::id.
    s32 mId = 0;
    act::Actor* mActor = nullptr;
    sead::Matrix34f mMtx = sead::Matrix34f::ident;
    f32 mHeight = 1.0f;
    f32 mRadius = 1.0f;
    xlink2::HandleELink mELink;
};
KSYS_CHECK_SIZE_NX150(FirePillar, 0x70);

class ElementDirectionalWind : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementDirectionalWind, chm::Element)
public:
    struct CreateArg {
        f32 speed;
        sead::Vector3f direction;
        phys::RigidBody* body;
    };

    ElementDirectionalWind(const CreateArg& arg, sead::Heap* heap);

    bool init(const chm::ElementCreateArg& arg, sead::Heap* heap) override;
    f32 getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                const act::Chemical* object) const override;
    bool m18() const override { return true; }
    f32 m20(const act::Chemical* object) const override { return 0.0f; }
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;

    void setSpeed(f32 speed) { mArg.speed = speed; }
    void setWindDirection(const sead::Vector3f& direction) { mArg.direction = direction; }

private:
    void* _48;
    CreateArg mArg;
};
KSYS_CHECK_SIZE_NX150(ElementDirectionalWind, 0x68);

/// A capsule that contains wind.
class WindCapsule {
public:
    WindCapsule();
    virtual ~WindCapsule();

    void init(sead::Heap* heap);
    void activate(const sead::Matrix34f& mtx, f32 length, f32 radius, f32 speed);
    // 0x00000071010c4824
    void update(const sead::Matrix34f& mtx, f32 length, f32 radius, f32 speed);
    void deactivate(bool immediately);
    bool isRemovedFromWorld() const;

private:
    void updateEffect();
    // 0x00000071010c4b88
    void updateSound();

    ElementDirectionalWind* mElement = nullptr;
    phys::CapsuleRigidBody* mBody = nullptr;
    sead::BitFlag8 mFlags;
    f32 mSpeed = 1.0f;
    sead::Matrix34f mMtx;
    f32 mLength = 1.0f;
    f32 mRadius = 1.0f;
    xlink2::HandleELink mELink;
    xlink2::HandleSLink mSLink;
    aal::Shape* mSoundShape = nullptr;
    /// Whether the wind is an updraft.
    bool mIsAscending = false;
};
KSYS_CHECK_SIZE_NX150(WindCapsule, 0x88);

class ElementUpdraft : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementUpdraft, chm::Element)
public:
    struct CreateArg {
        phys::RigidBody* body;
        f32 speed;
        f32 height;
        f32 radius;
    };

    ElementUpdraft(const CreateArg& arg, sead::Heap* heap);
    ~ElementUpdraft() override;

    bool init(const chm::ElementCreateArg& arg, sead::Heap* heap) override;
    f32 getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                const act::Chemical* object) const override;
    bool m18() const override { return true; }
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;

private:
    // 0x00000071010c5154
    void updateEffect();
    // 0x00000071010c53d8
    void updateSound();

    void* _48;
    CreateArg mArg;
    bool mIsActive = false;
    bool mIsEffectActive = false;
    xlink2::HandleELink mELink;
    xlink2::HandleSLink mSLink;
    aal::Shape* mSoundShape = nullptr;
    f32 _98 = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ElementUpdraft, 0xa0);

/// A cylinder that contains an updraft.
class UpdraftCylinder {
public:
    UpdraftCylinder();
    virtual ~UpdraftCylinder();

    void init(sead::Heap* heap);
    /// @return whether the updraft has been activated.
    bool activate(const sead::Vector3f& pos, f32 height, f32 radius);
    void deactivate();

private:
    ElementUpdraft* mElement = nullptr;
    phys::CylinderRigidBody* mBody = nullptr;
    sead::Vector3f mPos;
    f32 mHeight = 1.0f;
    f32 mRadius = 1.0f;
};
KSYS_CHECK_SIZE_NX150(UpdraftCylinder, 0x30);

class ElementRadialWind : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementRadialWind, chm::Element)
public:
    struct CreateArg {
        phys::RigidBody* body;
    };

    ElementRadialWind(const CreateArg& arg, sead::Heap* heap);

    bool init(const chm::ElementCreateArg& arg, sead::Heap* heap) override;
    f32 getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                const act::Chemical* object) const override;
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;

    void setCenter(const sead::Vector3f& center) { mCenter = center; }
    void setSpeed(f32 speed) { mSpeed = speed; }
    void setWindRadius(f32 radius) { mWindRadius = radius; }

private:
    void* _48;
    CreateArg mArg;
    sead::Vector3f mCenter;
    f32 mSpeed;
    f32 mWindRadius;
};
KSYS_CHECK_SIZE_NX150(ElementRadialWind, 0x70);

/// Pushes everything away from a point.
class EffectWind {
public:
    EffectWind();
    virtual ~EffectWind();

    void init(sead::Heap* heap);
    void calc();
    void set(const sead::Vector3f& pos, f32 radius, f32 speed);
    void disable() { mFlags.reset(1); }

private:
    sead::BitFlag32 mFlags;
    ElementRadialWind* mElement = nullptr;
    phys::SphereRigidBody* mBody = nullptr;
    sead::Vector3f mPos;
    f32 mSpeed = 10.0f;
    f32 mRadius = 5.0f;
};
KSYS_CHECK_SIZE_NX150(EffectWind, 0x38);

class Tornado {
public:
    Tornado();
    virtual ~Tornado();

    void init(sead::Heap* heap);

private:
    ElementUpdraft* mElement = nullptr;
    phys::CapsuleRigidBody* mBody = nullptr;
    sead::Vector3f mPos;
    f32 _24 = 1.0f;
    f32 _28 = 1.0f;
    xlink2::HandleELink mELink;
    xlink2::HandleSLink mSLink;
    aal::Shape* mSoundShape = nullptr;
};
KSYS_CHECK_SIZE_NX150(Tornado, 0x58);

class ElementChemiFirePlant : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementChemiFirePlant, chm::Element)
public:
    struct CreateArg {
        phys::RigidBody* body;
    };

    ElementChemiFirePlant(const CreateArg& arg, sead::Heap* heap);

    bool init(const chm::ElementCreateArg& arg, sead::Heap* heap) override;
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;

private:
    void* _48;
    CreateArg mArg;
};
KSYS_CHECK_SIZE_NX150(ElementChemiFirePlant, 0x58);

/// Burns grass.
class BurnDecorationGrasses {
public:
    BurnDecorationGrasses();
    virtual ~BurnDecorationGrasses();

    void init(sead::Heap* heap);
    /// @return whether the fire has been activated.
    bool activate(const sead::Vector3f& pos, f32 radius);
    void deactivate();

private:
    ElementChemiFirePlant* mElement = nullptr;
    phys::SphereRigidBody* mBody = nullptr;
    sead::Vector3f mPos;
    f32 mRadius = 1.0f;
    xlink2::HandleELink mELink;
};
KSYS_CHECK_SIZE_NX150(BurnDecorationGrasses, 0x38);

/// @return null if the element could not be created.
ElementSpark* createSpark(const ElementSpark::CreateArg& arg);

}  // namespace ksys::world
