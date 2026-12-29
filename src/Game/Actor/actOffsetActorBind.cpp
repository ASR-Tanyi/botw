#include "Game/Actor/actOffsetActorBind.h"
#include <gsys/gsysModel.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::act {

OffsetActorBind::OffsetActorBind() = default;

bool OffsetActorBind::update(ksys::act::Actor* actor) {
    if (mBodyActor.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        acquireActor(&mBodyActor, &accessor);

        sead::Matrix34f mtx;
        if (mBodyName.isEmpty()) {
            if (!accessor.getMainBodyMtx(&mtx))
                return false;
        } else {
            if (!accessor.getBodyMtx(&mtx, mBodyName))
                return false;
        }

        mtx = mtx * mOffset;
        actor->setMtxDirect(mtx);
        if (_18)
            ksys::act::setPhysicsTransform(actor, mtx);
    } else {
        auto* model = getModel(actor);
        if (!model)
            return false;

        const sead::Matrix34f mtx = model->getMatrix() * mOffset;
        actor->setMtxDirect(mtx);
        if (_18)
            ksys::act::setPhysicsTransform(actor, mtx);
    }
    return true;
}

}  // namespace uking::act
