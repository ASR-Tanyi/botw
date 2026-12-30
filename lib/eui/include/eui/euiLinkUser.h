#pragma once

#include <basis/seadTypes.h>

namespace eui {

/// Controls the effects that are linked to a screen.
class IELinkUser {
public:
    virtual void preCalc() = 0;
    virtual void calc() = 0;
    virtual void destroy() = 0;
    virtual void activate() = 0;
    virtual void deactivate() = 0;
};

/// Controls the sounds that are linked to a screen.
class ISLinkUser {
public:
    virtual void calc() = 0;
    virtual void destroy() = 0;
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual void setDrawTarget(s32 target) = 0;
    virtual void setButtonProperty(s32 value) = 0;
};

}  // namespace eui
