#pragma once

#include <utility/aglResParameter.h>
#include "KingSystem/Resource/resResource.h"

namespace ksys::res {

/// An agl parameter archive that is not parsed any further (e.g. batpl and bnfprl files).
class ParameterArchive : public Resource {
    SEAD_RTTI_OVERRIDE(ParameterArchive, Resource)
public:
    ParameterArchive();
    ~ParameterArchive() override;

    void doCreate_(u8*, u32, sead::Heap*) override {}
    bool needsParse() const override { return true; }
    bool m2_() override { return mArchive.isValid(); }
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;

    agl::utl::ResParameterArchive getArchive() const { return mArchive; }

private:
    agl::utl::ResParameterArchive mArchive{};
};
KSYS_CHECK_SIZE_NX150(ParameterArchive, 0x40);

}  // namespace ksys::res
