#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actAttentionBinder.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actMessageSender.h"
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
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actHeldState.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/System/VFR.h"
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

void callDeleteAndCreateDropAndEmit(ksys::act::Actor* actor, s32 emit_type) {
    if (!actor->isDeletedOrDeleting())
        actor->killWithDropsAndEffects(emit_type);
}

bool isWeatherRaining() {
    auto* mgr = ksys::world::Manager::instance();
    if (!mgr)
        return false;
    auto* weather_mgr = mgr->getWeatherMgr();
    return weather_mgr && weather_mgr->isRaining();
}

bool addPlayerPosToParamPack(ksys::act::ai::InlineParamPack* params, const char* name) {
    auto& player_link = act::getPlayerLink();
    if (!player_link.hasProc()) {
        params->addVec3(sead::Vector3f::zero, name, -1);
        return false;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&player_link, &accessor);
    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);
    params->addVec3(pos, name, -1);
    return true;
}

ksys::act::Actor* getRideHorseActor(ksys::act::Actor* actor) {
    auto* info = actor->getRideInfo();
    if (!info)
        return nullptr;
    return sead::DynamicCast<ksys::act::Actor>(info->getMountLink().getProc(nullptr, info->mActor));
}

void setBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor, const sead::Vector3f& pos) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->startLookAt();
        spine->setBattleMode();
        spine->resetStateFlags40And80();
        spine->setLookAtPos(pos);
    }
}

void setBoneControlLookAtPosWithFlags(ksys::act::Actor* actor, const sead::Vector3f& pos, bool a3,
                                      bool a4) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->startLookAt();
        spine->setBattleMode();
        spine->setStateFlags40And80Maybe(a4, a3);
        spine->setLookAtPos(pos);
    }
}

void clearBoneControlLookAtPosWithFlags(ksys::act::Actor* actor) {
    if (auto* spine = getActorBoneControlSpine(actor)) {
        spine->resetBattleMode();
        spine->resetStateFlags40And80();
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
        npc->setFlag(0x80, enabled);
}

bool isNpcThreatReactionEnabledMaybe(ksys::act::Actor* actor) {
    auto* npc = sead::DynamicCast<act::NPC>(actor);
    return npc && npc->getFlags().isOn(0x80);
}

void setNpcFlagBit400(ksys::act::Actor* actor, bool on) {
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->setFlag(0x400, on);
}

void setNpcFlagBit2000(ksys::act::Actor* actor, bool on) {
    if (auto* npc = sead::DynamicCast<act::NPC>(actor))
        npc->setFlag(0x2000, on);
}

bool isLinkedNpcFlagBit2000Set(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return act::NPC::isFlagBit2000Set(accessor);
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
                             const sead::SafeString* dir, f32 a5, const sead::BitFlag8* a6, s32 a7,
                             s32 a8, s32 a9, s32 a10) {
    sead::FixedSafeString<9> dir_type;
    if (dir)
        getFirstCommaToken(&dir_type, *dir);

    act::WeaponAttackRequest request;
    request.type = 0;
    request.attack_flags = attack_flags;
    request._8 = a3;
    request._c = a5;
    request.dir = act::parseAttackDirType(&dir_type);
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
                                  const sead::SafeString* dir, f32 a5, const sead::BitFlag8* a6,
                                  s32 a7, s32 a8, s32 a9, s32 a10) {
    sead::FixedSafeString<9> dir_type;
    if (dir)
        getFirstCommaToken(&dir_type, *dir);

    act::WeaponAttackRequest request;
    request.type = 0;
    request.attack_flags = attack_flags;
    request._8 = a3;
    request._c = a5;
    request.dir = act::parseAttackDirType(&dir_type);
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
                                   f32 a3, const sead::SafeString* dir, f32 a5,
                                   const sead::BitFlag8* a6, s32 a7) {
    sead::FixedSafeString<9> dir_type;
    if (dir)
        getFirstCommaToken(&dir_type, *dir);

    act::WeaponAttackRequest request;
    request.type = 2;
    request.attack_flags = attack_flags;
    request._8 = a3;
    request._c = a5;
    request.dir = act::parseAttackDirType(&dir_type);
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
        auto* weapon = sead::DynamicCast<act::Weapon>(weapons->getEquippedWeapon(weapon_idx));
        return weapon && (weapon->getArrowStateMaybe() == 1 || weapon->getArrowStateMaybe() == 2);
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
    return enemy && enemy->getTargetLink().hasProc();
}

bool isEnemyTargetPlayer(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy && ksys::act::isPlayerProfile(&enemy->getTargetLink());
}

ksys::act::BaseProcLink* getEnemyTargetLink(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? &enemy->getTargetLink() : nullptr;
}

bool isEnemyTargetRiding(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetLink(), &accessor);
    return accessor.isRidingMaybe();
}

