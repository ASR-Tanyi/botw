#pragma once

#include <Havok/Common/Base/hkBase.h>

class hkpCharacterRigidBody;
class hkpWorld;

class hkpCharacterRigidBodyListener : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterRigidBodyListener)

    virtual void characterCallback(hkpWorld* world, hkpCharacterRigidBody* characterRB);
    virtual void processActualPoints(hkpWorld* world, hkpCharacterRigidBody* characterRB);
    virtual void unweldContactPoints(hkpWorld* world, hkpCharacterRigidBody* characterRB);
    virtual void considerCollisionEntryForSlope(hkpWorld* world,
                                                hkpCharacterRigidBody* characterRB);
    virtual void considerCollisionEntryForMassModification(hkpWorld* world,
                                                           hkpCharacterRigidBody* characterRB);

protected:
    void discardVerticalPoints(hkpCharacterRigidBody* characterRB);
};
