#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNPC.h"
#include "Game/Actor/actRideInfo.h"
#include "Game/Actor/actWeapon.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actHeldState.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

namespace {

constexpr s32 cAttackEvent = 3;

ksys::act::BoneControl* getBoneControl(ksys::act::Actor* actor) {
    auto* control = actor->getBoneControl();
    return control ? control->getControl() : nullptr;
}

bool hasWeaponSlots(ksys::act::Actor* actor) {
    return sead::IsDerivedFrom<act::CombatActor>(actor) || sead::IsDerivedFrom<act::NPC>(actor);
}

}  // namespace

void notifyLinkedPlayerOfEnemyDownMaybe(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getPlayerLinkMaybe(), &accessor);
    act::PlayerBase::setLinkedEnemyMaybe(accessor, enemy);
}

bool doesEnemyDreadTargetWeaponMaybe(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy && doesEnemyTargetHaveDreadedWeaponMaybe(enemy);
}

bool doesEnemyTargetHaveDreadedWeaponMaybe(ksys::act::Actor* actor) {
    auto& target = getEnemyTargetLinkOrEmpty(actor);
    if (!target.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&target, &accessor);
    return act::CombatActor::hasWeaponDreadedByActorMaybe(accessor, actor);
}

bool isWeatherRaining() {
    auto* mgr = ksys::world::Manager::instance();
    if (!mgr)
        return false;
    auto* weather_mgr = mgr->getWeatherMgr();
    return weather_mgr && weather_mgr->isRaining();
}

ksys::act::Actor* getRideHorseActor(ksys::act::Actor* actor) {
    auto* info = actor->getRideInfo();
    if (!info)
        return nullptr;
    return sead::DynamicCast<ksys::act::Actor>(info->getMountLink().getProc(nullptr, info->mActor));
}

void setBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor, const sead::Vector3f& pos) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->setBattleMode();
        spine->startLookAtMaybe(true, true);
        spine->setLookAtPos(pos);
    }
}

void setBoneControlLookAtPosWithFlags(ksys::act::Actor* actor, const sead::Vector3f& pos, bool a3,
                                      bool a4) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->setBattleMode();
        spine->startLookAtMaybe(a3, a4);
        spine->setLookAtPos(pos);
    }
}

void clearBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->resetBattleMode();
        spine->resetStateFlags40And80();
    }
}

void setNpcThreatReactionEnabledMaybe(ksys::act::Actor* actor, bool enabled) {
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->getFlags().change(0x80, enabled);
}

bool isNpcThreatReactionEnabledMaybe(ksys::act::Actor* actor) {
    auto* npc = sead::DynamicCast<act::NPC>(actor);
    return npc && npc->getFlags().isOn(0x80);
}

void setNpcFlagBit400(ksys::act::Actor* actor, bool on) {
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->getFlags().change(0x400, on);
}

void setNpcFlagBit2000(ksys::act::Actor* actor, bool on) {
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->getFlags().change(0x2000, on);
}

void* getNpcTravelerRouteMover(ksys::act::Actor* actor) {
    auto* npc = sead::DynamicCast<act::NPCBase>(actor);
    return npc ? npc->getTravelerRouteMover() : nullptr;
}

s32 getWeaponSlotCount(ksys::act::Actor* actor) {
    auto* weapons = actor->getWeapons();
    return weapons ? weapons->getNumSlots() : 0;
}

void requestEquippedWeaponAction(ksys::act::Actor* actor, s32 weapon_idx,
                                 const act::WeaponActionRequest& request) {
    if (weapon_idx < 0)
        return;

    if (auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor))
        combat_actor->requestEquippedWeaponAction(weapon_idx, request);
    else if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->requestEquippedWeaponAction(weapon_idx, request);
}

void setEquippedWeaponAttackRequest(ksys::act::Actor* actor, s32 weapon_idx,
                                    const act::WeaponAttackRequest& request) {
    if (weapon_idx < 0)
        return;

    if (auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor))
        combat_actor->setEquippedWeaponAttackRequest(weapon_idx, request);
    else if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->setEquippedWeaponAttackRequest(weapon_idx, request);
}

