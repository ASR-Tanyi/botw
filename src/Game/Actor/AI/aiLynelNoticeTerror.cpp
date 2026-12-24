#include "Game/Actor/AI/aiLynelNoticeTerror.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

LynelNoticeTerror::LynelNoticeTerror(const InitArg& arg) : EnemyNoticeTerror(arg) {}

LynelNoticeTerror::~LynelNoticeTerror() = default;

bool LynelNoticeTerror::init_(sead::Heap* heap) {
    return EnemyNoticeTerror::init_(heap);
}

void LynelNoticeTerror::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeTerror::enter_(params);
}

void LynelNoticeTerror::calc_() {
    EnemyNoticeTerror::calc_();
}

void LynelNoticeTerror::leave_() {
    EnemyNoticeTerror::leave_();
}

void LynelNoticeTerror::noticeTerrorSource() {
    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (links && !links->hasLinkWithFlags(mSource.link, 2, false))
        links->addFlags(mSource.link, 2);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mSource.link, &accessor);
    changeToEscape();
}

void LynelNoticeTerror::loadParams_() {
    EnemyNoticeTerror::loadParams_();
}

}  // namespace uking::ai
