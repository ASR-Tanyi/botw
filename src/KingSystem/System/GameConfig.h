#pragma once

#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>

namespace ksys {

// TODO: incomplete
class GameConfig {
public:
    // FIXME: figure out what the modes are. The game always returns _1.
    SEAD_ENUM(Mode, _0, _1)

    static GameConfig* getInstance() { return sInstancePtr; }

    virtual void m0();
    virtual ~GameConfig();
    virtual sead::SafeString getSettingFilePath() const;
    virtual sead::SafeString getConfigFilePath() const;
    virtual sead::SafeString getSystemConfigFilePath() const;
    virtual Mode getMode() const;

    char _8[0x3dd - 0x8];
    bool _3dd;
    char _3de[0x3b];
    bool _419;
    sead::SafeString mPatrolFeatures;

private:
    static GameConfig* sInstancePtr;
};

}  // namespace ksys
