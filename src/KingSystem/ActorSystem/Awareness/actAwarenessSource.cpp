#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace ksys::act {

AwarenessSource::AwarenessSource() {
    AwarenessSource::reset();
    mLevelScales.fill(1.0);
}

void AwarenessSource::reset() {
    mLevels.fill(0.0);
    mLevels[0] = 1.0;
    mLevels[3] = 1.0;
    _3c = 0;
    _40 = 0;
    mFlags = 0;
    mRadius = -1.0;
}

AwarenessSource::AwarenessSource(Actor* actor) {
    AwarenessSource::reset();
    mLevelScales.fill(1.0);
    mActorLink.acquire(actor, false);
}

AwarenessSource::~AwarenessSource() {
    mActorLink.reset();
}

f32 AwarenessSource::getScaledLevel(s32 type) {
    if (mIsDisabled || _51)
        return 0.0f;
    return mLevels[type] * mLevelScales[type] * Awareness::getLevelScale(type);
}

bool AwarenessSource::checkFlag(s32 bit) {
    return mFlags.isOn(1 << bit);
}

const sead::BitFlag16* AwarenessSource::getFlags() {
    return &mFlags;
}

void AwarenessSource::setFlag(s32 bit, bool on) {
    mFlags.change(1 << bit, on);
}

bool AwarenessSource::getPos(sead::Vector3f* pos) {
    ActorLinkConstDataAccess accessor;
    if (!acquireActor(&mActorLink, &accessor))
        return false;
    pos->e = accessor.getPreviousPos().e;
    return true;
}

bool AwarenessSource::getVelocity(sead::Vector3f* velocity) {
    ActorLinkConstDataAccess accessor;
    if (!acquireActor(&mActorLink, &accessor))
        return false;
    velocity->e = accessor.getVelocity().e;
    return true;
}

void AwarenessSource::requestLevel(s32 type, f32 level) {
    if (type == 1 || type == 2) {
        if (mLevels[type] < level)
            mLevels[type] = level;
    } else {
        mLevels[type] = level;
    }
}

void AwarenessSource::setLevel(s32 type, f32 level) {
    mLevels[type] = level;
}

bool AwarenessSource::copyFrom(AwarenessSourceBase* other) {
    auto* source = sead::DynamicCast<AwarenessSource>(other);
    if (!source)
        return false;

    for (s32 i = 0; i < mLevels.size(); ++i)
        requestLevel(i, source->getScaledLevel(i));
    mFlags = *source->getFlags();
    _3c = source->_3c;
    _40 = source->_40;
    auto& link = mActorLink;
    link = source->mActorLink;
    _44 = source->_44;
    _48 = source->_48;
    return true;
}

bool AwarenessSource::isSameActor(AwarenessSourceBase* other) {
    auto* source = sead::DynamicCast<AwarenessSource>(other);
    return source && mActorLink == source->mActorLink;
}

// NON_MATCHING: the flag indices use different stack slots
void AwarenessSource::clearRequests(Actor* actor) {
    if (mIsDisabled)
        return;

    auto* awareness = Awareness::instance();
    if (!awareness)
        return;

    if (awareness->checkFlag(Awareness::Flag::EventActive) ||
        awareness->checkFlag(Awareness::Flag::Paused)) {
        return;
    }

    mLevels[1] = 0;
    mLevels[2] = 0;
    _3c = 0;
    setFlag(1, false);
    setFlag(2, false);
    _48 = 0;

    if (checkFlag(10)) {
        _40.setDirect(-1);
        if (Awareness::instance())
            Awareness::instance()->setFlag0();
    } else if (_40.isOn(0x100)) {
        if (Awareness::instance())
            Awareness::instance()->setFlag0();
    }
}

void AwarenessSource::update(Actor* actor) {
    if (mIsDisabled)
        return;

    auto* awareness = Awareness::instance();
    if (!awareness)
        return;

    if (awareness->checkFlag(Awareness::Flag::Paused) ||
        awareness->checkFlag(Awareness::Flag::EventActive)) {
        return;
    }

    if (getScaledLevel(2) > 0.0f)
        awareness->addLink2(mActorLink, 4);

    if (_40.isOn(0x149c00) || mFlags.isOn(0x68)) {
        if (!processRequests(actor))
            return;
    }

    if (_40.isZero())
        return;

    const f32 sight_level = getScaledLevel(0);
    const auto& link = mActorLink;
    sead::BitFlag8 mask = sight_level > 0.0f;
    if (getScaledLevel(1) > 0.0f)
        awareness->addLink(link);
    if (getScaledLevel(3) > 0.0f)
        mask.set(8);
    else if (!(sight_level > 0.0f))
        return;
    awareness->addLink2(link, mask, _40);
}

// NON_MATCHING: operand order of an and
bool AwarenessSource::processRequests(Actor* actor) {
    auto* awareness = Awareness::instance();
    if (!awareness)
        return false;

    if (_40.isOn(0x100c00) && actor->checkFlag(Actor::ActorFlag(0x25)))
        return false;

    if (_40.isOn(0x40000)) {
        if (getScaledLevel(1) > 0.0f)
            awareness->addLink(mActorLink);
        return false;
    } else if (_40.isOn(0x1000)) {
        auto* weapon = sead::DynamicCast<WeaponBase>(actor);
        if (weapon && weapon->hasParent())
            return false;
    } else if (_40.isOn(0x8000)) {
        if (!awareness->isFlag0Set())
            return false;
    } else if (checkFlag(3)) {
        if (auto* chemical = actor->getChemicalStuff())
            setFlag(7, chemical->checkFlagsBC(0x300));
        return false;
    } else if (checkFlag(6)) {
        if (auto* chemical = actor->getChemicalStuff()) {
            setFlag(7, chemical->checkFlagsBC(0x300));
            if (chemical->getC0() == 2) {
                requestLevel(2, 4.0f);
                _3c.set(0x1000);
                mRadius = 0.5f;
                awareness->addLink2(mActorLink, 4);
            }
        }
        return false;
    } else if (checkFlag(5)) {
        requestLevel(2, 2.0f);
        _3c.set(0x10);
        mRadius = 2.5f;
        awareness->addLink2(mActorLink, 4);
        return false;
    }

    return true;
}

AwarenessSourceHolder::~AwarenessSourceHolder() = default;

bool AwarenessSourceHolder::init() {
    return true;
}

void AwarenessSourceHolder::clearRequests(Actor* actor) {
    AwarenessSourceHolderBase::clearRequests(actor);
}

void AwarenessSourceHolder::update(Actor* actor) {
    AwarenessSourceHolderBase::update(actor);
}

}  // namespace ksys::act
