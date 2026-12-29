#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace gsys {
class Model;
}

namespace ksys::gfx {

// TODO: incomplete
class System {
    SEAD_SINGLETON_DISPOSER(System)
    System();
    virtual ~System();

public:
    /// Hides the materials of a model that are in the HideMaterialGroup of another model.
    /// @param other  If null, no material group is taken into account.
    /// @param reset  Whether materials that had already been hidden should be shown again.
    // 0x0000007100f3594c
    void updateHiddenMaterials(gsys::Model* model, gsys::Model* other, bool reset);
};

// 0x0000007100f3a500
bool sub_7100F3A500();

}  // namespace ksys::gfx
