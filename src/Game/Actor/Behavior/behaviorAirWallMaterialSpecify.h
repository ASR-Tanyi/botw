#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AirWallMaterialSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AirWallMaterialSpecify, ksys::act::ai::Behavior)
public:
    explicit AirWallMaterialSpecify(const InitArg& arg);

    void setDungeonAirWallMaterial();
    void enter() override;

protected:
    sead::Delegate<AirWallMaterialSpecify> mMaterialSetter{
        this, &AirWallMaterialSpecify::setDungeonAirWallMaterial};
    s32 _48;
    void* _50;
};
KSYS_CHECK_SIZE_NX150(AirWallMaterialSpecify, 0x58);

}  // namespace uking::behavior