void attackWithDirTypeString(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags, f32 a3,
                             const sead::SafeString* dir, f32 a5, const bool* a6, s32 a7, s32 a8,
                             s32 a9, s32 a10) {
    sead::FixedSafeString<9> dir_type;
    if (dir)
        getFirstCommaToken(&dir_type, *dir);

    act::WeaponAttackRequest request;
    request.type = 0;
    request.attack_flags = attack_flags;
    request._8 = a3;
    request._c = a5;
    request.dir = act::parseAttackDirType(dir_type);
    request._18 = a7;
    request._1c = a8;
    request._20 = a9;
    request._24 = a10;
    if (a6)
        request._14 = *a6;
    setEquippedWeaponAttackRequest(actor, weapon_idx, request);
}

bool getFirstCommaToken(sead::BufferedSafeString* token, const sead::SafeString& string) {
    if (!token || string.isEmpty())
        return false;

    auto it = string.tokenBegin(",");
    if (it == string.tokenEnd(","))
        return false;

    it.get(token);
    return true;
}

void attackWithDirTypeStringNoCol(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags, f32 a3,
                                  const sead::SafeString* dir, f32 a5, const bool* a6, s32 a7,
                                  s32 a8, s32 a9, s32 a10) {
    sead::FixedSafeString<9> dir_type;
    if (dir)
        getFirstCommaToken(&dir_type, *dir);

    act::WeaponAttackRequest request;
    request.type = 0;
    request.attack_flags = attack_flags;
    request._8 = a3;
    request._c = a5;
    request.dir = act::parseAttackDirType(dir_type);
    request._18 = a7;
    request._1c = a8;
    request._20 = a9;
    request._24 = a10;
    request._28 = true;
    if (a6)
        request._14 = *a6;
    setEquippedWeaponAttackRequest(actor, weapon_idx, request);
}

void startWeaponAttackWithDirMaybe(ksys::act::Actor* actor, s32 weapon_idx, s32 attack_flags,
                                   f32 a3, const sead::SafeString* dir, f32 a5, const bool* a6,
                                   s32 a7) {
    sead::FixedSafeString<9> dir_type;
    if (dir)
        getFirstCommaToken(&dir_type, *dir);

    act::WeaponAttackRequest request;
    request.type = 2;
    request.attack_flags = attack_flags;
    request._8 = a3;
    request._c = a5;
    request.dir = act::parseAttackDirType(dir_type);
    request._18 = a7;
    if (a6)
        request._14 = *a6;
    setEquippedWeaponAttackRequest(actor, weapon_idx, request);
}

void requestEquippedWeaponShootArrow(ksys::act::Actor* actor, s32 weapon_idx,
                                     const sead::Vector3f& pos, s32 a4, f32 a5,
                                     const sead::Vector3f* a6,
                                     const ksys::act::BaseProcLink* target) {
    act::WeaponActionRequest request;
    request.type = 6;
    request._4 = a4;
    request._30 = a5;
    request._14.x = pos.x;
    request._14.y = pos.y;
    request._14.z = pos.z;
    if (a6) {
        request._8.x = a6->x;
        request._8.y = a6->y;
        request._8.z = a6->z;
        request._3c = true;
    } else {
        request._3c = false;
    }
    if (target)
        request._20 = *target;
    requestEquippedWeaponAction(actor, weapon_idx, request);
}

void requestEquippedWeaponShootAtPos(ksys::act::Actor* actor, s32 weapon_idx,
                                     const sead::Vector3f& pos, s32 a4, f32 a5,
                                     const sead::Vector3f* a6,
                                     const ksys::act::BaseProcLink* target) {
    act::WeaponActionRequest request;
    request.type = 7;
    request._4 = a4;
    request._30 = a5;
    request._14.x = pos.x;
    request._14.y = pos.y;
    request._14.z = pos.z;
    if (a6) {
        request._8.x = a6->x;
        request._8.y = a6->y;
        request._8.z = a6->z;
        request._3c = true;
    } else {
        request._3c = false;
    }
    if (target)
        request._20 = *target;
    requestEquippedWeaponAction(actor, weapon_idx, request);
}

bool isEquippedWeaponPreparedMaybe(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor);
    return combat_actor && combat_actor->isEquippedWeaponPreparedMaybe(weapon_idx);
}

