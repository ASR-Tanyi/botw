#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete
class GameConfig {
    SEAD_SINGLETON_DISPOSER(GameConfig)
    GameConfig();
    virtual ~GameConfig();

public:
    bool get80b() const { return _80b; }

private:
    u8 _28[0x80b - 0x28];
    bool _80b;
};

}  // namespace uking
