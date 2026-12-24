#include "Game/Actor/AI/aiTargetExistSelect.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

TargetExistSelect::TargetExistSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetExistSelect::~TargetExistSelect() = default;

bool TargetExistSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetExistSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* target = getEnemyTargetLink(mActor);
    bool exists = target && target->hasProc();
    if (!exists) {
        auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
        exists = links && !act::noNoticedActorLinkHasFlags(links, 0x10);
    }
    if (exists)
        changeChild("いる", params);
    else
        changeChild("いない", params);
}

void TargetExistSelect::calc_() {}

void TargetExistSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetExistSelect::loadParams_() {}

}  // namespace uking::ai
