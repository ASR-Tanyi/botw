#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"

namespace uking::act {

DamageManagerBase::DamageManagerBase(ksys::act::Actor* actor) : IDamageManager(actor) {}

void DamageManagerBase::resetDamage() {
    resetDamageInfo();

    if (!mActor->getParam())
        return;
    const auto* param = mActor->getParam()->getRes().mDamageParam;
    if (!param)
        return;
    if (auto* info_mgr = DamageInfoMgr::instance())
        mDamageReactionTableStuff = info_mgr->getReactionTable().findItem(param->mKeyString.ref());
}

void DamageManagerBase::resetDamageInfo() {
    mField_40 = 0;
    mField_50 = -1;
    mDamage = 0;
    mField_48 = 0;
    mMinDmg = 0;
    mField_54 = -1;
    mDamageType = 0;
}

u32 DamageManagerBase::getDamage() {
    u32 result;
    if (canTakeDamage())
        result = mDamage;
    else
        result = 0LL;

    return result;
}

bool DamageManagerBase::applyDamage(s32& life) {
    auto* param_list = mActor->getParam()->getRes().mGParamList;

    const ksys::res::GParamListObjectGeneral& params = *param_list->getGeneral();
    if (params.mIsLifeInfinite.ref()) {
        // Since life is infinite, we don't need to modify the damage or life.
        // But we still call the "callback" as if damage was done.
        onApplyDamage();
        return false;
    }

    s32 damage = getDamage();
    if (damage >= 1) {
        if (ksys::act::isPlayerProfile(mActor)) {
            if (getAttacker()->hasProc()) {
                tryBuffDamage(damage);
            }
        }
    }

    tryApplyDamageRecovery(damage);

    // Actually deal damage
    onApplyDamage();
    f32 old_life = life;
    life = std::max(0, life - damage);
    bool did_damage = old_life != life;

    return did_damage;
}

void DamageManagerBase::tryBuffDamage(s32& damage) {
    if (!aoc::HardModeManager::instance()) {
        return;
    }

    if (!aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode)) {
        return;
    }

    if (!aoc::HardModeManager::instance()->isHardModeChangeOn(
            aoc::HardModeManager::HardModeChange::ApplyDamageMultiplier)) {
        return;
    }

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(getAttacker(), &acc);
    if (aoc::HardModeManager::shouldApplyMasterModeDamageMultiplier(acc)) {
        aoc::HardModeManager::buffDamage(damage);
    }
}

void DamageManagerBase::tryApplyDamageRecovery(s32& damage) {
    if (!aoc::HardModeManager::instance()) {
        return;
    }

    if (!aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode)) {
        return;
    }

    if (!aoc::HardModeManager::instance()->isHardModeChangeOn(
            uking::aoc::HardModeManager::HardModeChange::EnableLifeRegen)) {
        return;
    }

    if (!mActor->getLifeRecoverInfo()) {
        return;
    }

    // Take damage from extra HP1, and modify damage.
    // Returns true if damage remains? No more regen?
    ksys::act::LifeRecoverInfo* life_recovery_info = mActor->getLifeRecoverInfo();
    if (life_recovery_info->onApplyDamage(damage)) {
        // Update flags and counter.
        life_recovery_info->onApplyDamage_0();
    }
}

s32 DamageManagerBase::getNumCallbacks() {
    // More like number of supported event types, than number of callbacks.
    // These seem to return a fixed number for each different DamageManager class.
    return 0;
}

bool DamageManagerBase::initCallbacks(sead::Heap*) {
    // Does nothing in the Base class, and doesn't seem like any of the known classes actually
    // override this yet.
    return true;
}

bool DamageManagerBase::allocStruct20(sead::Heap* heap) {
    mStruct20_a = new (heap) Struct20;
    if (!mStruct20_a) {
        return false;
    }

    mStruct20_b = new (heap) Struct20;
    return mStruct20_b != nullptr;
}

void DamageManagerBase::preDelete1() {
    if (mStruct20_a) {
        delete mStruct20_a;
        mStruct20_a = nullptr;
    }
    if (mStruct20_b) {
        delete mStruct20_b;
        mStruct20_b = nullptr;
    }
}

bool DamageManagerBase::canTakeDamage() {
    u32 damageTypeMaybe = getDamageFromTypeIndex(getField50());
    if (!DamageInfoMgr::instance()) {
        return false;
    }

    s32 idx = mDamageReactionTableStuff;
    if (idx < 0) {
        return false;
    }

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady()) {
        return false;
    }

    DamageInfoMgr::DamageItem& item = DamageInfoMgr::instance()->getDamagesArray()[idx];
    return item.mCanTakeDamageFromType[damageTypeMaybe] & 0x1;
}

void DamageManagerBase::handleDamageForPlayer(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6) {
    Struct20* currentStruct = sead::DynamicCast<Struct20>(mStruct20_b);
    if (!currentStruct) {
        return;
    }

    *a2 = currentStruct->mField_8;
    *a3 = currentStruct->mField_C;
    *a5 = currentStruct->mField_14;
    *a6 = currentStruct->mField_18;
    *a4 = currentStruct->mField_10;
}

