#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkVisualDebugger::addContext(hkProcessContext *apProcessContext) {
    apProcessContext->setOwner(this);
    m_contexts.pushBack(apProcessContext);
}

void hkVisualDebugger::SupressPollForNewClient(bool abValue) {
    s_SuppressPollForNewClients = abValue;
}

void hkVisualDebugger::addTrackedObjectCallback(void (*apValue)(void *, const hkClass *, hkBool, unsigned __int64, void *),
                                                void *apBuffer) {
    m_trackCallbacks.pushBack(apValue);
    m_trackCallbackHandles.pushBack(apBuffer);
}
