#include "Game/Actor/Action/actionChemicalAttack.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

ChemicalAttack::ChemicalAttack(const InitArg& arg) : EmitAttackBase(arg) {}

ChemicalAttack::~ChemicalAttack() = default;

bool ChemicalAttack::init_(sead::Heap* heap) {
    return EmitAttackBase::init_(heap);
}

void ChemicalAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    EmitAttackBase::enter_(params);
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->sub_7100D91098(true);
}

void ChemicalAttack::leave_() {
    EmitAttackBase::leave_();
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->sub_7100D91098(false);
}

void ChemicalAttack::loadParams_() {
    EmitAttackBase::loadParams_();
    getStaticParam(&mIsUseMyRange_s, "IsUseMyRange");
    getStaticParam(&mAttackType_s, "AttackType");
}

void ChemicalAttack::calc_() {
    EmitAttackBase::calc_();
}

f32 ChemicalAttack::getRange() {
    if (*mIsUseMyRange_s)
        return mActor->getParam()->getRes().mGParamList->getAttack()->mRange.ref();
    return *mRange_m;
}

s32 ChemicalAttack::getAttackType() {
    switch (*mAttackType_s) {
    case 0:
        return 0x800;
    case 1:
        return 0x2000;
    default:
        return 0x800;
    }
}

}  // namespace uking::action
