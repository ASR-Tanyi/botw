#pragma once

#include <gfx/seadColor.h>
#include "Game/Actor/actArmorBase.h"

namespace uking::act {

class Armor : public ArmorBase {
    SEAD_RTTI_OVERRIDE(Armor, ArmorBase)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit Armor(const CreateArg& arg) : ArmorBase(arg) {}

    bool handleActorMessage(const ksys::Message* message) override;
    void syncWithWearer() override;

private:
    IsSpecialJobTypeResult isSpecialJobType_(ksys::act::JobType type) override;

    /* 0x9a8 */ f32 mChemicalIceRatio = 0.0f;
    /* 0x9ac */ sead::Color4f mDamageColor{0, 0, 0, 0};
};
KSYS_CHECK_SIZE_NX150(Armor, 0x9c0);

}  // namespace uking::act
