#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessSensorParamMaybe {
    SEAD_RTTI_BASE(AwarenessSensorParamMaybe)
public:
    virtual ~AwarenessSensorParamMaybe() { ; }
};

class AwarenessHearingParamMaybe : public AwarenessSensorParamMaybe {
    SEAD_RTTI_OVERRIDE(AwarenessHearingParamMaybe, AwarenessSensorParamMaybe)
public:
    f32 _8 = 0.0f;
    f32 _c = 0.0f;
    f32 _10 = 0.0f;
    f32 _14 = 0.0f;
    f32 warn_ratio = 0.0f;
    f32 notice_ratio = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessHearingParamMaybe, 0x20);

class AwarenessWorryParamMaybe : public AwarenessSensorParamMaybe {
    SEAD_RTTI_OVERRIDE(AwarenessWorryParamMaybe, AwarenessSensorParamMaybe)
public:
    f32 range = 0.0f;
};
KSYS_CHECK_SIZE_NX150(AwarenessWorryParamMaybe, 0x10);

}  // namespace ksys::act