bool isEquippedWeaponFlag40Maybe(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponByIdx(actor, weapon_idx);
    return weapon && weapon->checkFlag40Maybe();
}

act::Weapon* getEquippedWeaponByIdx(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapons = actor->getWeapons();
    if (!weapons)
        return nullptr;

    auto* proc = weapons->getSlot(weapon_idx).link.getProc(nullptr, nullptr);
    return sead::DynamicCast<act::Weapon>(sead::DynamicCast<ksys::act::WeaponBase>(proc));
}

bool isEquippedWeaponArrowNocked(ksys::act::Actor* actor, s32 weapon_idx) {
    if (auto* weapons = actor->getWeapons()) {
        if (auto* weapon = sead::DynamicCast<act::Weapon>(weapons->getEquippedWeapon(weapon_idx)))
            return weapon->getArrowStateMaybe() == 1 || weapon->getArrowStateMaybe() == 2;
    }
    return false;
}

bool combatActorDropWeapon(ksys::act::Actor* actor, const sead::Vector3f& velocity, s32 weapon_idx,
                           bool a4, bool a5, ksys::act::WeaponDropOption* option, bool a7) {
    if (auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor))
        return combat_actor->dropWeapon(weapon_idx, velocity, a4, a5, option, a7);
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        return npc->dropWeapon(weapon_idx, velocity, a4, a5, option, a7);
    return false;
}

bool dropAllWeapons(ksys::act::Actor* actor, const sead::Vector3f& velocity, bool a3, bool a4,
                    ksys::act::WeaponDropOption* option, bool a6) {
    if (auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor))
        return combat_actor->dropAllWeapons(velocity, a3, a4, option, a6);
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        return npc->dropAllWeapons(velocity, a3, a4, option, a6);
    return false;
}

bool dropAllWeaponsIfCombatActor(ksys::act::Actor* actor, const sead::Vector3f& velocity,
                                 const sead::Vector3f& a3, bool a4, bool a5,
                                 ksys::act::WeaponDropOption* option, bool a7) {
    auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor);
    return combat_actor && combat_actor->dropAllWeaponsAtPos(velocity, a3, a4, a5, option, a7);
}

bool combatActorDropWatchmanEquipWeapons(ksys::act::Actor* actor, const sead::Vector3f& velocity) {
    auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor);
    return combat_actor && combat_actor->dropWatchmanEquipWeapons(velocity);
}

bool equipWeaponActor(ksys::act::Actor* actor, ksys::act::WeaponBase* weapon, s32 weapon_idx) {
    if (auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor))
        return combat_actor->equipWeapon(weapon_idx, weapon, false, false);
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        return npc->equipWeapon(weapon_idx, weapon, false, false);
    return false;
}

bool isUnarmed(ksys::act::Actor* actor) {
    auto* weapons = actor->getWeapons();
    if (!weapons)
        return false;

    for (s32 i = 0; i < weapons->getNumSlots(); ++i) {
        auto* proc = weapons->getSlot(i).link.getProc(nullptr, nullptr);
        if (sead::DynamicCast<act::Weapon>(sead::DynamicCast<ksys::act::WeaponBase>(proc)))
            return false;
    }
    return true;
}

void setEquippedWeaponStateRequest(ksys::act::Actor* actor, s32 weapon_idx, const s32& state) {
    if (weapon_idx < 0)
        return;

    auto* weapons = actor->getWeapons();
    if (!weapons)
        return;

    if (auto* weapon = sead::DynamicCast<act::Weapon>(weapons->getEquippedWeapon(weapon_idx)))
        weapon->setStateRequestMaybe(state);
}

void emitNoise(ksys::act::Actor* actor, f32 level, s32 type, bool is_shock) {
    if (!actor)
        return;

    auto* holder = actor->getAwarenessSourceHolder();
    if (!holder)
        return;

    holder->getSource()->requestLevel(type, level);
    if (is_shock)
        holder->getSource()->setFlag(1, true);
}

void setEnemyTarget(ksys::act::Actor* actor, const ksys::act::BaseProcLink& target,
                    const sead::Matrix34f* mtx, const sead::Vector3f* attention_pos) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        enemy->getTargetInfo().set(target, mtx, attention_pos);
}

