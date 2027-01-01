#include <windows.h>
#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"

extern hkThreadLocalData<int> hkThreadNumber;

void hknpSimulationContext::clear() {
    int cur = getCurrentThreadNumber();
    hknpSimulationThreadContext *curCtx = &m_threadContexts[cur];
    for (int i = 0; i < m_numCpuThreads + m_numSpuThreads; ++i) {
        if (i != cur)
            m_threadContexts[i].shutdownThreadContext(curCtx->m_tempAllocator.val(), curCtx->m_heapAllocator.val());
    }
    if (m_deferredCommandStreamAllocator) {
        m_deferredCommandStream.clear(m_deferredCommandStreamAllocator);
        delete m_deferredCommandStreamAllocator;
        m_deferredCommandStreamAllocator = 0;
    }
    curCtx->shutdownThreadContext(curCtx->m_tempAllocator.val(), curCtx->m_heapAllocator.val());
    m_numCpuThreads = 0;
    m_numSpuThreads = 0;
    m_taskGraph = 0;
}

hknpSimulationThreadContext *hknpSimulationContext::getThreadContext() {
    unsigned long tlsIndex = hkThreadNumber.m_slotID;
    return &m_threadContexts[static_cast<int>(reinterpret_cast<unsigned __int64>(TlsGetValue(tlsIndex)))];
}
