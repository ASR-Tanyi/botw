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
    BoneHandleBase();
    virtual ~BoneHandleBase() { ; }

    virtual void applyMaybe(gsys::Model* model) = 0;
    virtual bool search(gsys::Model* model) = 0;
    virtual gsys::BoneAccessKey* getKey() = 0;

protected:
    bool mIsBound = false;
    bool _9 = false;
    BoneHandleBase* mPrev = nullptr;
    BoneHandleBase* mNext = nullptr;
};
KSYS_CHECK_SIZE_NX150(BoneHandleBase, 0x20);

}  // namespace ksys::act