bool isEnemyTargetSwimming(ksys::act::Actor* actor, f32 depth) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetLink(), &accessor);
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
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    return !query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

const sead::Vector3f& getEnemyTargetPos(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? enemy->getTargetPos() : sead::Vector3f::zero;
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
        return ksys::act::gDummyProcLink;
    return enemy->getTargetInfo().link;
}

const sead::Vector3f& getEnemyTargetVelocity(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetLink(), &accessor);
    return accessor.getVelocity();
}

const sead::Vector3f& getEnemyTargetAttentionPos(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? enemy->getTargetAttentionPos() : sead::Vector3f::zero;
}

const sead::Matrix34f& getEnemyTargetMtx(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? enemy->getTargetMtx() : sead::Matrix34f::ident;
}

s32 getEnemyTargetStateMaybe(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? enemy->getTargetState() : 0;
}

bool enemyHasTargetNotInState2To4(ksys::act::Actor* actor) {
    if (!hasEnemyTarget(actor))
        return false;
    const s32 state = getEnemyTargetStateMaybe(actor);
    return state < 2 || state > 4;
}

const sead::Vector3f& getEnemyNoticePos(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    return enemy ? enemy->getNoticePos() : sead::Vector3f::zero;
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

void startThrownPhysics(ksys::act::Actor* actor, s32 a2, u8 a3, bool a4, bool a5, bool a6,
                        bool a7) {
    auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(&actor->getPhysicsUserTag());
    if (!tag)
        return;

    if (auto* controller = actor->getCharacterController())
        controller->setEntityMotionFlag8(true);

    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Body().cstr())) {
        const s32 num = bodies->getRigidBodies().size();
        for (s32 i = 0; i < num; ++i)
            bodies->getRigidBody(i)->setEntityMotionFlag8(true);
    }

    tag->setThrownMaybe(a2, a3, a4, a5, a6, a7);
}

void setCharacterControllerThrownTagMaybe(ksys::phys::CharacterController* controller, s32 a2,
                                          u8 a3, bool a4, bool a5, bool a6, bool a7) {
    controller->setEntityMotionFlag8(true);
    if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(controller->getUserTag()))
        tag->setThrownMaybe(a2, a3, a4, a5, a6, a7);
}

void setRigidBodyThrownTagMaybe(ksys::phys::RigidBody* body, s32 a2, u8 a3, bool a4, bool a5,
                                bool a6, bool a7) {
    body->setEntityMotionFlag8(true);
    if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag()))
        tag->setThrownMaybe(a2, a3, a4, a5, a6, a7);
}

void stopThrownPhysics(ksys::act::Actor* actor) {
    auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(&actor->getPhysicsUserTag());
    if (!tag)
        return;

    if (auto* controller = actor->getCharacterController())
        controller->setEntityMotionFlag8(false);

    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Body().cstr())) {
        const s32 num = bodies->getRigidBodies().size();
        for (s32 i = 0; i < num; ++i)
            bodies->getRigidBody(i)->setEntityMotionFlag8(false);
    }

    tag->resetThrownMaybe();
}

