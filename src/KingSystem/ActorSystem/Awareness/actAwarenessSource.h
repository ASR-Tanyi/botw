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

class AwarenessSourceBase {
    SEAD_RTTI_BASE(AwarenessSourceBase)
public:
    virtual ~AwarenessSourceBase() { ; }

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
    /// Clears the levels and the flags that have to be requested again every frame.
    virtual void clearRequests(Actor* actor) {}
    /// Makes the source detectable if it has any level.
    virtual void update(Actor* actor) {}
    virtual f32 getRadius() { return -1.0f; }
    /// @return false if the source does not have the same type.
    virtual bool copyFrom(AwarenessSourceBase* other) = 0;
    virtual void reset() = 0;
    virtual bool isSameActor(AwarenessSourceBase* other) = 0;
    virtual f32 getLevel(s32 type) = 0;
    virtual void m18() = 0;
};

class AwarenessSource : public AwarenessSourceBase {
    SEAD_RTTI_OVERRIDE(AwarenessSource, AwarenessSourceBase)
public:
    AwarenessSource();
    explicit AwarenessSource(Actor* actor);
    ~AwarenessSource() final;
    AwarenessSource& operator=(AwarenessSource& other) {
        copyFrom(&other);
        return *this;
    }

    f32 getScaledLevel(s32 type) override;
    bool checkFlag(s32 bit) override;
    const sead::BitFlag16* getFlags() override;
    bool getPos(sead::Vector3f* pos) override;
    bool getVelocity(sead::Vector3f* velocity) override;
    void requestLevel(s32 type, f32 level) override;
    void setFlag(s32 bit, bool on) override;
    void clearRequests(Actor* actor) override;
    void update(Actor* actor) override;
    f32 getRadius() override { return mRadius; }
    bool copyFrom(AwarenessSourceBase* other) override;
    void reset() override;
    bool isSameActor(AwarenessSourceBase* other) override;
    f32 getLevel(s32 type) override { return mLevels[type]; }
    void m18() override {}

    void setLevel(s32 type, f32 level);
    void addLevel(s32 type, f32 level, u32 layer_mask) {
        if (type == 2) {
            setLevel(2, level);
            _3c.set(layer_mask);
        } else {
            setLevel(type, level);
            mFlags.set(u8(layer_mask));
        }
        _40.setDirect(-1);
    }

    BaseProcLink* getActorLink() { return &mActorLink; }

    s32 getPriority() const { return _48; }
    bool checkFlags44(u32 mask) const { return _44.isOn(mask); }
    void setRadius(f32 radius) { mRadius = radius; }
    void setDisabled(bool disabled) { mIsDisabled = disabled; }
    bool isDisabled() const { return mIsDisabled; }

    BaseProcLink mActorLink;
    sead::SafeArray<f32, 4> mLevels;
    sead::SafeArray<f32, 4> mLevelScales;
    sead::BitFlag16 mFlags;
    sead::BitFlag32 _3c;
    sead::BitFlag32 _40;
    sead::BitFlag32 _44;
    s32 _48 = 0;
    f32 mRadius = -1.0;
    bool mIsDisabled = false;
    bool _51 = false;

private:
    /// @return whether the source can still be seen.
    bool processRequests(Actor* actor);
};
KSYS_CHECK_SIZE_NX150(AwarenessSource, 0x58);

/// Holds the main awareness source of an actor and any number of terrors.
class AwarenessSourceHolderBase {
    SEAD_RTTI_BASE(AwarenessSourceHolderBase)
public:
    virtual ~AwarenessSourceHolderBase();

    virtual u16 getFlags() { return getSource()->getFlags()->getDirect(); }
    virtual void clearRequests(Actor* actor) { getSource()->clearRequests(actor); }
    virtual void update(Actor* actor);
    virtual void reset() { getSource()->reset(); }
    virtual AwarenessSourceBase* getSource() = 0;

    void addTerror(AITerror* terror);
    void removeTerror(AITerror* terror);

private:
    AITerror* mFirstTerror = nullptr;
};
KSYS_CHECK_SIZE_NX150(AwarenessSourceHolderBase, 0x10);

// FIXME: figure out what this is
class AwarenessSourceHolderInterface {
public:
    virtual ~AwarenessSourceHolderInterface() = default;
};

class AwarenessSourceHolder : public AwarenessSourceHolderBase,
                              public AwarenessSourceHolderInterface {
    SEAD_RTTI_OVERRIDE(AwarenessSourceHolder, AwarenessSourceHolderBase)
public:
    explicit AwarenessSourceHolder(Actor* actor) : mSource(actor), mActor(actor) {}
    ~AwarenessSourceHolder() override;

    void clearRequests(Actor* actor) override;
    void update(Actor* actor) override;
    AwarenessSourceBase* getSource() override { return &mSource; }

    bool init();

    void setDisabled(bool disabled) { mSource.setDisabled(disabled); }
    bool isDisabled() const { return mSource.isDisabled(); }
    void requestLevel(s32 type, f32 level, u32 layer_mask) {
        AwarenessSourceBase* source = &mSource;
        source->requestLevel(type, level);
        mSource._3c.set(layer_mask);
    }

private:
    /* 0x18 */ AwarenessSource mSource;
    /* 0x70 */ Actor* mActor;
    /* 0x78 */ bool _78 = false;
    /* 0x79 */ bool _79 = false;
};
KSYS_CHECK_SIZE_NX150(AwarenessSourceHolder, 0x80);

}  // namespace ksys::act