void resetEnemyTarget(ksys::act::Actor* actor) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        enemy->getTargetInfo().reset();
}

bool hasEnemyTarget(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy && enemy->getTargetInfo().link.hasProc();
}

bool isEnemyTargetPlayer(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy && ksys::act::isPlayerProfile(&enemy->getTargetInfo().link);
}

ksys::act::BaseProcLink* getEnemyTargetLink(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return nullptr;
    return &enemy->getTargetInfo().link;
}

bool isEnemyTargetRiding(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetInfo().link, &accessor);
    return accessor.isRidingMaybe();
}

bool isEnemyTargetSwimming(ksys::act::Actor* actor, f32 depth) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetInfo().link, &accessor);
    const f32 current_depth = accessor.getWaterDepthMaybe();
    if (current_depth <= 0)
        return false;

    sead::Vector3f start;
    accessor.getActorMtx().getTranslation(start);
    start.y += current_depth + 0.1f;
    sead::Vector3f end = start;
    end.y -= depth + 0.1f;

    ksys::phys::RayCastBodyQuery query{nullptr, ksys::phys::GroundHit::HitAll};
    query.setStartAndEnd(start, end);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    return !query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

const sead::Vector3f& getEnemyTargetPos(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return sead::Vector3f::zero;
    return enemy->getTargetInfo().pos;
}

const sead::Vector3f& getEnemyTargetField454(ksys::act::Actor* actor) {
    auto& target = getEnemyTargetLinkOrEmpty(actor);
    if (!target.hasProc())
        return sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&target, &accessor);
    return accessor.get454();
}

ksys::act::BaseProcLink& getEnemyTargetLinkOrEmpty(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return ksys::act::getDummyBaseProcLink();
    return enemy->getTargetInfo().link;
}

const sead::Vector3f& getEnemyTargetVelocity(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetInfo().link, &accessor);
    return accessor.getVelocity();
}

const sead::Vector3f& getEnemyTargetAttentionPos(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return sead::Vector3f::zero;
    return enemy->getTargetInfo().attention_pos;
}

const sead::Matrix34f& getEnemyTargetMtx(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return sead::Matrix34f::ident;
    return enemy->getTargetInfo().mtx;
}

s32 getEnemyTargetStateMaybe(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? enemy->getTargetInfo().state : 0;
}

bool enemyHasTargetNotInState2To4(ksys::act::Actor* actor) {
    if (!hasEnemyTarget(actor))
        return false;
    const s32 state = getEnemyTargetStateMaybe(actor);
    return state < 2 || state > 4;
}

const sead::Vector3f& getEnemyNoticePos(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return sead::Vector3f::zero;
    return enemy->getTargetInfo().notice_pos;
}

void setEnemyFlagD68(ksys::act::Actor* actor, u8 flag, bool on) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        enemy->getTargetInfo().flags.change(flag, on);
}

act::NoticedActorLinks* getEnemyOrNpcNoticedActorLinks(ksys::act::Actor* actor) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        return &enemy->getNoticedActorLinks();
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        return &npc->getNoticedActorLinks();
    return nullptr;
}

bool combatActorHasWatchmanEquipWeapon(ksys::act::Actor* actor) {
    auto* combat_actor = sead::DynamicCast<act::CombatActor>(actor);
    return combat_actor && combat_actor->hasWatchmanEquipWeapon();
}

bool hasPlacementRails(ksys::act::Actor* actor) {
    auto* object = actor->getMapObject();
    if (object && object->getRails_0() && *static_cast<void**>(object->getRails_0()))
        return true;
    return false;
}

bool isPosInNonAutoPlacementArea(const sead::Vector3f& pos) {
    auto* mgr = AutoPlacementMgr::instance();
    return mgr && mgr->isNonAutoPlacement(pos, true);
}

bool isActorInNonAutoPlacementArea(ksys::act::Actor* actor) {
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    return isPosInNonAutoPlacementArea(pos);
}

bool isLinkedActorInNonAutoPlacementArea(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);
    return isPosInNonAutoPlacementArea(pos);
}

