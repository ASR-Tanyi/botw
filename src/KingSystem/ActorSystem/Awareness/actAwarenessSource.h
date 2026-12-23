#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AITerror;
class Actor;

// TODO: incomplete
class AwarenessSourceBase {
    SEAD_RTTI_BASE(AwarenessSourceBase)
public:
    virtual ~AwarenessSourceBase();
};

// TODO: incomplete
class AwarenessSource : public AwarenessSourceBase {
    SEAD_RTTI_OVERRIDE(AwarenessSource, AwarenessSourceBase)
public:
    explicit AwarenessSource(Actor* actor);
    ~AwarenessSource() override;

    void setLevel(s32 type, f32 level);
    void addLevel(s32 type, f32 level, u32 layer_mask) {
        if (type == 2) {
            setLevel(2, level);
            _3c |= layer_mask;
        } else {
            setLevel(type, level);
            _38 |= u8(layer_mask);
        }
        _40 = -1;
    }
    void reset();

    BaseProcLink mActorLink;
    sead::SafeArray<f32, 4> mLevels;
    sead::SafeArray<f32, 4> _28;
    u16 _38;
    s32 _3c;
    s32 _40;
    f32 _44;
    f32 _48;
    f32 _4c;
    u16 _50;
};
KSYS_CHECK_SIZE_NX150(AwarenessSource, 0x58);

// TODO: incomplete
class AwarenessSourceHolder {
public:
    virtual ~AwarenessSourceHolder();

    void addTerror(AITerror* terror);
    void removeTerror(AITerror* terror);

private:
    AITerror* mFirstTerror = nullptr;
};

}  // namespace ksys::act
