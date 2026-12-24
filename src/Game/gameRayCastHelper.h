#pragma once

#include <math/seadVector.h>
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Helps with configuring ray casts against entities.
// TODO: incomplete
class RayCastHelper {
public:
    explicit RayCastHelper(ksys::phys::GroundHit ground_hit);
    virtual ~RayCastHelper();
    virtual bool cast();

    void setStart(const sead::Vector3f& start);
    void setEnd(const sead::Vector3f& end);
    void getHitPosition(sead::Vector3f* position) const;
    void getHitNormal(sead::Vector3f* normal) const;
    // 0x000000710090d728
    void sub_710090D728();

    void enableGroundLayers();
    void enableWaterLayer();
    void enableAimTargetLayers();
    void enableCharacterAndObjectLayers();
    void enableGroundTreeObjectLayers();
    void enableGroundTreeObjectWaterLayers();

    bool hasHit() const { return mRayCast.hasHit(); }
    void resetResult() { mRayCast.resetCastResult(); }
    const ksys::phys::MaterialMask& getHitMaterialMask() const {
        return mRayCast.getHitMaterialMask();
    }

private:
    /* 0x08 */ ksys::phys::RayCastBodyQuery mRayCast;
    /* 0xf0 */ sead::Vector3f mStart;
    /* 0xfc */ sead::Vector3f mEnd;
};
KSYS_CHECK_SIZE_NX150(RayCastHelper, 0x108);

}  // namespace uking
