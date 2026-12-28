#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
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

    // FIXME: figure out the remaining names, return types and parameters
    /// Returns the level multiplied by its scale and by a global factor.
    virtual f32 getScaledLevel(s32 type) = 0;
    virtual bool checkFlag(s32 bit) = 0;
    virtual const sead::BitFlag16* getFlags() = 0;
    /// @return false if the actor does not exist.
    virtual bool getPos(sead::Vector3f* pos) = 0;
    /// @return false if the actor does not exist.
    virtual bool getVelocity(sead::Vector3f* velocity) = 0;
    /// Noise and terror levels can only be raised.
    virtual void requestLevel(s32 type, f32 level) = 0;
    virtual void setFlag(s32 bit, bool on) = 0;
    virtual void m11() = 0;
    virtual void m12() = 0;
    virtual f32 m13() = 0;
    virtual void m14() = 0;
    virtual void reset() = 0;
    virtual bool isSameActor(AwarenessSourceBase* other) = 0;
    virtual f32 getLevel(s32 type) = 0;
    virtual void m18() = 0;
};

// TODO: incomplete
class AwarenessSource : public AwarenessSourceBase {
    SEAD_RTTI_OVERRIDE(AwarenessSource, AwarenessSourceBase)
public:
    explicit AwarenessSource(Actor* actor);
    ~AwarenessSource() final;

    f32 getScaledLevel(s32 type) override;
    bool checkFlag(s32 bit) override;
    const sead::BitFlag16* getFlags() override;
    bool getPos(sead::Vector3f* pos) override;
    bool getVelocity(sead::Vector3f* velocity) override;
    void requestLevel(s32 type, f32 level) override;
    void setFlag(s32 bit, bool on) override;
    void m11() override;
    void m12() override;
    f32 m13() override { return _4c; }
    void m14() override;
    void reset() override;
    bool isSameActor(AwarenessSourceBase* other) override;
    f32 getLevel(s32 type) override { return mLevels[type]; }
    void m18() override;

    void setLevel(s32 type, f32 level);
    void addLevel(s32 type, f32 level, u32 layer_mask) {
        if (type == 2) {
            setLevel(2, level);
            _3c |= layer_mask;
        } else {
            setLevel(type, level);
            mFlags.set(u8(layer_mask));
        }
        _40 = -1;
    }

    BaseProcLink* getActorLink() { return &mActorLink; }

    BaseProcLink mActorLink;
    sead::SafeArray<f32, 4> mLevels;
    sead::SafeArray<f32, 4> mLevelScales;
    sead::BitFlag16 mFlags;
    s32 _3c;
    s32 _40;
    f32 _44;
    f32 _48;
    f32 _4c;
    bool _50;
    bool _51;
};
KSYS_CHECK_SIZE_NX150(AwarenessSource, 0x58);

// TODO: incomplete
class AwarenessSourceHolder {
    SEAD_RTTI_BASE(AwarenessSourceHolder)
public:
    virtual ~AwarenessSourceHolder();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual AwarenessSource* getSource();

    void addTerror(AITerror* terror);
    void removeTerror(AITerror* terror);

    void setDisabledMaybe(bool disabled) { mIsDisabledMaybe = disabled; }

private:
    AITerror* mFirstTerror = nullptr;
    /* 0x10 */ u8 _10[0x68 - 0x10];
    /* 0x68 */ bool mIsDisabledMaybe;
};

}  // namespace ksys::act
