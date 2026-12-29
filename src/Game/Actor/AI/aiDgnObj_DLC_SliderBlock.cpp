#include "Game/Actor/AI/aiDgnObj_DLC_SliderBlock.h"
#include <gsys/gsysModel.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

DgnObj_DLC_SliderBlock::DgnObj_DLC_SliderBlock(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DgnObj_DLC_SliderBlock::~DgnObj_DLC_SliderBlock() = default;

bool DgnObj_DLC_SliderBlock::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DgnObj_DLC_SliderBlock::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DgnObj_DLC_SliderBlock::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool DgnObj_DLC_SliderBlock::updateForPreDelete() {
    return true;
}

// Makes sure that the model only moves along the X axis.
bool DgnObj_DLC_SliderBlock::updateAfterWorldMatrix(ksys::act::Actor* actor) {
    auto* body = mActor->getMainBody();
    auto* model = mActor->getModel();
    if (!body || !model)
        return false;

    sead::Matrix34f mtx;
    mActor->getHomeMtx(&mtx);
    sead::Vector3f axis;
    mtx.getBase(axis, 0);
    sead::Vector3f home_pos;
    mtx.getTranslation(home_pos);
    if (mActor->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_40)) {
        sead::Vector3f pos;
        body->getPosition(&pos);
        mDistance = axis.dot(pos - home_pos);
    }
    mtx.setTranslation(home_pos + axis * mDistance);
    model->setMatrix(mtx);
    model->updateWorldMatrix();
    return true;
}

void DgnObj_DLC_SliderBlock::loadParams_() {}

bool DgnObj_DLC_SliderBlock::handleMessage_(const ksys::Message* message) {
    if (message && message->getType() == ksys::MessageType(0x3000003)) {
        if (auto* body = mActor->getMainBody()) {
            body->setMaxLinearVelocity(1.0f);
            body->setMaxAngularVelocity(1.0f);
        }
    }
    return false;
}

}  // namespace uking::ai
