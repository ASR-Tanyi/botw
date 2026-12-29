#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmElementInstance.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::chm {

void ElementBase::emit(const ElementCreateArg& arg, World* world) {
    if (arg.name.isEmpty() || arg.name == "----")
        return;

    if (!System::instance())
        return;

    auto* heap = System::instance()->getHeap();
    if (!heap)
        return;

    auto* instance = new (heap, std::nothrow_t()) ElementInstance;
    if (!instance)
        return;

    instance->init(arg, world);
    setInstance(instance);

    if (!init(arg, mHeap) || !world->requestAddElement(instance)) {
        resetInstance();
        instance->onDelete();
        delete instance;
    }
}

s32 ElementBase::m25() const {
    return mInstance ? mInstance->get78() : 0;
}

f32 ElementBase::getWind(sead::Vector3f* direction, const sead::Vector3f& pos,
                         const act::Chemical* object) const {
    *direction = mInstance->getDirection();
    return mInstance->getWindSpeed();
}

f32 ElementBase::getTemperature(f32* rate, const sead::Vector3f& pos,
                                const act::Chemical* object) const {
    *rate = 1.0f;
    return mInstance->getTemperature();
}

f32 ElementBase::getShockWave(sead::Vector3f* direction, const sead::Vector3f& pos,
                              const act::Chemical* object, f32 radius) const {
    *direction = mInstance->getDirection();
    return mInstance->getShockWaveSpeed();
}

f32 ElementBase::m16(const act::Chemical* object) const {
    if (mInstance && mInstance->getOwner())
        return mInstance->getOwner()->getBurnRatioMaybe();
    return 1.0f;
}

f32 ElementBase::getWettingRate() const {
    return mInstance ? mInstance->getWettingRate() : 0.0f;
}

}  // namespace ksys::chm
