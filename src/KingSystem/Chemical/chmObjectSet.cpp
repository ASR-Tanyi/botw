#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Chemical/chmSystem.h"

namespace ksys::chm {

ObjectSet::ObjectSet() = default;

ObjectSet::~ObjectSet() {
    System::notifyDebugMaybe(this);
    finalize(false);
    mBodies.freeBuffer();
    mExtraBodies.freeBuffer();
    mNumExtraObjects = 0;
}

bool ObjectSet::finalize(bool immediately) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    System::notifyDebugMaybe(this);
    bool finalized = true;
    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* body = getBody(i))
            finalized &= body->finalize(immediately);
    }
    return finalized;
}

Body* ObjectSet::getBody(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (getNumObjects() <= 0)
        return nullptr;
    if (idx < mBodies.size())
        return &mBodies[idx];
    return &mExtraBodies[idx - mBodies.size()];
}

void ObjectSet::init(phys::InstanceSet* physics, const Root* root, act::Actor* actor,
                     sead::Heap* heap) {
    const IRoot* base_root = root;
    mRoot = base_root;
    if (mRoot->getNumShapes() != 0)
        mBodies.tryAllocBuffer(mRoot->getNumShapes(), heap);

    _68 = 0;
    _6c = 0;
    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* body = getBody(i);
        if (!body)
            continue;
        body->init(i, base_root, physics, actor, heap);
        if (_6c == 0 && !root->isRigidAttribute13Set(i))
            _6c = body->getObject()->getId();
    }
    sub_7100E38588(_6c);
}

void ObjectSet::initForRigidBody(const IRoot* root, phys::RigidBody* rigid_body,
                                 world::ChemicalMgr* mgr, sead::Heap* heap) {
    mRoot = root;
    if (root->getNumShapes() != 0)
        mBodies.tryAllocBuffer(mRoot->getNumShapes(), heap);

    _68 = 0;
    _6c = 0;
    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* body = getBody(i);
        if (!body)
            continue;
        body->initForRigidBody(i, root, rigid_body, nullptr, heap, mgr);
        if (_6c == 0 && !root->isRigidAttribute13Set(i))
            _6c = body->getObject()->getId();
    }
    sub_7100E38588(_6c);
}

void ObjectSet::addToWorld(World* world) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    System::notifyDebugMaybe(this);
    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* object = getObject(i))
            object->addToWorld(world);
    }
}

act::Chemical* ObjectSet::getObject(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    auto* body = getBody(idx);
    return body ? body->getObject() : nullptr;
}

void ObjectSet::requestRemoveFromWorld() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    System::notifyDebugMaybe(this);
    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* object = getObject(i))
            object->requestRemoveFromWorld();
    }
}

void ObjectSet::allocExtraBodies(s32 num, sead::Heap* heap) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    mNumExtraObjects = 0;
    mExtraBodies.tryAllocBuffer(num, heap);
}

void ObjectSet::freeExtraBodies() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (u32 i = 0; i < mNumExtraObjects; ++i)
        mExtraBodies[i].finalize(true);
    mNumExtraObjects = 0;
    mExtraBodies.freeBuffer();
}

void ObjectSet::addExtraBody(s32 idx, phys::RigidBody* rigid_body, act::Actor* actor, World* world,
                             EnvInfo* env_info, sead::Heap* heap) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (mNumExtraObjects == mExtraBodies.size())
        return;

    auto* body = mExtraBodies.get(mNumExtraObjects);
    ++mNumExtraObjects;
    body->initForRigidBody(idx, mRoot, rigid_body, actor, heap, nullptr);
    sub_7100E38588(_6c);
    body->getObject()->addToWorld(world);
    body->getObject()->setEnvInfo(env_info);
}

void ObjectSet::setUserTag(phys::UserTag* tag) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* body = getBody(i))
            body->setUserTag(tag);
    }
}

void ObjectSet::resetBurnTimes() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* body = getBody(i);
        if (!body)
            continue;

        auto* root = body->getRoot();
        if (!root)
            continue;

        const s32 idx = body->getIdx();
        if (root->rigidHasBurnOutTime(idx)) {
            const f32 time = root->getRigidBurnOutTime(idx);
            getObject(i)->setBurnTime(time);
        }
    }
}

void ObjectSet::setEnvInfo(EnvInfo* env_info) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* body = getBody(i))
            body->getObject()->setEnvInfo(env_info);
    }
}

const Body* ObjectSet::getBody(s32 idx) const {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (getNumObjects() <= 0)
        return nullptr;
    if (idx < mBodies.size())
        return &mBodies[idx];
    return &mExtraBodies[idx - mBodies.size()];
}

const act::Chemical* ObjectSet::getObject(s32 idx) const {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    auto* body = getBody(idx);
    return body ? body->getObject() : nullptr;
}

