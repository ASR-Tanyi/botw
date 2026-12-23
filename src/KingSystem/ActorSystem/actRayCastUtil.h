#pragma once

namespace ksys::phys {
class RayCast;
class RigidBody;
}  // namespace ksys::phys

namespace ksys::act {

class BaseProcAccessor;

/// Acquires the actor that owns a rigid body (if any).
void acquireActorFromBody(BaseProcAccessor* accessor, phys::RigidBody* body);

// The following functions enable a set of contact layers. "Ground" includes trees.
void enableGroundLayers(phys::RayCast* ray_cast);
void enableGroundLayersNoTree(phys::RayCast* ray_cast);
void enableNPCGroundObjectRopeLayers(phys::RayCast* ray_cast);
void enableNPCGroundLayers(phys::RayCast* ray_cast);
void enableGroundObjectRopeLayers(phys::RayCast* ray_cast);
void enableGroundObjectLayers(phys::RayCast* ray_cast);
void enableWaterLayer(phys::RayCast* ray_cast);
void enableObjectGroundNPCRagdollLayers(phys::RayCast* ray_cast);
void enableObjectGroundNPCRagdollPlayerLayers(phys::RayCast* ray_cast);

}  // namespace ksys::act
