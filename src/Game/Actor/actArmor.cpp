#include "Game/Actor/actArmor.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/gamePauseCtrl.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::act {

ksys::act::BaseProc* Armor::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Armor(arg);
}

ksys::act::BaseProc::IsSpecialJobTypeResult Armor::isSpecialJobType_(ksys::act::JobType type) {
    if (mActorFlags2.isOn(ActorFlag2::_200) && PauseCtrl::instance()->testFlag(2))
        return IsSpecialJobTypeResult::Yes;
    return Actor::isSpecialJobType_(type);
}

// NON_MATCHING: inverted condition for the InstanceSet flag
void Armor::syncWithWearer() {
    if (auto* wearer = getWearerActor()) {
        if (sead::IsDerivedFrom<PlayerBase>(wearer)) {
            auto* player = static_cast<PlayerBase*>(wearer);

            const f32 ice_ratio = player->getChemicalIceRatio();
            if (mChemicalIceRatio != ice_ratio) {
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->setChemicalIceRatio(mModel,
                                                                                       ice_ratio);
                if (mPhysics)
                    mPhysics->setFlag20000(ice_ratio != 0.0f);
                mChemicalIceRatio = ice_ratio;
            }

            const sead::Color4f damage_color = player->getDamageColor();
            if (!(mDamageColor == damage_color)) {
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->setDamageColor(mModel,
                                                                                  damage_color);
                mDamageColor = damage_color;
            }

            if (getProfile() == "ArmorHead" && mArmors && mArmors->get133())
                setModelOpacity(0.0f);
            else
                setModelOpacity(player->m139());
            setWarpEffectValueMaybe(player->getWarpEffectValue());
        } else {
            const f32 opacity = wearer->m139();
            if (m139() != opacity)
                setModelOpacity(opacity);
        }
    }
    ArmorBase::syncWithWearer();
}

// NON_MATCHING: order of two instructions
bool Armor::handleActorMessage(const ksys::Message* message) {
    switch (u32(message->getType())) {
    case 0x8000035: {
        auto* wearer = getWearerActor();
        if (!wearer)
            break;
        if (wearer->get1a0() || (wearer->getMapObject() && wearer->getMapObject()->getFlags0().isOn(
                                                               ksys::map::Object::Flag0::_20000))) {
            sub_71011C9964(wearer);
            return true;
        }
        break;
    }
    case 0x80000ba:
        applyDyeColor(mInitialDyeColor);
        return true;
    case 0x80000b9: {
        const s32 color = ksys::gdt::getFlag_ColorChange_MaterialIndex();
        applyDyeColor(color);
        return true;
    }
    default:
        break;
    }
    return false;
}

}  // namespace uking::act