act::Chemical* ObjectSet::getExtraObject(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (idx < 0 || idx >= mExtraBodies.size())
        return nullptr;
    return mExtraBodies[idx].getObject();
}

const act::Chemical* ObjectSet::getExtraObject(s32 idx) const {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (idx < 0 || idx >= mExtraBodies.size())
        return nullptr;
    return mExtraBodies[idx].getObject();
}

act::Chemical* ObjectSet::findObject(const sead::SafeString& shape_name) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    const s32 idx = findObjectIdx(shape_name);
    if (idx == -1)
        return nullptr;
    return getObject(idx);
}

s32 ObjectSet::findObjectIdx(const sead::SafeString& shape_name) const {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* body = getBody(i);
        if (!body)
            continue;
        if (body->getObject()->getShape()->getName() == shape_name)
            return i;
    }
    return -1;
}

// NON_MATCHING: branching
bool ObjectSet::hasRigidBody(const phys::RigidBody* rigid_body, s32 idx) const {
    if (idx < 0 || idx >= getNumObjects())
        return false;

    const auto* body = idx < mBodies.size() ? &mBodies[idx] : &mExtraBodies[idx - mBodies.size()];
    if (!body)
        return false;
    return body->hasRigidBody(rigid_body);
}

void ObjectSet::sub_7100E38588(s32 x) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    _68 = x;
    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* body = getBody(i);
        if (!body)
            continue;
        auto* object = getObject(i);
        if (!object)
            continue;
        if (!mRoot->isRigidAttribute13Set(body->getIdx()))
            object->sub_7100D8EAB4(x);
    }
}

void ObjectSet::sub_7100E38724(f32 value) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (!getBody(i))
            continue;
        if (auto* object = getObject(i))
            object->setC4(value);
    }
}

void ObjectSet::sub_7100E3889C(bool on) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* object = getObject(i))
            object->getFlagsC().change(0x200, on);
    }
}

void ObjectSet::sub_7100E38A78(bool on) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* object = getObject(i))
            object->getFlagsC().change(0x400, on);
    }
}

// NON_MATCHING: some conditions are different (size <= 0 instead of size < 1)
void ObjectSet::sub_7100E38C54(act::Actor* actor, bool on) {
    _48.change(2, on);

    if (!actor) {
        sub_7100E38588(_6c);
        sub_7100E3889C(false);
        sub_7100E38A78(false);
        for (s32 i = 0; i < getNumObjects(); ++i) {
            getObject(i)->getFlagsC().reset(0x20000);
            getObject(i)->getFlagsC().reset(0x40000);
        }
        return;
    }

    auto* other = actor->getChemical();
    bool flag200 = false;
    bool flag400 = false;
    if (other) {
        sub_7100E38588(other->get68());
        if (actor->getChemicalStuff()) {
            flag200 = actor->getChemicalStuff()->isMaterialAttribute20000Set();
            flag400 = actor->getChemicalStuff()->checkFlagsBC(0x300);
        }
    } else {
        sub_7100E38588(_6c);
    }
    sub_7100E3889C(flag200);
    sub_7100E38A78(flag400);

    bool flag20000 = false;
    bool flag40000 = false;
    if (other && other->getNumObjects() > 0) {
        flag20000 = other->getObject(0)->getFlagsC().isOn(0x28000);
        flag40000 = other->getObject(0)->getFlagsC().isOn(0x50000);
    }
    for (s32 i = 0; i < getNumObjects(); ++i) {
        getObject(i)->getFlagsC().change(0x20000, flag20000);
        getObject(i)->getFlagsC().change(0x40000, flag40000);
    }
}

bool ObjectSet::sub_7100E392FC() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (mBodies.size() < 1)
        return true;

    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* object = getObject(i);
        if (!object || !object->isFlag2Set())
            continue;
        if (!object->sub_7100D91898())
            return false;
    }
    return true;
}

// NON_MATCHING: the end of the loop is different
bool ObjectSet::isBurntOutMaybe() {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (mBodies.size() < 1)
        return false;

    bool burnt_out = false;
    for (s32 i = 0; i < getNumObjects(); ++i) {
        auto* body = getBody(i);
        if (!body)
            continue;

        auto* object = getObject(i);
        if (!object)
            continue;

        if (!body->isRigidAttribute4Set())
            continue;

        if (object->getC0() != act::Chemical::BurnOut) {
            burnt_out = false;
            break;
        }
        burnt_out = true;
    }
    return burnt_out;
}

void ObjectSet::sub_7100E39614(bool on) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* object = getObject(i))
            object->sub_7100D91098(on);
    }
}

void ObjectSet::setFlag400(bool on) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* body = getBody(i))
            body->setFlag400(on);
    }
}

void ObjectSet::stopEffects() {
    for (s32 i = 0; i < getNumObjects(); ++i) {
        if (auto* body = getBody(i))
            body->stopEffects();
    }
}

}  // namespace ksys::chm
