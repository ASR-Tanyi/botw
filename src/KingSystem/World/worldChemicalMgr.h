#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::act {
class Chemical;
}

namespace ksys::phys {
class SystemGroupHandler;
}

namespace ksys::world {

// TODO
class ChemicalMgr : public Job {
public:
    ChemicalMgr();

    JobType getType() const override { return JobType::Chemical; }

    void initBeforeStageGen();
    void unload2();

    struct Unk1 {
        u8 _0[0xca];
        sead::BitFlag8 _ca;
    };

    // 0x00000071010cbdcc
    void sub_71010CBDCC(act::Chemical* chemical, void* a2, u8 a3);
    // 0x00000071010cbeac
    void removeObject(act::Chemical* object);

    const Unk1* getUnk1() const { return _ae8; }
    phys::SystemGroupHandler* getGroupHandler() const { return mGroupHandler; }

private:
    u8 _20[0xa8 - 0x20];
    /* 0x0a8 */ phys::SystemGroupHandler* mGroupHandler;
    u8 _b0[0xae8 - 0xb0];
    /* 0xae8 */ Unk1* _ae8;
    u8 _af0[0xdc0 - 0xaf0];
};
KSYS_CHECK_SIZE_NX150(ChemicalMgr, 0xdc0);

}  // namespace ksys::world
