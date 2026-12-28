#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {

/// A sheath or a quiver, for instance.
// TODO: incomplete
class OptionalWeapon : public Actor {
    SEAD_RTTI_OVERRIDE(OptionalWeapon, Actor)
public:
    explicit OptionalWeapon(const CreateArg& arg);
    ~OptionalWeapon() override;

    // FIXME: figure out what this does
    // 0x0000007100ef1adc
    void sub_7100EF1ADC();

    void set94c(bool value) { _94c = value; }

private:
    /* 0x83c */ u8 _83c[0x94c - 0x83c];
    /* 0x94c */ bool _94c;
};

}  // namespace ksys::act
