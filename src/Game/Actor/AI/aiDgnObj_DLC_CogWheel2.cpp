#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel2.h"
#include <gsys/gsysModel.h>
#include "Game/GearMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::ai {

DgnObj_DLC_CogWheel2::DgnObj_DLC_CogWheel2(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DgnObj_DLC_CogWheel2::~DgnObj_DLC_CogWheel2() {
    if (mConstraint) {
        ksys::phys::Constraint::destroy(mConstraint);
        mConstraint = nullptr;
    }
}

bool DgnObj_DLC_CogWheel2::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DgnObj_DLC_CogWheel2::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DgnObj_DLC_CogWheel2::calc_() {
    ksys::act::ai::Ai::calc_();
}

void DgnObj_DLC_CogWheel2::leave_() {
    ksys::act::ai::Ai::leave_();
}

// Makes sure that the model does not move away from the axis of the wheel.
// NON_MATCHING: the return value is set at the beginning in the original
bool DgnObj_DLC_CogWheel2::updateAfterWorldMatrix(ksys::act::Actor* actor) {
    if (actor) {
        auto* body = actor->getMainBody();
        if (body) {
            auto* model = actor->getModel();
            if (model) {
                sead::Matrix34f mtx;
                actor->getHomeMtx(&mtx);
                const sead::Vector3f home_pos = mtx.getTranslation();
                const sead::Vector3f axis = mtx.getBase(2);
                sead::Vector3f pos;
                body->getPosition(&pos);
                mtx.setTranslation(home_pos + axis * axis.dot(pos - home_pos));
                model->setMatrix(mtx);
                model->updateWorldMatrix();
                return true;
            }
        }
    }
    return false;
}

// NON_MATCHING: the original also checks whether the message is null
bool DgnObj_DLC_CogWheel2::handleMessage_(const ksys::Message* message) {
    auto* mgr = GearMgr::instance();
    if (!mgr || !mActor)
        return false;

    if (mgr->isActorRegistered(mActor)) {
        if (message->getType() == ksys::MessageType(0x3000003)) {
            mgr->setStopped(true);
            ksys::xlink::xlinkSetProperty(mActor, 3, 0.0f, false);
        } else if (message->getType() == ksys::MessageType(0x3000004)) {
            mgr->setStopped(false);
            return true;
        }
    } else {
        if (message->getType() == ksys::MessageType(0x3000003)) {
            requestRegisterToGearMgr();
            ksys::xlink::xlinkSetProperty(mActor, 3, 0.0f, false);
        } else if (message->getType() == ksys::MessageType(0x3000004)) {
            cancelGearMgrRegisterRequest();
            return true;
        }
    }
    return false;
}

void DgnObj_DLC_CogWheel2::registerToGearMgr() {
    if (GearMgr::instance() && mActor)
        GearMgr::instance()->registerActor(mActor, *mJoinSystemGroup_m);
}

void DgnObj_DLC_CogWheel2::unregisterFromGearMgr() {
    if (GearMgr::instance() && mActor)
        GearMgr::instance()->unregisterActor(mActor);
}

void DgnObj_DLC_CogWheel2::requestRegisterToGearMgr() {
    if (GearMgr::instance() && mActor)
        GearMgr::instance()->requestRegisterActor(mActor, *mJoinSystemGroup_m);
}

void DgnObj_DLC_CogWheel2::cancelGearMgrRegisterRequest() {
    if (GearMgr::instance() && mActor)
        GearMgr::instance()->cancelRegisterRequest(mActor);
}

void DgnObj_DLC_CogWheel2::loadParams_() {
    getStaticParam(&mCorrectConstraint_s, "CorrectConstraint");
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mRegistFromBeginning_m, "RegistFromBeginning");
    getMapUnitParam(&mJoinSystemGroup_m, "JoinSystemGroup");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

}  // namespace uking::ai
