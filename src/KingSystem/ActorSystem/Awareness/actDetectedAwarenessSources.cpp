#include "KingSystem/ActorSystem/Awareness/actDetectedAwarenessSources.h"

namespace ksys::act {

DetectedAwarenessSources::DetectedAwarenessSources() = default;

DetectedAwarenessSources::~DetectedAwarenessSources() {
    freeBuffer();
}

void DetectedAwarenessSources::finalize() {
    freeBuffer();
}

bool DetectedAwarenessSources::init(s32 num_max, sead::Heap* heap) {
    allocBuffer(num_max, heap);
    return isBufferReady();
}

void DetectedAwarenessSources::sub_7100D78E2C() {}

DetectedAwarenessSource* DetectedAwarenessSources::get(s32 index) const {
    return at(index);
}

void DetectedAwarenessSources::add(AwarenessSource* source, const sead::Vector3f& a2,
                                   const sead::Matrix34f& mtx, const sead::Vector3f& velocity,
                                   s32 a5, f32 a6, f32 distance) {
    DetectedAwarenessSource detected_source;
    detected_source.source = *source;
    detected_source._88 = a2;
    detected_source.mtx = mtx;
    detected_source.velocity = velocity;
    detected_source._a0 = a5;
    detected_source._a4 = a6;
    detected_source.mDistanceMaybe = distance;
    addSorted(detected_source);
}

// NON_MATCHING: the binary search
void DetectedAwarenessSources::addSorted(DetectedAwarenessSource& source) {
    for (s32 i = 0, n = size(); i < n; ++i) {
        if (source.source.isSameActor(&at(i)->source)) {
            if (!(source.mDistanceMaybe < unsafeAt(i)->mDistanceMaybe))
                return;
            erase(i);
            break;
        }
    }

    if (isFull())
        erase(size() - 1);

    if (isEmpty()) {
        if (!isFull())
            insert(0, source);
        return;
    }

    const f32 distance = source.mDistanceMaybe;
    s32 a = 0;
    s32 b = size() - 1;
    s32 pos = 0;
    while (a <= b) {
        pos = (a + b) / 2;
        if (unsafeAt(pos)->mDistanceMaybe < distance)
            a = pos + 1;
        else if (unsafeAt(pos)->mDistanceMaybe > distance)
            b = pos - 1;
        else
            break;
    }
    if (unsafeAt(pos)->mDistanceMaybe < distance)
        ++pos;

    if (checkInsert(pos, 1))
        insert(pos, source);
}

}  // namespace ksys::act
