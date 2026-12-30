#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {
class World;
}

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace ksys::world {

// TODO
class ChemicalMgr : public Job {
public:
    ChemicalMgr();

    JobType getType() const override { return JobType::Chemical; }

    void initBeforeStageGen();
    void unload2();

    // 0x00000071010cbdcc
    void sub_71010CBDCC(const act::Chemical* object, const act::Chemical* other, u8 a3);
    // 0x00000071010cbeac
    void removeObject(const act::Chemical* object);

    chm::World* getWorld() const { return mWorld; }
    phys::SystemGroupHandler* getGroupHandler() const { return mGroupHandler; }
    phys::ContactPointInfo* getObjectContactPoints() const { return mObjectContactPoints; }
    phys::ContactPointInfo* getElementContactPoints() const { return mElementContactPoints; }
    phys::ContactPointInfo* getWaterContactPoints() const { return mWaterContactPoints; }
    phys::CollisionInfo* getElementCollisions() const { return mElementCollisions; }

private:
    u8 _20[0xa8 - 0x20];
    /* 0x0a8 */ phys::SystemGroupHandler* mGroupHandler;
    u8 _b0[0xae8 - 0xb0];
    /* 0xae8 */ chm::World* mWorld;
    /* 0xaf0 */ phys::ContactPointInfo* mObjectContactPoints;
    /* 0xaf8 */ phys::ContactPointInfo* mElementContactPoints;
    /* 0xb00 */ phys::ContactPointInfo* mWaterContactPoints;
    /* 0xb08 */ phys::CollisionInfo* mElementCollisions;
    u8 _b10[0xdc0 - 0xb10];
};
KSYS_CHECK_SIZE_NX150(ChemicalMgr, 0xdc0);

}  // namespace ksys::world
