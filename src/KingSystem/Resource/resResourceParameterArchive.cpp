#include "KingSystem/Resource/resResourceParameterArchive.h"

namespace ksys::res {

ParameterArchive::ParameterArchive() = default;

ParameterArchive::~ParameterArchive() = default;

bool ParameterArchive::parse_(u8* data, size_t, sead::Heap*) {
    agl::utl::ResParameterArchive archive{data + mAllocSize};
    mArchive = archive;
    return true;
}

}  // namespace ksys::res
