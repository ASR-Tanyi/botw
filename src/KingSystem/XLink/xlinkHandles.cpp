#include "KingSystem/XLink/xlinkHandles.h"
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::xlink {

namespace {

inline bool isHandleActive(const xlink2::Handle& handle_) {
    auto& handle = const_cast<xlink2::Handle&>(handle_);
    return handle.getEvent() && s32(handle.getEvent()->getCreateId()) == handle.getCreateId();
}

}  // namespace

// NON_MATCHING: the unused handles do not share a stack slot in the original
void xlinkSearchAndEmit(act::Actor* actor, const char* name, LinkType type, Handles* handles) {
    if (!actor)
        return;
    auto* xlink = actor->getXLink();
    if (!xlink)
        return;

    if (type == LinkType::ELink || type == LinkType::Both) {
        if (auto* elink = xlink->getELink()) {
            if (handles)
                elink->searchAndEmit(name, &handles->elink);
            else
                elink->searchAndEmit(name);
        }
    }

    if (type == LinkType::SLink || type == LinkType::Both) {
        if (auto* slink = xlink->getSLink()) {
            if (handles)
                slink->searchAndEmit(name, &handles->slink);
            else
                slink->searchAndEmit(name);
        }
    }
}

// NON_MATCHING: the unused handles do not share a stack slot in the original
void xlinkSearchAndEmit(XLink* xlink, const char* name, LinkType type, Handles* handles) {
    if (type == LinkType::ELink || type == LinkType::Both) {
        if (auto* elink = xlink->getELink()) {
            if (handles)
                elink->searchAndEmit(name, &handles->elink);
            else
                elink->searchAndEmit(name);
        }
    }

    if (type == LinkType::SLink || type == LinkType::Both) {
        if (auto* slink = xlink->getSLink()) {
            if (handles)
                slink->searchAndEmit(name, &handles->slink);
            else
                slink->searchAndEmit(name);
        }
    }
}

// NON_MATCHING: the unused handles do not share a stack slot in the original
void xlinkSearchAndHold(act::Actor* actor, const char* name, LinkType type, Handles* handles) {
    auto* xlink = actor->getXLink();
    if (!xlink)
        return;

    if (type == LinkType::ELink || type == LinkType::Both) {
        if (auto* elink = xlink->getELink()) {
            if (handles)
                elink->searchAndHold(name, &handles->elink);
            else
                elink->searchAndHold(name);
        }
    }

    if (type == LinkType::SLink || type == LinkType::Both) {
        if (auto* slink = xlink->getSLink()) {
            if (handles)
                slink->searchAndHold(name, &handles->slink);
            else
                slink->searchAndHold(name);
        }
    }
}

void xlinkKillAll(act::Actor* actor, LinkType type) {
    if (!actor->getXLink())
        return;

    if (type == LinkType::ELink || type == LinkType::Both) {
        if (auto* elink = actor->getXLink()->getELink())
            elink->killAll();
    }

    if (type == LinkType::SLink || type == LinkType::Both) {
        if (auto* slink = actor->getXLink()->getSLink())
            slink->stopAllEvent(-1);
    }
}

void xlinkSetProperty(act::Actor* actor, u32 property_idx, f32 value, bool force) {
    if (!actor->getXLink())
        return;

    if (auto* elink = actor->getXLink()->getELink()) {
        if (force || elink->isPropertyAssigned(property_idx))
            elink->setPropertyValue(property_idx, value);
    }

    if (auto* slink = actor->getXLink()->getSLink()) {
        if (force || slink->isPropertyAssigned(property_idx))
            slink->setPropertyValue(property_idx, value);
    }
}

bool Handles::isActive(LinkType type) const {
    switch (type) {
    case LinkType::ELink:
        return isHandleActive(elink);
    case LinkType::SLink:
        return isHandleActive(slink);
    case LinkType::Both:
        return isHandleActive(elink) && isHandleActive(slink);
    }
    return false;
}

bool Handles::isActive() const {
    return isHandleActive(elink) || isHandleActive(slink);
}

}  // namespace ksys::xlink

namespace ksys::act {

void Actor::xlinkEventOn(u32 property_idx, s32 value, bool force) {
    if (!mXLink)
        return;

    if (auto* elink = mXLink->getELink()) {
        if (force || elink->isPropertyAssigned(property_idx))
            elink->setPropertyValue(property_idx, value);
    }

    if (auto* slink = mXLink->getSLink()) {
        if (force || slink->isPropertyAssigned(property_idx))
            slink->setPropertyValue(property_idx, value);
    }
}

}  // namespace ksys::act
