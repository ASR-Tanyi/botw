#include "KingSystem/ActorSystem/Awareness/actAwarenessMiscUtils.h"
#include <utility/aglParameter.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"

namespace ksys::act {

DetectedAwarenessSource* DetectedAwarenessSources::findNext(AwarenessFilter* filter) const {
    s32 i = filter->mIndex + 1;
    for (const s32 num_sources = size(); i < num_sources; ++i) {
        auto* source = get(i);
        filter->mIndex = i;
        if (filter->isMatch(&source->source))
            return get(i);
    }
    return nullptr;
}

u32 calcAwarenessHash(const sead::SafeString& key) {
    return agl::utl::ParameterBase::calcHash(key);
}

}  // namespace ksys::act