void resetCharacterControllerThrownTagMaybe(ksys::phys::CharacterController* controller) {
    controller->setEntityMotionFlag8(false);
    if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(controller->getUserTag()))
        tag->resetThrownMaybe();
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

bool calcFixedAngleShootVelocity(sead::Vector3f* velocity, ksys::act::Actor* actor,
                                 const sead::Vector3f& target, f32 a4, f32 a5) {
    if (!actor)
        return false;

    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    return calcFixedAngleLaunchVelocity(velocity, target, gravity, a4, a5);
}

bool calcProjectileLaunchVelocityWithGravity(sead::Vector3f* velocity, ksys::act::Actor* actor,
                                             const sead::Vector3f& target, f32 speed) {
    if (!actor || sead::Mathf::equalsEpsilon(0.0f, speed))
        return false;

    sead::Vector3f gravity;
    act::getActorGravityPerFrame(&gravity, actor);
    return act::calcProjectileLaunchVelocity(velocity, sead::Vector3f::zero, target, speed,
                                             gravity.y);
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

void switchToTreeTrunkModelDefault(ksys::act::Actor* actor) {
    switchToTreeTrunkModel(actor, 0, -1);
}

void calcHorizontalSideDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                           const sead::Vector3f& front) {
    if (!actor)
        return;

    const sead::Vector3f up = sead::Vector3f::ey;
    sead::Vector3f side;
    side.setCross(up, front);
    side.y = 0;
    side.normalize();
    dir->e = side.e;
}

bool sendMessageToRegistedBroadCastTag(ksys::act::Actor* actor, act::MessageSender* sender,
                                       ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::findLinkedActor(&accessor, actor, "RegistedActorMessageBroadCastTag");
    if (!accessor.hasProc())
        return false;

    if (link)
        accessor.linkAcquire(link);
    sender->sendMessageToAccessor(accessor, true);
    return true;
}

// NON_MATCHING: the order of two operands
bool isPlayerFartherThan100(ksys::act::Actor* actor) {
    auto* x = actor->get598();
    if (x && x->_1c != 1) {
        const sead::Vector3f pos = actor->getMtx().getTranslation();
        if ((act::getPlayerPosition() - pos).length() > 100.0f)
            return true;
    }
    return false;
}

bool handleGetItemMessage(const ksys::Message* message, act::RearmingAttentionBinder* binder,
                          ksys::act::Actor* actor, ksys::act::Actor* item) {
    if (message->getType() != ksys::MessageType(0x8000071))
        return binder->receiveItemMessage(message, actor, item);

    if (!item)
        item = actor;
    if (act::itemCanGetPouch(item) || act::itemCanNotGetPouch(item)) {
        binder->mIsSold = false;
        if (act::triggerGetItemDemo(item, binder->_38 == 1, false))
            binder->mIsDemoStarted = true;
        else
            binder->setReceived(*message);
    }
    return true;
}

bool willHitGroundThisFrame(ksys::act::Actor* actor) {
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    if (actor->getVelocity().y >= 0)
        return false;

    sead::Vector3f next_pos = pos;
    next_pos += actor->getVelocity() * ksys::VFR::instance()->getDeltaFrame();
    return act::rayCastGroundObjectRope(
        pos, next_pos, 0, ksys::phys::RayCast::NormalCheckingMode::_0, nullptr, nullptr, nullptr);
}

bool isBeeTarget(ksys::act::BaseProcLink* link) {
    return ksys::act::hasTag(link, 0xa7e979db) || ksys::act::isPlayerProfile(link);
}

void setRagdollConstraintsEnabled(ksys::act::Actor* actor, bool enabled) {
    auto* physics = actor->getPhysics();
    if (!physics)
        return;
    auto* ragdoll = physics->getRagdollInstance();
    if (!ragdoll)
        return;

    const s32 num = ragdoll->getNumConstraints();
    for (s32 i = 0; i < num; ++i)
        ragdoll->enableConstraint(i, enabled);
}

