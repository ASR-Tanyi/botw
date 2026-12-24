#include "Game/Actor/AI/aiEscapeFromTargetFront.h"
#include <cmath>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraUtil.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EscapeFromTargetFront::EscapeFromTargetFront(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EscapeFromTargetFront::~EscapeFromTargetFront() = default;

bool EscapeFromTargetFront::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EscapeFromTargetFront::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = 0.0f;
    const s32 side = getEscapeSide();
    const auto& target_pos = getEnemyTargetPos(mActor);
    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    child_params.addInt(side, "RotDir", -1);
    changeChild("回転移動", &child_params);
}

// NON_MATCHING: position of the first setFinished block
void EscapeFromTargetFront::calc_() {
    ksys::Timer::update(&mTimer, 1.0f);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        setFinished();
        return;
    }

    if (child->isChangeable()) {
        if (mTimer >= *mMaxTime_s) {
            setFinished();
            return;
        }

        if (mTimer >= *mMinTime_s) {
            sead::Vector3f front;
            getTargetFrontDir(&front);
            const auto& target_pos = getEnemyTargetPos(mActor);
            sead::Vector3f diff = mActor->getMtx().getTranslation();
            diff -= target_pos;
            diff.y = 0.0f;
            diff.normalize();

            f32 angle;
            auto* target = getEnemyTargetLink(mActor);
            if (target && *mUseCameraFrontByTargetPlayer_s && ksys::act::isPlayerProfile(target)) {
                const f32 fovy = ksys::cam::getCameraFovy();
                angle = act::calcFovxFromFovy(fovy, ksys::cam::getCameraAspect()) * 0.5f;
            } else {
                angle = *mFrontAngle_s;
            }

            if (!(diff.dot(front) >= std::cos(angle))) {
                setFinished();
                return;
            }
        }
    }

    getCurrentChild()->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
}

void EscapeFromTargetFront::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EscapeFromTargetFront::getTargetFrontDir(sead::Vector3f* dir) const {
    sead::Vector3f front;
    auto* target = getEnemyTargetLink(mActor);
    if (*mUseCameraFrontByTargetPlayer_s && target && ksys::act::isPlayerProfile(target)) {
        ksys::cam::getCameraFrontDir(&front);
        front.y = 0.0f;
        front.normalize();
    } else {
        getEnemyTargetMtx(mActor).getBase(front, 2);
        front.y = 0.0f;
        front.normalize();
    }
    *dir = front;
}

s32 EscapeFromTargetFront::getEscapeSide() {
    sead::Vector3f front;
    getTargetFrontDir(&front);
    const auto& target_pos = getEnemyTargetPos(mActor);
    sead::Vector3f diff = mActor->getMtx().getTranslation();
    diff -= target_pos;
    diff.y = 0.0f;
    diff.normalize();

    const f32 cross = diff.x * front.z - diff.z * front.x;
    s32 side = 0;
    if (cross > std::sin(sead::Mathf::deg2rad(5.0f)))
        side = 1;
    else if (cross < -std::sin(sead::Mathf::deg2rad(5.0f)))
        side = -1;
    return side;
}

void EscapeFromTargetFront::loadParams_() {
    getStaticParam(&mMaxTime_s, "MaxTime");
    getStaticParam(&mMinTime_s, "MinTime");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mUseCameraFrontByTargetPlayer_s, "UseCameraFrontByTargetPlayer");
}

}  // namespace uking::ai
