#include "Game/Actor/AI/aiTargetPosAnchorOffsetSelf.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::ai {

TargetPosAnchorOffsetSelf::TargetPosAnchorOffsetSelf(const InitArg& arg) : TargetActorPos(arg) {}

TargetPosAnchorOffsetSelf::~TargetPosAnchorOffsetSelf() = default;

bool TargetPosAnchorOffsetSelf::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetPosAnchorOffsetSelf::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPosAnchorOffsetSelf::calc_() {
    TargetActorPos::calc_();
}

void TargetPosAnchorOffsetSelf::leave_() {
    TargetActorPos::leave_();
}

// NON_MATCHING: the size and the data pointer of the anchor buffer are only loaded once in the
// original
void TargetPosAnchorOffsetSelf::getTargetPos(sead::Vector3f* pos) {
    auto* object = mActor->getMapObject();
    if (!object || !object->getLinkData())
        return;

    auto& anchors = object->getLinkData()->mObjects;
    for (s32 i = 0; i < anchors.size(); ++i) {
        if (sead::SafeString(anchors(i)->getUnitConfigName()) != mAnchorName_s)
            continue;

        mActor->getMtx().getTranslation(*pos);
        *pos -= anchors(i)->getTranslate();
        pos->y = 0.0f;
        pos->normalize();
        *pos *= *mDist_s;
        *pos += anchors(i)->getTranslate();
        return;
    }
}

void TargetPosAnchorOffsetSelf::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

}  // namespace uking::ai
