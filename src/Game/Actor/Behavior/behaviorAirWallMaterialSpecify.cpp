#include "Game/Actor/Behavior/behaviorAirWallMaterialSpecify.h"
#include "Game/Actor/actAirWall.h"
#include "KingSystem/Physics/physMaterialMask.h"

namespace uking::behavior {

AirWallMaterialSpecify::AirWallMaterialSpecify(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

void AirWallMaterialSpecify::setDungeonAirWallMaterial() {
    if (auto* wall = sead::DynamicCast<act::AirWall>(mActor)) {
        wall->applyMaterialMask(ksys::phys::MaterialMask(
            ksys::phys::Material::Barrier, "DungeonAirWall", ksys::phys::FloorCode::None,
            ksys::phys::WallCode::NoDashUpAndNoClimb));
    }
}

void AirWallMaterialSpecify::enter() {
    _48 = 3;
    if (auto* wall = act::AirWall::fromActor(mActor))
        wall->setMaterialMaskSetupOverride(&mMaterialSetter);
}

}  // namespace uking::behavior
