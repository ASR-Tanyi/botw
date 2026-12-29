#include "KingSystem/ActorSystem/actStopTimerUtil.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Resource/Actor/resResourceModelList.h"

namespace ksys::act {

void getStopTimerPos(sead::Vector3f* pos, Actor* actor) {
    actor->m56(pos);

    if (!actor->getParam() || !actor->getParam()->getRes().mModelList)
        return;

    InfoData::Locator locator;
    if (!actor->getParam()->getRes().mModelList->getLocatorInfo(
            &locator, InfoData::Locator::Type::StopTimerPos)) {
        return;
    }

    sead::Matrix34f mtx = actor->getMtx();
    mtx.setTranslation(*pos);
    sead::Matrix34f locator_mtx;
    calcLocatorMtx(&locator_mtx, mtx, actor->getScale(), locator);
    locator_mtx.getTranslation(*pos);
}

bool getStopTimerPos(sead::Vector3f* pos, const ActorLinkConstDataAccess& accessor) {
    return accessor.getStopTimerPos(pos);
}

void getStopTimerMtx(sead::Matrix34f* mtx, Actor* actor) {
    sead::Vector3f pos;
    getStopTimerPos(&pos, actor);

    auto* model = actor->getModel();
    auto* unit = model ? model->getUnits().unsafeAt(0)->mModelUnit : nullptr;
    if (unit)
        mtx->makeS(unit->getBoundingSpheres()[0].getRadius() * actor->getScale());
    else
        mtx->makeS(actor->getScale());
    mtx->setTranslation(pos);
}

}  // namespace ksys::act
