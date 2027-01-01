#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"

void hkbnpPhysicsInterface::addDefaultViewers(hkVisualDebugger *apVisualDebugger) {
    apVisualDebugger->addDefaultProcess("NP Shapes");
}
