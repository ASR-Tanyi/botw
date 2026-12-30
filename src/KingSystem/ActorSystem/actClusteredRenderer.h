#pragma once

#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Information about an object that is drawn by the clustered renderer.
struct ClusteredObject {
    /* 0x00 */ sead::SafeString name;
    /* 0x10 */ void* _10;
    /* 0x18 */ void* _18;
    /* 0x20 */ sead::Vector3f pos;
    /* 0x2c */ f32 scale;
    /* 0x30 */ sead::Matrix34f mtx;
    /* 0x60 */ sead::BoundBox3f aabb;
    /* 0x78 */ void* _78;
    /* 0x80 */ bool visible;
};
KSYS_CHECK_SIZE_NX150(ClusteredObject, 0x88);

using ClusteredObjectCallback = sead::IDelegate1R<const ClusteredObject*, bool>;

class ClusteredRenderer {
public:
    void startThread();

    /// Shows or hides the objects that are close to a position.
    /// @param callback  Optional. Returns whether the object should be changed.
    /// @return the number of objects that have been changed.
    // 0x000000710124929c
    s32 setObjectsVisible(const sead::Vector3f& pos, f32 radius, bool visible,
                          ClusteredObjectCallback* callback);
    /// Calls a function for each object until it returns false.
    /// @param check_distance  Whether objects that are too far from the position are skipped.
    // 0x00000071012497f8
    void forEachObject(const sead::Vector3f& pos, f32 radius, bool check_distance,
                       ClusteredObjectCallback* callback);
};

}  // namespace ksys::act
