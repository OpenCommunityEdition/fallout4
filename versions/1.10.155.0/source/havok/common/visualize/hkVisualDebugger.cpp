#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

void hkVisualDebugger::addContext(hkProcessContext *apProcessContext) {
    apProcessContext->setOwner(this);
    m_contexts.pushBack(apProcessContext);
}

void hkVisualDebugger::endCapture() {
    int index = m_clients.getSize() - 1;
    for (; index >= 0; --index) {
        if (!m_clients[index].m_socket)
            deleteClient(index);
    }
}

void hkVisualDebugger::SupressPollForNewClient(bool abValue) {
    s_SuppressPollForNewClients = abValue;
}

void hkVisualDebugger::clearDefaultAndRequiredProcesses() {
    m_defaultProcesses.clear();
    m_requiredProcesses.clear();
}

void hkVisualDebugger::addTrackedObjectCallback(void (*apValue)(void *, const hkClass *, hkBool, unsigned __int64, void *),
                                                void *apBuffer) {
    m_trackCallbacks.pushBack(apValue);
    m_trackCallbackHandles.pushBack(apBuffer);
}

hkProcess *hkVisualDebugger::getCurrentProcessByName(const char *name) const {
    int pid = hkSingleton<hkProcessFactory>::s_instance->getProcessId(name);
    if (pid != -1) {
        hkArray<hkProcess *, hkContainerHeapAllocator> procs;
        getCurrentProcesses(procs);
        for (int i = 0; i < procs.getSize(); ++i) {
            if (procs[i]->getProcessTag() == pid)
                return procs[i];
        }
    }
    return 0;
}
