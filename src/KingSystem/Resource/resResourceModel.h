#pragma once

#include "KingSystem/Resource/resResource.h"

namespace gsys {
class ModelResource;
}

namespace ksys::res {

// TODO: incomplete
class ModelResource : public Resource {
    SEAD_RTTI_OVERRIDE(ModelResource, Resource)
public:
    ModelResource();
    ~ModelResource() override;

    gsys::ModelResource* getModelResource() const { return mModelResource; }

private:
    void* _38;
    void* _40;
    void* _48;
    gsys::ModelResource* mModelResource;
};

}  // namespace ksys::res
