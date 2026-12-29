#pragma once

#include <prim/seadSafeString.h>

namespace aal {

struct AssetInfo;

class IAssetInfoReadable {
public:
    /// @return whether the asset exists.
    virtual bool readAssetInfo(AssetInfo* info, const sead::SafeString& name) const = 0;
    virtual ~IAssetInfoReadable() = default;
};

}  // namespace aal
