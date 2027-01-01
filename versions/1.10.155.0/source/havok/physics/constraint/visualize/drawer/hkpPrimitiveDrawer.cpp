#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/physics/constraint/visualize/drawer/hkpprimitivedrawer.h"

hkpPrimitiveDrawer::hkpPrimitiveDrawer() : m_displayHandler(0) {}

void hkpPrimitiveDrawer::setDisplayHandler(hkDebugDisplayHandler *apDebugDisplayHandler) {
    m_displayHandler = apDebugDisplayHandler;
}