bool isEnemyForceTiredLOD(ksys::act::Actor* actor) {
    auto* global = ksys::act::GlobalParameter::instance();
    if (!global)
        return false;
    auto* param = global->getGlobalParam();
    if (!param)
        return false;

    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    const f32 time = enemy ? enemy->getForceTiredLODCountMaybe() : 0;
    return time >= param->mEnemyForceTiredLODCount.ref();
}

act::NavSearchControl* getEnemyNavSearchControl(ksys::act::Actor* actor) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        return enemy->getNavSearchControl();
    return nullptr;
}

void requestEnemyNavSearchControl(ksys::act::Actor* actor) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        enemy->requestNavSearchControl();
}

void getDamageImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                        act::DamageManagerBase* damage_mgr) {
    sead::Vector3f impact_dir = sead::Vector3f::zero;
    if (!damage_mgr || !damage_mgr->getDamageDirection(&impact_dir)) {
        actor->getMtx().getBase(impact_dir, 2);
        impact_dir.normalize();
        impact_dir = -impact_dir;
    }
    *dir = impact_dir;
}

void getDamageImpactDirOrBackwardMaybe(sead::Vector3f* dir, ksys::act::Actor* actor,
                                       act::DamageManagerBase* damage_mgr) {
    sead::Vector3f impact_dir = sead::Vector3f::zero;
    if (!damage_mgr || !damage_mgr->getDamageDirNormalized(&impact_dir)) {
        actor->getMtx().getBase(impact_dir, 2);
        impact_dir.normalize();
        impact_dir = -impact_dir;
    }
    *dir = impact_dir;
}

// NON_MATCHING: the size and the data pointer of the anchor buffer are only loaded once in the
// original
void calcAnchorOffsetTargetPos(sead::Vector3f* pos, ksys::act::Actor* actor,
                               const sead::SafeString& anchor_name, f32 distance) {
    auto* object = actor->getMapObject();
    if (object && object->getLinkData()) {
        auto& anchors = object->getLinkData()->mObjects;
        for (s32 i = 0; i < anchors.size(); ++i) {
            if (sead::SafeString(anchors(i)->getUnitConfigName()) != anchor_name)
                continue;

            pos->set(getEnemyTargetPos(actor));
            *pos -= anchors(i)->getTranslate();
            pos->y = 0.0f;
            pos->normalize();
            *pos *= distance;
            *pos += anchors(i)->getTranslate();
            return;
        }
    }
    actor->getHomePos(pos);
}

// NON_MATCHING: the return value is materialized separately for each return
bool sendMessageToLinkedActorsByTag(ksys::act::Actor* actor, act::MessageSender* sender,
                                    const char* tag) {
    if (sead::SafeString(tag).isEmpty())
        return false;

    auto* object = actor->getMapObject();
    if (!object || !object->getLinkData())
        return false;

    bool sent = false;
    for (auto* linked_object : object->getLinkData()->mObjects) {
        if (!linked_object)
            continue;
        ksys::act::ActorLinkConstDataAccess accessor;
        linked_object->getActorWithAccessor(accessor);
        if (accessor.hasProc() && accessor.hasTag(tag)) {
            sender->sendMessageToAccessor(accessor, true);
            sent = true;
        }
    }
    return sent;
}

// NON_MATCHING: the return value is materialized separately for each return
bool sendMessageToLinkedActorsByTagOnProcessingThread(ksys::act::Actor* actor,
                                                      act::MessageSender* sender, const char* tag) {
    if (sead::SafeString(tag).isEmpty())
        return false;

    auto* object = actor->getMapObject();
    if (!object || !object->getLinkData())
        return false;

    bool sent = false;
    for (auto* linked_object : object->getLinkData()->mObjects) {
        if (!linked_object)
            continue;
        ksys::act::ActorLinkConstDataAccess accessor;
        linked_object->getActorWithAccessor(accessor);
        if (accessor.hasProc() && accessor.hasTag(tag)) {
            sender->sendMessageToAccessorOnProcessingThread(accessor, true);
            sent = true;
        }
    }
    return sent;
}

}  // namespace uking::ai
