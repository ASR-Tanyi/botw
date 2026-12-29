#include "Game/Actor/AI/aiGyroActivateTerminal.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GyroActivateTerminal::GyroActivateTerminal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GyroActivateTerminal::~GyroActivateTerminal() = default;

bool GyroActivateTerminal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GyroActivateTerminal::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mAttentionBinder.reset();
    ksys::act::enableAttClient(actor, "BootPStop");
    mIsPlayerControlActive = false;
    changeChild("待機");
    mIsPlayerControlActive = false;
}

void GyroActivateTerminal::calc_() {
    getCurrentChild();
    if (isCurrentChild("待機")) {
        if (mAttentionBinder.isReceived()) {
            auto* actor = mActor;
            mAttentionBinder.reset();
            ksys::act::disableAttClient(actor, "BootPStop");
            mIsPlayerControlActive = false;
            changeChild("起動");
        }
    } else if (isCurrentChild("起動")) {
        const bool was_active = mIsPlayerControlActive;
        bool is_active;
        {
            ksys::act::ActorLinkConstDataAccess player;
            act::PlayerInfo::acquirePlayer(&player);
            is_active = act::PlayerBase::isPlayerControlActiveMaybe(player);
        }
        if (was_active) {
            if (!is_active) {
                auto* actor = mActor;
                mAttentionBinder.reset();
                ksys::act::enableAttClient(actor, "BootPStop");
                mIsPlayerControlActive = false;
                changeChild("待機");
            }
        } else if (is_active) {
            mIsPlayerControlActive = true;
        }
    }
}

bool GyroActivateTerminal::handleMessage_(const ksys::Message* message) {
    if (isCurrentChild("待機") && mAttentionBinder.receive(*message))
        return true;
    return false;
}

void GyroActivateTerminal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GyroActivateTerminal::loadParams_() {}

}  // namespace uking::ai
