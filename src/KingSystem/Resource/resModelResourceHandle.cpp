#include "KingSystem/Resource/resModelResourceHandle.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Resource/resResourceModel.h"

namespace ksys::res {

ModelResourceHandle::ModelResourceHandle() = default;

ModelResourceHandle::~ModelResourceHandle() = default;

ModelResource* ModelResourceHandle::getModelResource() const {
    return sead::DynamicCast<ModelResource>(getResource());
}

ModelResource* ModelResourceHandle::getModelResourceUnchecked() const {
    return static_cast<ModelResource*>(getResourceUnchecked());
}

gsys::ModelResource* ModelResourceHandle::getGsysModelResource() const {
    auto* resource = sead::DynamicCast<ModelResource>(getResource());
    if (!resource)
        return nullptr;
    return resource->getModelResource();
}

gsys::ModelResource* ModelResourceHandle::getGsysModelResourceUnchecked() const {
    return static_cast<ModelResource*>(getResourceUnchecked())->getModelResource();
}

}  // namespace ksys::res