bool addDamageCallback(ksys::act::Actor* actor, s32 event_id, ksys::act::DamageCallback* callback) {
    auto* damage_mgr = actor->getDamageMgr();
    if (!damage_mgr)
        return false;

    if (damage_mgr != callback->mDamageManager) {
        auto* mgr = sead::DynamicCast<act::DamageMgr>(damage_mgr);
        if (!mgr)
            return false;
        mgr->addDamageCallback(event_id, callback);
    }
    return true;
}

bool removeDamageCallback(ksys::act::Actor* actor, ksys::act::DamageCallback* callback) {
    if (!callback->mDamageManager)
        return false;

    auto* damage_mgr = actor->getDamageMgr();
    if (!damage_mgr)
        return false;

    damage_mgr->removeDamageCallback(callback);
    return true;
}

act::Weapon* getEquippedWeaponChecked(ksys::act::Actor* actor, s32 weapon_idx) {
    if (weapon_idx < 0)
        return nullptr;

    auto* weapons = actor->getWeapons();
    if (weapon_idx >= 6 || !weapons)
        return nullptr;
    return sead::DynamicCast<act::Weapon>(weapons->getEquippedWeapon(weapon_idx));
}

bool isEquippedWeaponIgnitable(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    return weapon && weapon->isIgnitable();
}

bool isEquippedWeaponElectrifiable(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    return weapon && weapon->isElectrifiable();
}

bool isEquippedWeaponBurning(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    return weapon && weapon->isBurning();
}

f32 getEquippedWeaponVoltage(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    if (!weapon)
        return 0;
    auto* chemical = weapon->getChemicalStuff();
    return chemical ? chemical->getVoltage() : 0;
}

bool isEquippedWeaponMagicFire(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    return weapon && weapon->isMagicFireObj();
}

bool isEquippedWeaponOnFire(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    if (!weapon)
        return false;
    auto* chemical = weapon->getChemicalStuff();
    return chemical && chemical->isOnFire();
}

bool isEquippedWeaponVoltagePositive(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    if (!weapon)
        return false;
    auto* chemical = weapon->getChemicalStuff();
    return chemical && chemical->getVoltage() > 0;
}

bool isEquippedWeaponArrowNockedState1Maybe(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    return weapon && weapon->getArrowStateMaybe() == 1;
}

bool equippedWeaponHasAttackInfo(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapon = getEquippedWeaponChecked(actor, weapon_idx);
    return weapon && act::hasAttackInfo(weapon);
}

bool checkASAttackEventActiveAny(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                                 s32 seq_bank, bool check_speed) {
    return actor->getASList()->checkEvent(cAttackEvent, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkHoldEvent, check_speed) ||
           actor->getASList()->checkEvent(0x10, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkHoldEvent, check_speed);
}

bool hasEnemyPendingDamageHitMaybe(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy || !enemy->getFlags().isOn(1))
        return false;

    auto* damage_mgr = enemy->getDamageMgr();
    return damage_mgr && damage_mgr->getField54() > 0;
}

void setBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos) {
    if (auto* control = getBoneControl(actor)) {
        control->setLookAtPos(pos);
        control->startLookAt();
    }
}

void setBoneControlNeckOnlyLookAtPosMaybe(ksys::act::Actor* actor, const sead::Vector3f& pos) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->setFlag20();
        spine->startLookAt();
        spine->setLookAtPos(pos);
    }
}

ksys::act::BoneControlSpine* getActorBoneControlSpine(ksys::act::Actor* actor) {
    auto* control = getBoneControl(actor);
    return control ? &control->getSpine() : nullptr;
}

void setBoneControlNeckOnlyLookAtPosWithOffsetMaybe(ksys::act::Actor* actor,
                                                    const sead::Vector3f& pos) {
    sead::Vector3f look_at_pos = pos;
    addBoneControlBoneHeightToPos(&look_at_pos, actor);
    setBoneControlNeckOnlyLookAtPosMaybe(actor, look_at_pos);
}

void addBoneControlBoneHeightToPos(sead::Vector3f* pos, ksys::act::Actor* actor) {
    sead::Vector3f offset;
    ksys::act::getNeckBaseOffset(&offset, actor->getBoneControl());
    pos->y += offset.y;
}

