#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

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

    const Unk1* getUnk1() const { return _ae8; }

private:
    u8 _20[0xae8 - 0x20];
    /* 0xae8 */ Unk1* _ae8;
    u8 _af0[0xdc0 - 0xaf0];
};
KSYS_CHECK_SIZE_NX150(ChemicalMgr, 0xdc0);

}  // namespace ksys::world
