#include <windows.h>
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/stacktracer/impl/hkstacktracerwin32.local.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"

extern hkStackTracerImpl *s_impl;

hkStackTracer::CallTree::~CallTree() {
    quit();
}

hkStackTracerImpl::hkStackTracerImpl() : m_needsSymInitialize(true), m_initialized(false) {
    InitializeCriticalSection(&m_lock);
    m_lockInitialized = true;
}

hkStackTracerImpl::~hkStackTracerImpl() {
    m_lockInitialized = false;
    DeleteCriticalSection(&m_lock);
}

hkStackTracer::CallTree::CallTree(const hkStackTracer::CallTree &arCallTree) {
    hkMemoryAllocator *pAllocator = arCallTree.m_allocator;
    m_allocator = pAllocator;
    m_nodes._insertAt(*pAllocator, 0, &arCallTree.m_nodes[0], arCallTree.m_nodes.getSize());
    m_rootNode = arCallTree.m_rootNode;
    m_firstFreeNode = arCallTree.m_firstFreeNode;
}

int hkStackTracer::CallTree::getCallStack(int id, unsigned __int64 *addrs, int maxAddrs) const {
    int i = 0;
    int cur = id;
    for (; i < maxAddrs && cur > 0; ++i) {
        addrs[i] = m_nodes[cur].m_value;
        cur = m_nodes[cur].m_parent;
    }
    return i;
}

int hkStackTracer::CallTree::getCallStackSize(int aiValue) const {
    int iValue = 0;
    int iValue2 = aiValue;
    for (; iValue2 > 0; ++iValue)
        iValue2 = m_nodes[iValue2].m_parent;
    return iValue;
}

hkStackTracer::hkStackTracer() {}

hkStackTracer::~hkStackTracer() {}

int hkStackTracer::CallTree::insertCallStack(hkStackTracer &source) {
    unsigned __int64 data[128];
    int length = source.getStackTrace(data, 128, 0);
    if (length > 0)
        return insertCallStack(&data[1], length - 1);
    return -1;
}

void hkStackTracer::CallTree::releaseCallStack(int aiValue) {
    if (aiValue >= 0) {
        --m_nodes[aiValue].m_usageCount;
        removeNodeIfUnused(aiValue);
    }
}

int hkStackTracer::CallTree::getFreeNode() {
    if (m_firstFreeNode != -1) {
        int id = m_firstFreeNode;
        m_firstFreeNode = m_nodes[id].m_next;
        m_nodes[id].m_value = 0;
        m_nodes[id].m_parent = -1;
        m_nodes[id].m_firstChild = -1;
        m_nodes[id].m_next = -1;
        m_nodes[id].m_usageCount = 0;
        return id;
    }
    int iValue = m_nodes.getSize();
    m_nodes._expandOne(*m_allocator);
    m_nodes[iValue].m_value = 0;
    m_nodes[iValue].m_parent = -1;
    m_nodes[iValue].m_firstChild = -1;
    m_nodes[iValue].m_next = -1;
    m_nodes[iValue].m_usageCount = 0;
    return iValue;
}

int hkStackTracer::getStackTrace(unsigned __int64 *apValue, int aiValue, int aiValue2) {
    s_impl->ensureInitialized();
    if (s_impl->pRtlCaptureStackBackTrace)
        return s_impl->pRtlCaptureStackBackTrace(aiValue2, aiValue, reinterpret_cast<void **>(apValue), 0);
    return 0;
}

void hkStackTracer::refreshSymbols() {
    s_impl->ensureInitialized();
    if (s_impl->pSymRefreshModuleList)
        s_impl->pSymRefreshModuleList(GetCurrentProcess());
}

hkBool hkStackTracer::CallTree::isEmpty() const {
    return hkBool(m_rootNode == -1);
}

void *hkStackTracer::getImplementation() {
    return s_impl;
}

void hkStackTracer::replaceImplementation(void *apBuffer) {
    s_impl = static_cast<hkStackTracerImpl *>(apBuffer);
}

void hkStackTracer::setNeedsSymInitialize(bool abValue) {
    s_impl->m_needsSymInitialize = abValue;
}
