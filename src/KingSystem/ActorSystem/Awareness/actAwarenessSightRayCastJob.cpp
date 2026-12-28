#include "KingSystem/ActorSystem/Awareness/actAwarenessJob.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace ksys::act {

void AwarenessSightRayCastJob::process() {
    if (!actor.hasProc())
        return;

    phys::RayCastBodyQuery query(nullptr, phys::GroundHit::HitAll);
    query.setStartAndEnd(from, to);
    query.enableLayer(phys::ContactLayer::EntityGround);
    query.enableLayer(phys::ContactLayer::EntityGroundRough);
    query.enableLayer(phys::ContactLayer::EntityGroundObject);
    query.enableLayer(phys::ContactLayer::EntityTree);
    query.setGroundHit(phys::GroundHit::LineOfSight);

    ActorLinkConstDataAccess accessor;
    acquireActor(&actor, &accessor);
    query.setGroupHandler(accessor.getGroupHandler(phys::ContactLayerType::Entity));

    if (source.mActorLink.hasProc()) {
        ActorLinkConstDataAccess source_accessor;
        acquireActor(&source.mActorLink, &source_accessor);
        query.addIgnoredGroup(source_accessor.getGroupHandler(phys::ContactLayerType::Entity));
    }

    visible = !query.worldRayCast(phys::ContactLayerType::Entity);
}

}  // namespace ksys::act
