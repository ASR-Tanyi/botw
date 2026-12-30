#include "KingSystem/Framework/frmSeadController.h"

namespace ksys::frm {

static SeadController* sInstance;

SeadController* SeadController::getInstance() {
    return sInstance;
}

void SeadController::setInstance(SeadController* controller) {
    sInstance = controller;
}

}  // namespace ksys::frm
