#include "game/ai/bsdoorhavokcontroller.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

BSDoorHavokController::BSDoorHavokController() : bFirst(false) {
}

BSDoorHavokController::~BSDoorHavokController() {}

bool BSDoorHavokController::TargetIsRequiredType() const {
    NiObjectNET *t = m_pkTarget;
    return t ? t->IsNode() != 0 : false;
}
