#include "Game/Actor/Action/actionSetGetFlagByActorName.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

SetGetFlagByActorName::SetGetFlagByActorName(const InitArg& arg) : SetFlag(arg) {}

SetGetFlagByActorName::~SetGetFlagByActorName() = default;

bool SetGetFlagByActorName::oneShot_() {
    const sead::SafeString tags = act::getCanGetItemTags();
    sead::FixedSafeString<32> tag;
    for (auto it = tags.tokenBegin(","), end = tags.tokenEnd(","); it != end; ++it) {
        it.get(&tag);
        if (ksys::act::hasTag(mActorName_d, tag))
            return SetFlag::oneShot_();
    }
    return false;
}

bool SetGetFlagByActorName::init_(sead::Heap* heap) {
    return SetFlag::init_(heap);
}

void SetGetFlagByActorName::loadParams_() {
    SetFlag::loadParams_();
    getDynamicParam(&mActorName_d, "ActorName");
}

void SetGetFlagByActorName::makeFlagName() {
    sead::FixedSafeString<64> name;
    if (!ksys::act::getSameGroupActorName(&name, mActorName_d))
        name = mActorName_d;
    mFlagName.format("IsGet_%s", name.cstr());
}

}  // namespace uking::action
