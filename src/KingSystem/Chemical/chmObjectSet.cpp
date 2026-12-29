#include "KingSystem/Chemical/chmObjectSet.h"

namespace ksys::chm {

Body* ObjectSet::getBody(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (getNumObjects() <= 0)
        return nullptr;
    if (idx < mBodies.size())
        return &mBodies[idx];
    return &mExtraBodies[idx - mBodies.size()];
}

act::Chemical* ObjectSet::getObject(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    auto* body = getBody(idx);
    return body ? body->getObject() : nullptr;
}

act::Chemical* ObjectSet::sub_7100E380FC(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (idx < 0 || idx >= mExtraBodies.size())
        return nullptr;
    return mExtraBodies[idx].getObject();
}

act::Chemical* ObjectSet::sub_7100E3816C(s32 idx) {
    sead::ScopedLock<sead::CriticalSection> lock(&mCS);

    if (idx < 0 || idx >= mExtraBodies.size())
        return nullptr;
    return mExtraBodies[idx].getObject();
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