bool DamageManagerBase::addDamage(s32 type, s32 damage, s32 df48, s32 minDmg, s32 f50, s32 f54,
                                  s32 f40) {
    mDamage += damage;
    mField_48 += df48;
    mMinDmg += minDmg;

    if (mField_54 >= f54) {
        return false;
    }

    mField_50 = f50;
    mField_54 = f54;
    mField_40 = f40;

    return true;
}

bool DamageManagerBase::isSlowTime() {
    return isSlowTimeMaybe();
}

s32 DamageManagerBase::getDamageFromTypeIndex(s32 damageTypeMaybe) {
    if (damageTypeMaybe == 3) {
        return 2;
    }

    return 0;
}

void Struct20::combineMaybe(ksys::act::Struct20Base* other) {
    Struct20* otherStruct = sead::DynamicCast<Struct20>(other);
    if (!otherStruct) {
        return;
    }

    mField_8 += otherStruct->mField_8;
    mField_C += otherStruct->mField_C;
    mField_10 += otherStruct->mField_10;
    if (mField_18 < otherStruct->mField_18) {
        mField_14 = otherStruct->mField_14;
        mField_18 = otherStruct->mField_18;
    }
}

bool DamageManagerBase::getDamageDirNormalized(sead::Vector3f* dir) {
    auto* attacker = getAttacker();
    if (attacker->hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(attacker, &accessor);
        sead::Vector3f attacker_pos = accessor.getActorMtx().getTranslation();
        attacker_pos -= accessor.getVelocity();
        sead::Vector3f pos = mActor->getMtx().getTranslation();
        pos -= mActor->getVelocity();
        dir->x = pos.x - attacker_pos.x;
        dir->z = pos.z - attacker_pos.z;
        dir->y = 0;
        if (dir->normalize() != 0)
            return true;
    }
    return getDamageDir(dir);
}

inline bool DamageManagerBase::checkDamageItemFlag(s32 level, u8 flag) const {
    const auto* info_mgr = DamageInfoMgr::instance();
    if (!info_mgr)
        return false;
    if (mDamageReactionTableStuff < 0)
        return false;
    const auto& items = info_mgr->getDamagesArray();
    if (!items.isBufferReady())
        return false;
    return items[mDamageReactionTableStuff].mCanTakeDamageFromType[level] & flag;
}

bool DamageManagerBase::checkDamageFlag32AtLevel(s32 level) {
    return checkDamageItemFlag(level, 0x20);
}

bool DamageManagerBase::checkDamageFlag1AtLevel(s32 level) {
    return checkDamageItemFlag(level, 1);
}

bool DamageManagerBase::checkDamageFlag2AtCurrentLevel() {
    if (!DamageInfoMgr::instance())
        return false;
    if (mDamageReactionTableStuff < 0)
        return false;
    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;
    return checkDamageFlag2AtLevel(getDamageFromTypeIndex(getField50()));
}

bool DamageManagerBase::checkDamageFlag2AtLevel(s32 level) {
    return checkDamageItemFlag(level, 2) && !isDamageItemFlagCheckDisabled();
}

// NON_MATCHING: different order of the branches
bool DamageManagerBase::checkDamageFlag8AtCurrentLevel() {
    const auto* info_mgr = DamageInfoMgr::instance();
    if (!info_mgr)
        return false;
    if (mDamageReactionTableStuff < 0)
        return false;
    if (!info_mgr->getDamagesArray().isBufferReady())
        return false;

    const auto& item = info_mgr->getDamagesArray()[mDamageReactionTableStuff];
    const s32 level = getDamageFromTypeIndex(getField50());
    return item.mCanTakeDamageFromType[level] & 8 && !isDamageItemFlagCheckDisabled();
}

bool DamageManagerBase::checkDamageFlag8AtLevel(s32 level) {
    return checkDamageItemFlag(level, 8) && !isDamageItemFlagCheckDisabled();
}

bool DamageManagerBase::checkDamageFlag4AtCurrentLevel() {
    return checkDamageFlag4AtLevel(getDamageFromTypeIndex(getField50()));
}

bool DamageManagerBase::checkDamageFlag4AtLevel(s32 level) {
    if (mField_64.isOn(1))
        return true;
    if (mField_64.isOn(2))
        return false;
    return checkDamageItemFlag(level, 4);
}

// NON_MATCHING: the check is duplicated for every level in the original
bool DamageManagerBase::checkDamageFlag16AtCurrentLevel() {
    return checkDamageFlag16AtLevel(getDamageFromTypeIndex(getField50()));
}

bool DamageManagerBase::checkDamageFlag16AtLevel(s32 level) {
    if (mField_64.isOn(4))
        return true;
    if (mField_64.isOn(8))
        return false;
    return checkDamageItemFlag(level, 0x10);
}

const ksys::res::DamageParam* DamageManagerBase::getActorDamageParam() const {
    auto* param = mActor->getParam();
    return param ? param->getRes().mDamageParam : nullptr;
}

}  // namespace uking::act
