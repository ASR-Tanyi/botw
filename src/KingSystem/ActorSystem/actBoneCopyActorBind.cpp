#include "KingSystem/ActorSystem/actBoneCopyActorBind.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {

BoneCopyActorBind::BoneCopyActorBind() = default;

void BoneCopyActorBind::init(sead::Heap* heap, gsys::Model* model) {
    finalize();
    const s32 num_bones = model->countBoneNum();
    if (num_bones > 0)
        mBones.tryAllocBuffer(num_bones, heap);
    mState = State::SearchBones;
}

void BoneCopyActorBind::finalize() {
    if (mState == State::Uninitialized)
        return;
    mBones.freeBuffer();
    mState = State::Uninitialized;
}

bool BoneCopyActorBind::update(Actor* actor) {
    auto* src_actor = getActor(actor);
    if (!src_actor)
        return false;
    auto* src_model = src_actor->getModel();
    if (!src_model)
        return false;

    auto* model = actor->getModel();
    actor->setMtxDirect(src_actor->getMtx());
    if (!mIgnoreScale) {
        actor->setScale(src_actor->getScale());
        model->setScale(src_model->getScale());
    }
    model->setMatrix(src_actor->getMtx());

    for (s32 i = 0; i < mNumBones; ++i) {
        const auto& bone = mBones[i];
        if (!bone.src.isValid() || !bone.dest.isValid()) {
            mState = State::SearchBones;
            break;
        }
    }

    if (mState == State::SearchBones) {
        mNumBones = 0;
        for (s32 i = 0; i < model->getUnits().size(); ++i) {
            auto* unit = model->getUnits().unsafeAt(i)->mModelUnit;
            for (s32 j = 0; j < unit->getBoneNum(); ++j) {
                const auto src_key = src_model->searchBone(unit->getBoneName(j));
                if (!src_key.isValid())
                    continue;
                mBones[mNumBones].src.search(src_model, src_key);
                mBones[mNumBones].dest.search(model, {i, j});
                ++mNumBones;
            }
        }
        mState = State::Ready;
    }

    for (s32 i = 0; i < mNumBones; ++i) {
        sead::Matrix34f mtx;
        sead::Vector3f scale;
        const auto& src_key = mBones[i].src.getKey();
        src_model->getUnits()
            .unsafeAt(src_key.model_unit_index)
            ->mModelUnit->getBoneLocalMatrix(&mtx, &scale, src_key.bone_index);
        model->setBoneLocalMatrix(mBones[i].dest.getKey(), mtx, scale);
    }
    return true;
}

bool BoneCopyActorBind::updateAfterWorldMatrix(Actor* actor) {
    return false;
}

}  // namespace ksys::act
