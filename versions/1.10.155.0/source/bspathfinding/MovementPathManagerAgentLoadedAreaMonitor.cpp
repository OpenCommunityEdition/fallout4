#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementpathmanageragentloadedareamonitor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

MovementPathManagerAgentLoadedAreaMonitor::MovementPathManagerAgentLoadedAreaMonitor() : MyID(0) {}

MovementPathManagerAgentLoadedAreaMonitor::~MovementPathManagerAgentLoadedAreaMonitor() {}

const BSFixedString &MovementPathManagerAgentLoadedAreaMonitor::GetAgentType() const {
    static BSFixedString typeString("Loaded Area Monitor");
    return typeString;
}

const BSFixedString &MovementPathManagerAgentLoadedAreaMonitor::QClassAgentType() {
    static BSFixedString typeString("Loaded Area Monitor");
    return typeString;
}

unsigned char MovementPathManagerAgentLoadedAreaMonitor::GetAgentSaveType() const {
    return 17;
}

unsigned char MovementPathManagerAgentLoadedAreaMonitor::QClassAgentSaveType() {
    return 17;
}

void MovementPathManagerAgentLoadedAreaMonitor::SetNewPath(const BSTSmartPointer<BSPathingRequest,
                                                           BSTSmartPointerIntrusiveRefCount> &aspRequest,
                                                           const BSTSmartPointer<BSPathingSolution,
                                                           BSTSmartPointerIntrusiveRefCount> &aspSolution) {
    spRequest = aspRequest;
    spPath = aspSolution;
}
