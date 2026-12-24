#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
struct BoneAccessKey;
}  // namespace gsys

namespace ksys::act {

class BoneHandleBase {
public:
    // Bound handles are stored in a linked list that is sorted by the model unit and the bone.

    static void applyAll(BoneHandleBase* list, gsys::Model* model);
    /// @param sorted Whether to use the order of the bones
    bool bind(BoneHandleBase** list, gsys::Model* model, bool sorted);
    bool unbind(BoneHandleBase** list);

    BoneHandleBase();
    virtual ~BoneHandleBase() { ; }

    virtual void applyMaybe(gsys::Model* model) = 0;
    virtual bool search(gsys::Model* model) = 0;
    virtual gsys::BoneAccessKey* getKey() = 0;

protected:
    bool mIsBound = false;
    bool mIsSorted = false;
    BoneHandleBase* mPrev = nullptr;
    BoneHandleBase* mNext = nullptr;
};
KSYS_CHECK_SIZE_NX150(BoneHandleBase, 0x20);

}  // namespace ksys::act