void setBoneControlLookAtPosWithOffset(ksys::act::Actor* actor, const sead::Vector3f& pos) {
    if (auto* control = getBoneControl(actor)) {
        sead::Vector3f look_at_pos;
        look_at_pos.e = pos.e;
        addBoneControlBoneHeightToPos(&look_at_pos, actor);
        control->setLookAtPos(look_at_pos);
        control->startLookAt();
    }
}

void setBoneControlLookAtEnemyTarget(ksys::act::Actor* actor) {
    const auto& target_pos = getEnemyTargetPos(actor);
    const auto& attention_pos = getEnemyTargetAttentionPos(actor);
    if (auto* control = getBoneControl(actor)) {
        sead::Vector3f look_at_pos;
        look_at_pos.e = target_pos.e;
        addBoneControlBoneHeightToPos(&look_at_pos, actor);
        control->setLookAtPos(look_at_pos);
        control->startLookAt();
        control->getEyeball().setLookAtPos(attention_pos);
    }
}

void clearBoneControlNeckOnlyLookAtMaybe(ksys::act::Actor* actor) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->resetFlag20();
        spine->stopLookAt();
    }
}

void clearBoneControlLookAt(ksys::act::Actor* actor) {
    if (auto* control = getBoneControl(actor))
        control->stopLookAt();
}

void updateBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos) {
    if (auto* control = getBoneControl(actor))
        control->setLookAtPos(pos);
}

void pauseActorBoneControlMaybe(ksys::act::Actor* actor) {
    if (auto* control = getBoneControl(actor))
        control->pause();
}

void resumeActorBoneControl(ksys::act::Actor* actor) {
    if (auto* control = getBoneControl(actor))
        control->resume();
}

void setBoneControlLookAnglesMaybe(ksys::act::Actor* actor, f32 lr, f32 ud) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->setTotalAngles(lr, ud);
        spine->startLookAt();
    }
}

void clearBoneControlLookAnglesMaybe(ksys::act::Actor* actor) {
    if (auto* spine = getActorBoneControlSpine(actor))
        spine->clearTotalAnglesMaybe();
}

void getActorBonePos(sead::Vector3f* pos, ksys::act::Actor* actor) {
    if (auto* spine = getActorBoneControlSpine(actor))
        spine->getNeckBasePos(pos);
}

f32 getBoneControlTotalAngleLR(ksys::act::Actor* actor) {
    auto* spine = getActorBoneControlSpine(actor);
    return spine ? spine->getTotalAngleLR() : 0;
}

f32 getBoneControlTotalAngleUD(ksys::act::Actor* actor) {
    auto* spine = getActorBoneControlSpine(actor);
    return spine ? spine->getTotalAngleUD() : 0;
}

void setBoneControlOffsetAngleLR(ksys::act::Actor* actor, f32 angle, bool keep_total_angle) {
    if (auto* spine = getActorBoneControlSpine(actor))
        spine->setOffsetAngleLR(angle, keep_total_angle);
}

void setBoneControlOffsetAngleUD(ksys::act::Actor* actor, f32 angle, bool keep_total_angle) {
    if (auto* spine = getActorBoneControlSpine(actor))
        spine->setOffsetAngleUD(angle, keep_total_angle);
}

void setBoneControlNeckPosOffset(ksys::act::Actor* actor, const sead::Vector3f& offset) {
    if (auto* spine = getActorBoneControlSpine(actor))
        spine->setNeckPosOffset(offset);
}

void drawWeapon(ksys::act::Actor* actor, s32 weapon_idx) {
    if (hasWeaponSlots(actor))
        actor->getWeapons()->getSlot(weapon_idx).is_holstered = false;
}

void requestHoldWeapon(ksys::act::Actor* actor, s32 weapon_idx) {
    if (hasWeaponSlots(actor))
        actor->getWeapons()->getSlot(weapon_idx).is_holstered = true;
}

bool isWeaponHolstered(ksys::act::Actor* actor, s32 weapon_idx) {
    return hasWeaponSlots(actor) && actor->getWeapons()->getSlot(weapon_idx).is_holstered;
}

