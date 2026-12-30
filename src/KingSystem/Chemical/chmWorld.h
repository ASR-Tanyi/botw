#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadExpHeap.h>
#include <hostio/seadHostIONode.h>
#include <limits>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Utils/Container/LockFreeQueue.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
}

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

struct ElementCreateArg;
class ElementBase;
class ElementInstance;

class IElementFactory {
public:
    virtual ~IElementFactory() { ; }
    virtual ElementBase* create(const ElementCreateArg& arg) = 0;
    virtual void m3(const sead::Vector3f& pos) = 0;
    virtual void m4(const sead::Vector3f& pos, f32 a) = 0;
};

/// Manages chemical objects and elements.
class World : public sead::hostio::Node {
public:
    struct InitArg {
        InitArg();

        s32 max_num_objects = 0x400;
        s32 max_num_elements = 0x400;
        /// Name of the SystemConfig::World entry
        sead::SafeString config_name = sead::SafeString::cEmptyString;
        IElementFactory* element_factory = nullptr;
    };

    World();
    virtual ~World();

    /// Creates a world and adds it to the system.
    static World* create(const InitArg& arg, sead::Heap* heap);
    void init(const InitArg& arg, sead::Heap* heap);
    void destroy();

    // These parameters are set by the SystemConfig. They are shared by all worlds.
    f32 getHeatTransferSpeedRate() const;
    f32 getFireHeatTransferSpeedRate() const;
    f32 getConductionSpeedRate() const;
    f32 getFireExtraRadius() const;
    f32 getPlayerFireMargin() const;
    f32 getElectricityExtraRadiusRate() const;
    f32 getElectricWaterExtraRadiusRate() const;
    f32 getMinIceSize() const;
    // 0x0000007100d9a02c
    f32 sub_7100D9A02C() const;
    // 0x0000007100d9a068
    f32 sub_7100D9A068() const;
    f32 getBurnSpeedRate() const;
    f32 getEvaporationSpeedRate() const;
    f32 getIceHeatCheatThreshold() const;
    f32 getIceHeatCheatRate() const;
    f32 getIceMeltRatioEnvTemp() const;
    f32 getIceMeltRatioWarmAir() const;
    f32 getIceMeltRatioFire() const;
    f32 getIceMeltRatioFire2() const;
    f32 getWindLiftRate() const;
    f32 getCharacterIgnitionCount() const;
    f32 getObjectIgnitionCount() const;
    f32 getOffensiveRigidRadius() const;
    // 0x0000007100d9a1b8
    f32 sub_7100D9A1B8() const;
    // 0x0000007100d9a1c4
    s32 getFireLevelMaybe() const;

    void updateObjectsFromEnv();
    void resetObjects();
    /// Removes all objects and elements.
    void clear();

    ElementInstance* createElement(const ElementCreateArg& arg);

    /// Creates an element that has its own heap.
    /// @return null if there is not enough memory or if the element could not be added to the
    /// world.
    template <typename T>
    T* createElement(const typename T::CreateArg& arg);

    void requestLightning(sead::Vector3f pos, f32 a, f32 b, f32 c, f32 d, bool flag);
    void requestLightningStrike(sead::Vector3f pos, f32 a, f32 b, f32 c, bool flag);
    void sub_7100D9AE24(sead::Vector3f pos);
    void sub_7100D9AE40(sead::Vector3f pos);
    void sub_7100D9AE5C();

    ElementInstance* getElement(s32 idx) const;
    s32 getNumElements() const;
    /// @param[out] active  Whether the element affects objects from a distance. If this is false,
    ///                     the position and the radius are not written.
    bool getElementInfoWithLock(sead::Vector3f* pos, f32* radius, bool* active, s32 idx);
    bool getElementInfo(sead::Vector3f* pos, f32* radius, bool* active, s32 idx) const;

    // 0x0000007100d9cef8
    /// Prints the status of all objects and elements. This only does something once.
    void printStatus();

    void nullsub_3809(const sead::Vector3f& pos);

    /// Requests the element to be added to this world.
    bool requestAddElement(ElementInstance* element);
    /// Requests the object to be added to this world.
    bool requestAddObject(act::Chemical* object);
    void removeObject(act::Chemical* object);

    void preCalc();
    void calcObjects();
    // 0x0000007100d9bbc4
    void calcElements();
    // 0x0000007100d9c0cc
    void calcLightning();
    void updateObjects(f32 start, f32 end);
    // 0x0000007100d9d154
    void draw(agl::DrawContext* context);

    /// @return whether lightning can strike the object.
    bool canBeStruckByLightning(const act::Chemical* object, const sead::Vector3f& pos,
                                bool requested) const;
    // 0x0000007100d9cb54
    bool isDebugTargetMaybe(const act::Chemical* object) const;
    // 0x0000007100d9d520
    bool sub_7100D9D520() const;

