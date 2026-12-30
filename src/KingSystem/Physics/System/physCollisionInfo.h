#pragma once

#include <container/seadOffsetList.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadNamable.h>
#include <prim/seadSafeString.h>
#include <thread/seadMutex.h>
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class RigidBody;

struct CollidingBodies {
    RigidBody* bodies[2];
    sead::ListNode list_node;

    static constexpr size_t getListNodeOffset() { return offsetof(CollidingBodies, list_node); }
};

class CollisionInfoBase {
public:
    CollisionInfoBase() = default;
    virtual ~CollisionInfoBase() = default;

    /// Does nothing in release builds.
    void setDebugOwnerName([[maybe_unused]] const char* name) {}

    sead::BitFlag32& getLayerMask(ContactLayerType layer_type);
    const sead::BitFlag32& getLayerMask(ContactLayerType layer_type) const;

    void enableLayer(ContactLayer layer);
    void disableLayer(ContactLayer layer);
    bool isLayerEnabled(ContactLayer layer) const;

    void lock();
    void unlock();

private:
    // One layer mask for layer type (entity/sensor).
    sead::SafeArray<sead::BitFlag32, 2> mLayerMasks;
    sead::Mutex mMutex{nullptr,
                       sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};
};

class CollisionInfo : public CollisionInfoBase, public sead::INamable {
public:
    /// Keeps the collision info locked for as long as the iterator exists.
    class Iterator {
    public:
        Iterator() = default;
        explicit Iterator(CollisionInfo* info)
            : mInfo(info), mBodies(info->mCollidingBodies.front()) {
            mInfo->lock();
        }
        Iterator(const Iterator& other) : mInfo(other.mInfo), mBodies(other.mBodies) {
            if (mInfo)
                mInfo->lock();
        }
        Iterator& operator=(const Iterator&) = delete;
        ~Iterator() {
            if (mInfo)
                mInfo->unlock();
        }

        Iterator& operator++() {
            mBodies = mInfo->mCollidingBodies.next(mBodies);
            return *this;
        }

        bool isValid() const { return mBodies != nullptr; }

        const CollidingBodies& operator*() const { return *mBodies; }
        const CollidingBodies* operator->() const { return mBodies; }

        friend bool operator==(const Iterator& lhs, const Iterator& rhs) {
            return lhs.mBodies == rhs.mBodies;
        }
        friend bool operator!=(const Iterator& lhs, const Iterator& rhs) {
            return !operator==(lhs, rhs);
        }

    private:
        CollisionInfo* mInfo = nullptr;
        CollidingBodies* mBodies = nullptr;
    };

    static CollisionInfo* make(sead::Heap* heap, const sead::SafeString& name);
    static void free(CollisionInfo* info);

    explicit CollisionInfo(const sead::SafeString& name);
    ~CollisionInfo() override;

    sead::OffsetList<CollidingBodies>& getCollidingBodies() { return mCollidingBodies; }
    const sead::OffsetList<CollidingBodies>& getCollidingBodies() const { return mCollidingBodies; }

    Iterator begin() { return Iterator(this); }
    Iterator end() { return {}; }

    bool isLinked() const { return mListNode.isLinked(); }
    static constexpr size_t getListNodeOffset() { return offsetof(CollisionInfo, mListNode); }

private:
    sead::OffsetList<CollidingBodies> mCollidingBodies;
    sead::ListNode mListNode;
};

inline sead::BitFlag32& CollisionInfoBase::getLayerMask(ContactLayerType layer_type) {
    return mLayerMasks[int(layer_type)];
}

inline const sead::BitFlag32& CollisionInfoBase::getLayerMask(ContactLayerType layer_type) const {
    return mLayerMasks[int(layer_type)];
}

inline void CollisionInfoBase::enableLayer(ContactLayer layer) {
    const u32 mask = makeContactLayerMask(layer);
    getLayerMask(getContactLayerType(layer)).set(mask);
}

inline void CollisionInfoBase::disableLayer(ContactLayer layer) {
    getLayerMask(getContactLayerType(layer)).resetBit(getContactLayerBaseRelativeValue(layer));
}

inline bool CollisionInfoBase::isLayerEnabled(ContactLayer layer) const {
    const auto& mask = getLayerMask(getContactLayerType(layer));
    return mask.isOnBit(getContactLayerBaseRelativeValue(layer));
}

inline void CollisionInfoBase::lock() {
    mMutex.lock();
}

inline void CollisionInfoBase::unlock() {
    mMutex.unlock();
}

}  // namespace ksys::phys
