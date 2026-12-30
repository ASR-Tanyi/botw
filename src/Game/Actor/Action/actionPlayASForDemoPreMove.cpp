#include "Game/Actor/Action/actionPlayASForDemoPreMove.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

PlayASForDemoPreMove::PlayASForDemoPreMove(const InitArg& arg) : PlayASForDemo(arg) {}

PlayASForDemoPreMove::~PlayASForDemoPreMove() = default;

bool PlayASForDemoPreMove::init_(sead::Heap* heap) {
    return PlayASForDemo::init_(heap);
}

void PlayASForDemoPreMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForDemo::enter_(params);

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    auto* model = actor->getModel();
    auto* body = actor->getMainBody();

    sead::Matrix34f mtx;
    actor->getHomeMtx(&mtx);
    if (as_list && model) {
        sead::Vector3f home_pos;
        home_pos.z = mtx(2, 3);
        home_pos.y = mtx(1, 3);
        home_pos.x = mtx(0, 3);

        sead::Matrix34f anim_mtx;
        as_list->sub_710115D4A4(0.0f, &anim_mtx, true);
        const sead::Vector3f start_pos = anim_mtx.getTranslation();
        const f32 num_frames = as_list->callPlayer(getTargetIndex(), getSeqBank(),
                                                   &ksys::as::ASPlayer::getFrameCountMaybe);
        as_list->sub_710115D4A4(num_frames, &anim_mtx, true);
        as_list->sub_710115F1D8(0.0f, 0, 0);
        mtx.setTranslation(home_pos - (anim_mtx.getTranslation() - start_pos));
    }

    if (body) {
        if (body->isAddedToWorld()) {
            actor->setMtx(mtx, false, true);
        } else {
            actor->setMtx(mtx, true, true);
            actor->nullsub_4648();
            body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions{true});
        }
    }

    setFinished();
}

void PlayASForDemoPreMove::leave_() {
    PlayASForDemo::leave_();
}

void PlayASForDemoPreMove::loadParams_() {
    PlayASForDemo::loadParams_();
}

void PlayASForDemoPreMove::calc_() {}

}  // namespace uking::action
