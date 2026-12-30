#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics2012/Utilities/CharacterControl/hkpSurfaceInfo.h>

class hkpCharacterRigidBodyListener;
class hkpRigidBody;
class hkStepInfo;

// TODO: incomplete
class hkpCharacterRigidBody : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterRigidBody)

    static const int m_magicNumber = 0x008df4a7;
    static const int m_notMagicNumber = 0x00fa2bb3;

    ~hkpCharacterRigidBody() override;

    virtual void checkSupport(const hkStepInfo& stepInfo, hkpSurfaceInfo& ground);

    hkpRigidBody* getRigidBody() const;
    void setLinearAccelerationToMassModifier(const hkVector4& newAcc);
    void setListener(hkpCharacterRigidBodyListener* listener);

    // hkpEntityListener and hkpWorldPostSimulationListener
    void* m_listenerBases[2];

    hkpRigidBody* m_character;
    hkpCharacterRigidBodyListener* m_listener;
    hkVector4 m_up;
    hkReal m_unweldingHeightOffsetFactor;
    hkReal m_maxSlopeCosine;
    hkReal m_maxSpeedForSimplexSolver;
    hkReal m_supportDistance;
    hkReal m_hardSupportDistance;
    hkVector4 m_acceleration;
    hkReal m_maxForce;
    hkArray<hkUint64> m_verticalContactPoints;
};
