#include "Game/Actor/AI/aiSwimEnemyNormal.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

SwimEnemyNormal::NoticeType SwimEnemyNormal::getNoticeType(s32 idx) const {
    static constexpr sead::SafeArray<NoticeType, 4> sNoticeTypes{{
        NoticeType::Player,
        NoticeType::Sound,
        NoticeType::SuspiciousPerson,
        NoticeType::Attack,
    }};
    return sNoticeTypes.mBuffer[idx];
}

SwimEnemyNormal::SwimEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

SwimEnemyNormal::~SwimEnemyNormal() = default;

inline void SwimEnemyNormal::changeForm(Form form, const char* name) {
    auto* controller = mActor->getCharacterController();
    if (!controller || !mActor->getPhysics())
        return;
    const s32 idx = mActor->getPhysics()->findCharacterFormIndexMaybe(name);
    if (idx < 0)
        return;
    controller->changeFormMaybe(idx);
    mForm = form;
}

void SwimEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
    if (isForwardPathClear())
        changeForm(Form::Swimming, "Swimming");
}

void SwimEnemyNormal::calc_() {
    EnemyNormal::calc_();
    updateForm();
}

void SwimEnemyNormal::updateForm() {
    switch (mForm) {
    case Form::Standing:
        if (mActor->get68f() && isForwardPathClear())
            changeForm(Form::Swimming, "Swimming");
        break;
    case Form::Swimming:
        if (!mActor->get68f())
            changeForm(Form::Standing, "Standing");
        break;
    }
}

void SwimEnemyNormal::leave_() {
    EnemyNormal::leave_();
    changeForm(Form::Standing, "Standing");
}

bool SwimEnemyNormal::shouldGiveUpMaybe() {
    sead::Vector3f center_pos;
    getTerritoryCenterPos(&center_pos);
    if ((center_pos - mActor->getMtx().getTranslation()).length() > 5.0f)
        return true;
    return EnemyNormal::shouldGiveUpMaybe();
}

void SwimEnemyNormal::getNoticeResponse(NoticeResponse* response, s32 idx) {
    const auto type = getNoticeType(idx);
    if (isCurrentChild("待機") || isCurrentChild("諦め"))
        response->type = type;
    else if (isCurrentChild("音気づき"))
        response->type = type != NoticeType::Sound ? type : NoticeType::None;
    else if (isCurrentChild("攻撃反応"))
        response->type = type == NoticeType::Player ? NoticeType::Player : NoticeType::None;
    else
        EnemyNormal::getNoticeResponse(response, idx);
}

void SwimEnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) {
    if (isCurrentChild("攻撃反応") || isCurrentChild("見失い") || isCurrentChild("諦め"))
        response->type = NoticeType::None;
    else
        EnemyNormal::getNoticeResponse(response, idx);
}

void SwimEnemyNormal::getNextStateOnChildEnd(NextStateInfo* next) {
    if (isCurrentChild("攻撃反応") || isCurrentChild("見失い"))
        next->state = NextState::WaitOrGiveUp;
    else if (isCurrentChild("プレイヤー発見") || isCurrentChild("音気づき"))
        EnemyNormal::getNextStateOnChildEnd(next);
    else
        next->state = NextState::None;
}

void SwimEnemyNormal::getNextStateOnChildChangeable(NextStateInfo* next) {
    if ((isCurrentChild("プレイヤー発見") || isCurrentChild("不審者発見")) &&
        isTargetOutsideTerritory(true)) {
        auto* target = getEnemyTargetLink(mActor);
        if (target && ksys::act::isPlayerProfile(target))
            next->flags.set(2);
        next->state = NextState::WaitOrGiveUp;
    } else {
        EnemyNormal::getNextStateOnChildChangeable(next);
    }
}

bool SwimEnemyNormal::isForwardPathClear() const {
    if (!mActor)
        return false;

    const auto& mtx = mActor->getMtx();
    const auto front = mtx.getBase(2);
    const auto pos = mtx.getTranslation();
    sead::Vector3f start = pos - front * 1.5f;
    start.y += 2.0f;
    sead::Vector3f end = pos + front * 3.5f;
    end.y += 2.0f;

    ksys::phys::RayCastBodyQuery query{nullptr, ksys::phys::GroundHit::HitAll};
    query.setStartAndEnd(start, end);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityTree);
    return !query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

void SwimEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

}  // namespace uking::ai
