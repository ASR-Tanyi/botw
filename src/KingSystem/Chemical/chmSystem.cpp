#include "KingSystem/Chemical/chmSystem.h"
#include <heap/seadExpHeap.h>
#include <thread/seadThread.h>
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::chm {

SEAD_SINGLETON_DISPOSER_IMPL(System)

System::~System() {
    mWorlds.freeBuffer();
    SystemConfig::deleteInstance();
}

void System::init(sead::Heap* heap) {
    SystemConfig::createInstance(heap);
    SystemConfig::instance()->init(heap);
    mWorlds.allocBuffer(8, heap);
    mHeap = sead::ExpHeap::create(0x300000, "chm::System", heap, 8,
                                  sead::Heap::cHeapDirection_Forward, true);
}

void System::preCalc() {
    if (_85 != 0)
        notifyDebugMaybe(this);

    for (auto& world : mWorlds)
        world.preCalc();
}

void System::calcObjects() {
    if (_85 != 0)
        notifyDebugMaybe(this);

    for (auto& world : mWorlds)
        world.calcObjects();
}

void System::calcElements() {
    if (_85 != 0)
        notifyDebugMaybe(this);

    for (auto& world : mWorlds)
        world.calcElements();
}

void System::updateObjects(f32 start, f32 end) {
    if (start == 0.0f && _85 != 0) {
        sead::ScopedLock<sead::CriticalSection> lock(&_88);
        notifyDebugMaybe(this);
        if (_85 != 0)
            --_85;
    }

    for (auto& world : mWorlds)
        world.updateObjects(start, end);

    if (end == 1.0f && _85 != 0) {
        sead::ScopedLock<sead::CriticalSection> lock(&_88);
        notifyDebugMaybe(this);
        if (_85 != 0)
            --_85;
    }
}

void System::draw(agl::DrawContext* context) {
    for (auto& world : mWorlds)
        world.draw(context);
}

void System::addWorld(World* world) {
    mWorlds.pushBack(world);
}

void System::removeWorld(World* world) {
    s32 idx = 0;
    for (auto& it : mWorlds) {
        if (&it == world) {
            mWorlds.erase(idx);
            break;
        }
        ++idx;
    }
}

u32 System::issueId() {
    return mNextId++;
}

}  // namespace ksys::chm
