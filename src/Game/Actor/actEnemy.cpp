#include "Game/Actor/actEnemy.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttackInterval.h"

namespace uking::act {

static s32 getRandomTime(const s32& min, const s32& max) {
    return min == max ? min : sead::GlobalRandom::instance()->getS32Range(min, max);
}

// NON_MATCHING: addressing mode for the maximum
s32 RandomAttackInterval::next(f32 intensity) {
    switch (type) {
    case Type::Short:
        // Short → middle or long
        type = sead::GlobalRandom::instance()->getBool() ? Type::Long : Type::Middle;
        break;
    case Type::Long: {
        // Long → any type
        const u32 value = sead::GlobalRandom::instance()->getU32(3) +
                          sead::GlobalRandom::instance()->getU32(3);
        if (value != 2 && value != 3)
            type = value + 1 < 3 ? Type::Middle : Type::Long;
        else
            type = Type::Short;
        break;
    }
    default: {
        const u32 value = sead::GlobalRandom::instance()->getU32(3);
        if (value == 0)
            type = Type::Short;
        else
            type = value == 1 ? Type::Middle : Type::Long;
        break;
    }
    }

    const auto* param = actor->getParam()->getRes().mGParamList->getAttackInterval();
    s32 interval = 0;
    switch (type) {
    case Type::Short:
        interval = getRandomTime(param->mShortAttackTimeMin.ref(), param->mShortAttackTimeMax.ref());
        break;
    case Type::Middle:
        interval =
            getRandomTime(param->mMiddleAttackTimeMin.ref(), param->mMiddleAttackTimeMax.ref());
        break;
    case Type::Long:
        interval = getRandomTime(param->mLongAttackTimeMin.ref(), param->mLongAttackTimeMax.ref());
        break;
    }
    return interval * intensity;
}

void LastAttackInfo::set(ksys::act::BaseProcLink& link, const sead::Matrix34f& attack_mtx) {
    attacker = link;
    mtx = attack_mtx;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&attacker, &accessor);
    previous_pos = accessor.getPreviousPos2();
    is_arrow = false;
    if (ksys::act::hasTag(&link, ksys::act::tags::Arrow)) {
        mtx.setTranslation(mtx.getTranslation() - accessor.getVelocity());
        previous_pos -= accessor.getVelocity();
        is_arrow = true;
    }
    velocity = accessor.getVelocity();
    _5c = false;
}

}  // namespace uking::act
