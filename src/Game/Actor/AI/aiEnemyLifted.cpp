#include "Game/Actor/AI/aiEnemyLifted.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

EnemyLifted::EnemyLifted(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyLifted::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyLifted::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyLifted::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyLifted::loadParams_() {}

bool EnemyLifted::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x8000002)) {
        auto* player = sead::DynamicCast<act::PlayerBase>(mActor->getConnectedCalcParent());
        auto* actor = mActor;
        actor->resetConnectedCalcParent(false);
        if (isCurrentChild("所持")) {
            if (auto* physics = actor->getPhysics())
                physics->setFlag800();
            changeToHurl(sead::Vector3f::zero, player != nullptr);
        }
        return true;
    }
    return false;
}

}  // namespace uking::ai