bool isEquippedWeaponDrawn(ksys::act::Actor* actor, s32 weapon_idx) {
    auto* weapons = actor->getWeapons();
    if (weapon_idx < 0 || !weapons || !weapons->getEquippedWeapon(weapon_idx))
        return false;
    return !weapons->getSlot(weapon_idx).is_holstered;
}

s32 findShieldSlotIndex(ksys::act::Actor* actor) {
    auto* weapons = actor->getWeapons();
    if (!weapons)
        return 0;

    for (s32 i = 0; i < weapons->getNumSlots(); ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto& link = weapons->getSlot(i).link;
        if (link.hasProc())
            ksys::act::acquireActor(&link, &accessor);
        if (act::Weapon::getWeaponType(accessor) == act::WeaponType::Shield)
            return i;
    }
    return -1;
}

s32 getEquippedWeaponTypeBySlot(ksys::act::Actor* actor, s32 weapon_idx) {
    if (weapon_idx < 0)
        return -1;

    auto* weapons = actor->getWeapons();
    if (weapon_idx >= 6 || !weapons)
        return -1;

    auto* proc = weapons->getSlot(weapon_idx).link.getProc(nullptr, nullptr);
    auto* weapon = sead::DynamicCast<act::Weapon>(sead::DynamicCast<ksys::act::WeaponBase>(proc));
    return weapon ? s32(weapon->getType()) : -1;
}

void attachGrabbedActor(ksys::act::Actor* actor, ksys::act::Actor* grabbed_actor, s32 weapon_idx) {
    if (auto* state = grabbed_actor->getHeldState())
        state->beginFromCarrierMtx(ksys::act::getWeaponBoneNameMaybe(actor, weapon_idx),
                                   actor->getMtx());
}

void setCarriedStateThrownScaledVelocityMaybe(ksys::act::Actor* actor,
                                              const sead::Vector3f& velocity) {
    if (auto* state = actor->getHeldState())
        state->setTypeAndScaledVelocity(ksys::act::HeldState::Type::Thrown, velocity);
}

void setCarriedStateThrownAtTargetMaybe(ksys::act::Actor* actor, const sead::Vector3f& target,
                                        f32 a3, f32 a4) {
    if (auto* state = actor->getHeldState())
        state->setTypeAndTarget(ksys::act::HeldState::Type::Thrown, target, a3, a4);
}

void setCarriedStateThrownRawVelocityMaybe(ksys::act::Actor* actor,
                                           const sead::Vector3f& velocity) {
    if (auto* state = actor->getHeldState())
        state->setType(ksys::act::HeldState::Type::Thrown, velocity, false);
}

void setCarriedStateThrownWithVelocityMaybe(ksys::act::Actor* actor,
                                            const sead::Vector3f& velocity) {
    if (auto* state = actor->getHeldState())
        state->setType(ksys::act::HeldState::Type::Thrown, velocity, true);
}

void setCarriedStateDroppedMaybe(ksys::act::Actor* actor) {
    if (auto* state = actor->getHeldState())
        state->setType(ksys::act::HeldState::Type::Dropped, sead::Vector3f::zero, false);
}

void setCarriedStatePutMaybe(ksys::act::Actor* actor) {
    if (auto* state = actor->getHeldState())
        state->setPut();
}

void setCarriedStateThrowMaybe(ksys::act::Actor* actor) {
    if (auto* state = actor->getHeldState())
        state->setThrowMaybe();
}

void setCarriedStateHeldMaybe(ksys::act::Actor* actor) {
    if (auto* state = actor->getHeldState())
        state->setHeld();
}

bool isCarried(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state && state->isHeld();
}

bool isCarriedStateThrownMaybe(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state && state->getType() == ksys::act::HeldState::Type::Thrown;
}

bool isCarriedStateHeldMaybe(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state && state->getType() == ksys::act::HeldState::Type::Held;
}

bool isCarriedStateDroppedMaybe(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state && state->getType() == ksys::act::HeldState::Type::Dropped;
}

bool isCarriedStatePutMaybe(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state && state->getType() == ksys::act::HeldState::Type::Put;
}

bool isCarriedStateThrowMaybe(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state && state->getType() == ksys::act::HeldState::Type::ThrowMaybe;
}

