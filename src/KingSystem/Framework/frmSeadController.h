#pragma once

#include <controller/seadController.h>

namespace ksys::frm {

/// The controller that sead controller wrappers are registered with.
// TODO: incomplete
class SeadController : public sead::Controller {
public:
    static SeadController* getInstance();
    static void setInstance(SeadController* controller);
};

}  // namespace ksys::frm
