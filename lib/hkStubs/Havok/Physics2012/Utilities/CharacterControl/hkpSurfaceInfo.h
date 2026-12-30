#pragma once

#include <Havok/Common/Base/hkBase.h>

class hkpSurfaceInfo {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpSurfaceInfo)

    enum SupportedState {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2,
    };

    hkEnum<SupportedState, hkInt32> m_supportedState;
    hkVector4 m_surfaceNormal;
    hkVector4 m_surfaceVelocity;
    hkReal m_surfaceDistanceExcess;
    hkBool m_surfaceIsDynamic;
};
