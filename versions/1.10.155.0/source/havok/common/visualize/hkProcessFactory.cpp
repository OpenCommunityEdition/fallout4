#include <windows.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkProcess *hkProcessFactory::createProcess(int aiValue, hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) {
    hkCriticalSection *pCriticalSection = m_criticalSection;
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(pCriticalSection));
    hkProcess *pProcess = m_name2creationFunction[aiValue].m_processCreationFunction(arArray);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(pCriticalSection));
    return pProcess;
}

hkProcess *hkProcessFactory::createProcess(const char *apString, hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) {
    hkCriticalSection *pCriticalSection = m_criticalSection;
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(pCriticalSection));
    int iProcessId = getProcessId(apString);
    hkProcess *pProcess = iProcessId < 0 ? 0 : createProcess(iProcessId, arArray);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(pCriticalSection));
    return pProcess;
}