const sead::Vector3f& getCarriedThrowVelocityMaybe(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state ? state->getThrowVelocity() : sead::Vector3f::zero;
}

const sead::Matrix34f& getCarriedMtx(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state ? state->getRelativeMtx() : sead::Matrix34f::ident;
}

const sead::SafeString& getCarriedBoneName(ksys::act::Actor* actor) {
    auto* state = actor->getHeldState();
    return state ? state->getBoneName() : sead::SafeString::cEmptyString;
}

void resetCarriedStateMaybe(ksys::act::Actor* actor) {
    if (auto* state = actor->getHeldState())
        state->reset();
}

void setCarriedLinkActorMaybe(ksys::act::Actor* actor, ksys::act::Actor* carrier) {
    if (auto* state = actor->getHeldState())
        state->setCarrier(carrier);
}

void enableOnlyLockOnAndAutoAimAttClients(ksys::act::Actor* actor) {
    ksys::act::disableAllAttClients(actor);
    ksys::act::enableAttClient(actor, "LockOn");
    ksys::act::enableAttClient(actor, "AutoAim");
}

void setChemicalPowerEnabledAndResetVoltage(ksys::act::Actor* actor, bool enabled) {
    if (!actor)
        return;

    auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return;

    chemical->setPowerEnabledMaybe(enabled);
    if (!enabled)
        chemical->setVoltage(0);
}

bool checkASHoldEventStart(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                           s32 slot, s32 seq_bank) {
    auto* as_list = actor->getASList();
    if (as_list->checkEvent(event_id, info, slot, seq_bank,
                            &ksys::as::ASPlayer::checkHoldEventStart, true))
        return true;
    // The event may already be active when the animation starts.
    return as_list->callPlayer(0, 0, &ksys::as::ASPlayer::sub_7101163940) &&
           as_list->checkEvent(event_id, info, slot, seq_bank, &ksys::as::ASPlayer::checkHoldEvent,
                               true);
}

bool checkASAttackEventStart(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                             s32 seq_bank) {
    auto* as_list = actor->getASList();
    if (as_list->checkEvent(cAttackEvent, info, slot, seq_bank,
                            &ksys::as::ASPlayer::checkHoldEventStart, true))
        return true;
    // The event may already be active when the animation starts.
    return as_list->callPlayer(0, 0, &ksys::as::ASPlayer::sub_7101163940) &&
           as_list->checkEvent(cAttackEvent, info, slot, seq_bank,
                               &ksys::as::ASPlayer::checkHoldEvent, true);
}

bool checkASHoldEventEnd(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                         s32 slot, s32 seq_bank) {
    return actor->getASList()->checkEvent(event_id, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkHoldEventEnd, true);
}

bool checkASAttackEventEnd(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                           s32 seq_bank) {
    return actor->getASList()->checkEvent(cAttackEvent, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkHoldEventEnd, true);
}

bool checkASTriggerEvent(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                         s32 slot, s32 seq_bank) {
    return actor->getASList()->checkEvent(event_id, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkTriggerEvent, true);
}

bool checkASHoldEventActive(ksys::act::Actor* actor, s32 event_id, ksys::as::ASEventInfo* info,
                            s32 slot, s32 seq_bank) {
    return actor->getASList()->checkEvent(event_id, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkHoldEvent, true);
}

bool checkASAttackEventActive(ksys::act::Actor* actor, ksys::as::ASEventInfo* info, s32 slot,
                              s32 seq_bank) {
    return actor->getASList()->checkEvent(cAttackEvent, info, slot, seq_bank,
                                          &ksys::as::ASPlayer::checkHoldEvent, true);
}

void setLockOnAttClientFlag1(ksys::act::Actor* actor) {
    auto* attention = actor->getAttention();
    if (!attention)
        return;
    if (auto* client = attention->getClientByName("LockOn"))
        client->setFlags(1);
}

void clearLockOnAttClientFlag1(ksys::act::Actor* actor) {
    auto* attention = actor->getAttention();
    if (!attention)
        return;
    if (auto* client = attention->getClientByName("LockOn"))
        client->resetFlags(1);
}

}  // namespace uking::ai
