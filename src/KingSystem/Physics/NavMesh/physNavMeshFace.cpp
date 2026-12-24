#include "KingSystem/Physics/NavMesh/physNavMeshFace.h"

namespace ksys::phys {

NavMeshFace::NavMeshFace() = default;

NavMeshFace::NavMeshFace(void* a1, u32 face_key, NavMeshRefCounter* ref_counter)
    : _0(a1), mFaceKey(face_key), mRefCounter(ref_counter) {
    if (mRefCounter)
        mRefCounter->addRef();
}

NavMeshFace& NavMeshFace::operator=(const NavMeshFace& other) {
    if (mRefCounter)
        mRefCounter->release();

    _0 = other._0;
    mFaceKey = other.mFaceKey;
    mRefCounter = other.mRefCounter;

    if (mRefCounter)
        mRefCounter->addRef();
    return *this;
}

NavMeshFace::~NavMeshFace() {
    if (mRefCounter)
        mRefCounter->release();
}

bool NavMeshFace::isValid() const {
    return _0 && mFaceKey != cInvalidFaceKey;
}

}  // namespace ksys::phys
