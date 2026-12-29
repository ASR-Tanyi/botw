#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::evt {

// TODO: incomplete
class Actor {
public:
    virtual ~Actor();

    act::BaseProcLink& getLink() { return mLink; }

private:
    act::BaseProcLink mLink;
};

}  // namespace ksys::evt
