#pragma once

#include "KingSystem/Resource/resHandle.h"

namespace gsys {
class ModelResource;
}

namespace ksys::res {

class ModelResource;

/// Handle for a ModelResource.
class ModelResourceHandle : public Handle {
    SEAD_RTTI_OVERRIDE(ModelResourceHandle, Handle)
public:
    ModelResourceHandle();
    ~ModelResourceHandle() override;

    ModelResource* getModelResource() const;
    ModelResource* getModelResourceUnchecked() const;
    /// @return nullptr if the resource is not a model resource.
    gsys::ModelResource* getGsysModelResource() const;
    gsys::ModelResource* getGsysModelResourceUnchecked() const;
};
KSYS_CHECK_SIZE_NX150(ModelResourceHandle, 0x50);

}  // namespace ksys::res
