#include <windows.h>
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"

hkThreadLocalData<hkMemoryRouter *> hkMemoryRouter::s_memoryRouter;

void hkMemoryRouter::replaceInstance(hkMemoryRouter *apMemoryRouter) {
    TlsSetValue(s_memoryRouter.m_slotID, apMemoryRouter);
}

hkMemoryRouter::hkMemoryRouter() : m_stack(0x8000), m_temp(0), m_heap(0), m_debug(0), m_solver(0), m_refObjLocalStore(0) {}

void hkMemoryRouter::resetPeakMemoryStatistics() {
    m_debug->resetPeakMemoryStatistics();
    m_heap->resetPeakMemoryStatistics();
    m_solver->resetPeakMemoryStatistics();
    m_temp->resetPeakMemoryStatistics();
}
