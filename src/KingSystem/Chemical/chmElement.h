#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Chemical/chmElementInstance.h"
#include "KingSystem/Chemical/chmElementUserTag.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::chm {

/// An element that affects everything that touches a rigid body.
class Element : public ElementBase {
    SEAD_RTTI_OVERRIDE(Element, ElementBase)
public:
    struct CreateContext {
        // The members are intentionally left uninitialized.
        CreateContext() {}
        CreateContext(const ElementCreateArg* arg_, World* world_) : arg(arg_), world(world_) {}

        const ElementCreateArg* arg;
        World* world;
    };

    /// @param keep_instance  Whether the instance is deleted along with this element.
    Element(const CreateContext& context, sead::Heap* heap, bool keep_instance);
    ~Element() override;

    void updatePosition() override;
    void calc(f32 count) override;
    void setTransform(const sead::Matrix34f& mtx) override;
    void getTransform(sead::Matrix34f* mtx) const override;
    const sead::Vector3f& getPosition() const override { return mPosition; }
    f32 m7() const override;
    void preCalc() override;
    bool m9() const override;
    bool m10() const override;
    void updateDebugColor(s32 idx) override;
    void m12(s32 idx) override;
    f32 getTemperature(f32* rate, const sead::Vector3f& pos,
                       const act::Chemical* object) const override;
    f32 getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                const act::Chemical* object) const override;
    f32 getShockWave(sead::Vector3f* direction, const sead::Vector3f& pos,
                     const act::Chemical* object, f32 radius) const override;
    f32 m16(const act::Chemical* object) const override;
    f32 m19(const act::Chemical* object) const override;
    f32 m20(const act::Chemical* object) const override { return 1.0f; }
    f32 getDistanceMaybe(const act::Chemical* object) const override;
    f32 m22() const override;
    f32 m23() const override;
    f32 m24() const override { return mRadius; }
    s32 m26() const override { return 1; }
    void onExpired() override;
    bool requestDelete() override;
    void onDelete() override;
    void onInstanceSet() override;
    virtual void calcImpl(f32 count) {}
    virtual void preCalcImpl() {}
    /// @return whether the element can be deleted.
    virtual bool m37() { return true; }
    virtual void m38() {}

    void updateRadius();
    phys::RigidBody* getBody() const { return mBody; }
    void sub_710127CFCC();

protected:
    void setBody(phys::RigidBody* body, bool add_to_world);
    void setContactInfo(phys::RigidBody* body) const;
    f32 calcRadius() const;

    /* 0x18 */ sead::BitFlag16 mFlags;
    /* 0x20 */ phys::RigidBody* mBody = nullptr;
    /* 0x28 */ ElementUserTag mUserTag{nullptr};
    /* 0x38 */ sead::Vector3f mPosition{0, 0, 0};
    /* 0x44 */ f32 mRadius = 1.0f;
};
KSYS_CHECK_SIZE_NX150(Element, 0x48);

/// An element that follows another rigid body (e.g. a weapon that is on fire).
class ElementFollowBody : public Element {
    SEAD_RTTI_OVERRIDE(ElementFollowBody, Element)
public:
    using CreateArg = CreateContext;

    ElementFollowBody(const CreateContext& context, sead::Heap* heap);
    ~ElementFollowBody() override;

    bool init(const ElementCreateArg& arg, sead::Heap* heap) override;
    void m33(bool a1, bool a2, bool a3) override;
    void calcImpl(f32 count) override;
    void preCalcImpl() override;

private:
    /// Calculates how far an element reaches.
    static f32 calcExtraRadius(const ElementInstance* instance, const SystemConfig::Element* config,
                               const act::Chemical* owner);
    bool updateTransform();
    void updateShape();

    /* 0x48 */ phys::RigidBody* mOwnBody = nullptr;
    /* 0x50 */ phys::RigidBody* mTargetBody = nullptr;
    /* 0x58 */ sead::Vector3f mFixedPos;
};
KSYS_CHECK_SIZE_NX150(ElementFollowBody, 0x68);

inline ElementInstance* ElementUserTag::getInstance() const {
    return mElement ? mElement->getInstance() : nullptr;
}

}  // namespace ksys::chm