    const sead::BitFlag32& getFlags() const { return mFlags; }
    const sead::Vector3f& get17c() const { return _17c; }
    const sead::Vector3f& get188() const { return _188; }
    f32 sub_7100D9A1AC() const;
    const sead::PtrArray<ElementInstance>& getElements() const { return mElements; }
    s32 get270() const { return _270; }
    s32 getNumElements(s32 type) const { return mNumElementsPerType[type]; }
    s32 getNumConductors() const { return mNumConductors; }
    const sead::Vector3f& getConductorPos(s32 idx) const { return mConductors[idx].pos; }
    bool getConductorFlag(s32 idx) const { return mConductors[idx].flag; }
    act::Chemical* getLightningStrikeTarget() const { return mLightningStrikeTarget; }
    bool isLightningStrikeEnabled() const { return mLightningStrikeEnabled; }

private:
    struct Conductor {
        sead::Vector3f pos;
        bool flag;
    };

    /// A position that is invalid by default.
    struct LightningStrikePos : sead::Vector3f {
        LightningStrikePos() { x = std::numeric_limits<f32>::quiet_NaN(); }
    };

    bool hasObject(const act::Chemical* object) const;
    void addRequestedElements();
    static void deleteElement(ElementInstance* element);

    /* 0x008 */ sead::CriticalSection mElementCS;
    /* 0x048 */ sead::CriticalSection mObjectCS;
    /* 0x088 */ sead::CriticalSection mObjectQueueCS;
    /* 0x0c8 */ sead::BitFlag32 mFlags;
    /* 0x0cc */ u32 mDebugFlags = 0;
    /* 0x0d0 */ const SystemConfig::World* mConfig = nullptr;
    /* 0x0d8 */ sead::PtrArray<act::Chemical> mObjects;
    /* 0x0e8 */ sead::PtrArray<act::Chemical> mTempObjects;
    /* 0x0f8 */ sead::PtrArray<ElementInstance> mElements;
    /* 0x108 */ sead::PtrArray<ElementInstance> mTempElements;
    /* 0x118 */ util::LockFreeQueue<act::Chemical> mObjectQueue;
    /* 0x130 */ util::LockFreeQueue<ElementInstance> mElementQueue;
    /* 0x148 */ util::LockFreeQueue<ElementInstance> mTempElementQueue;
    /* 0x160 */ u32 mUpdateIdx = 0;
    /// Some objects are only updated every n frames.
    /* 0x164 */ u32 mUpdateInterval = 2;
    /* 0x168 */ IElementFactory* mElementFactory = nullptr;
    /* 0x170 */ sead::Vector3f mLightningPos{0, 0, 0};
    /* 0x17c */ sead::Vector3f _17c{0, 0, 0};
    /* 0x188 */ sead::Vector3f _188;
    /* 0x194 */ f32 _194 = 0.0f;
    /* 0x198 */ bool mLightningStrikeEnabled = false;
    /* 0x19c */ s32 _19c = 0;
    /* 0x1a0 */ LightningStrikePos mLightningStrikePos;
    /* 0x1b0 */ act::Chemical* mLightningStrikeTarget = nullptr;
    /* 0x1b8 */ sead::SafeArray<u8, 20> mNumElementsPerType;
    /* 0x1cc */ sead::SafeArray<Conductor, 10> mConductors;
    /* 0x26c */ s32 mNumConductors = 0;
    /* 0x270 */ s32 _270 = 0;
    /* 0x274 */ f32 _274 = 10.0f;
    /* 0x278 */ f32 mDebugDrawScale = 0.75f;
    /* 0x27c */ u16 mDebugElementTypeMask = 0xffff;
    /* 0x280 */ sead::Vector3f mPlayerPos;
    /* 0x28c */ u32 mMaxElementHeapSize = 0;
};
KSYS_CHECK_SIZE_NX150(World, 0x290);

template <typename T>
inline T* World::createElement(const typename T::CreateArg& arg) {
    auto* system = System::instance();
    if (!system)
        return nullptr;

    auto* heap = system->getHeap();
    if (!heap)
        return nullptr;

    sead::ScopedLock<sead::CriticalSection> lock(system->getElementCS());

    auto* element_heap = sead::ExpHeap::tryCreate(0x2000, "ElementHolder", heap, sizeof(void*),
                                                  sead::Heap::cHeapDirection_Forward, true);
    if (!element_heap) {
        if (!system->isFlag4On())
            printStatus();
        return nullptr;
    }

    auto* element = new (heap, std::nothrow_t()) T(arg, element_heap);
    if (!element) {
        printStatus();
        element_heap->destroy();
        return nullptr;
    }

    if (mMaxElementHeapSize < element_heap->getSize())
        mMaxElementHeapSize = element_heap->getSize();

    if (!element->getInstance()) {
        printStatus();
        element->onDelete();
        delete element;
        return nullptr;
    }

    return element;
}

}  // namespace ksys::chm
