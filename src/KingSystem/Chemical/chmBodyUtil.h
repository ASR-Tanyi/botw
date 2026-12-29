#pragma once

#include <math/seadBoundBox.h>
#include <math/seadVector.h>

namespace sead {
class Heap;
}

namespace ksys::act {
class Chemical;
}

namespace ksys::phys {
struct RigidBodyInstanceParam;
class RigidBody;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace ksys::world {
class ChemicalMgr;
}

namespace ksys::chm {

class ElementInstance;

void setElementBodyGroupHandler(phys::RigidBody* body, const ElementInstance* element);
void setObjectBodyGroupHandler(phys::RigidBody* body, const act::Chemical* object,
                               const world::ChemicalMgr* mgr);
/// Configures the parameters for the rigid body of an element.
void initElementBodyParam(phys::RigidBodyInstanceParam* param);

void getBodyCenter(sead::Vector3f* center, phys::RigidBody* body);
f32 getBodyRadius(phys::RigidBody* body);
// 0x0000007100e40814
f32 calcDistanceRate(phys::RigidBody* body, const sead::Vector3f& pos, f32 a, f32 b);
// 0x0000007100e40b7c
f32 calcProjectedArea(phys::RigidBody* body, const sead::Vector3f& direction,
                      const sead::BoundBox3f* aabb);

/// Checks if there is something between a position and an object.
/// @param handler  A group that should be ignored (optional)
bool isOccluded(const sead::Vector3f& start, const act::Chemical* object, const sead::Vector3f& pos,
                phys::SystemGroupHandler* handler, bool unused);
/// Checks if there is something above a position.
/// @param handler  A group that should be ignored (optional)
bool isUnderRoof(const sead::Vector3f& pos, phys::SystemGroupHandler* handler);
/// Checks if there is something above a position.
/// @return the distance to the hit, or `distance` if nothing was hit
f32 getCeilingDistance(const sead::Vector3f& pos, f32 distance);

}  // namespace ksys::chm
