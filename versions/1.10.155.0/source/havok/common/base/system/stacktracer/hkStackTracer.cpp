#include <windows.h>
#include "havok/common/base/system/stacktracer/impl/hkstacktracerwin32.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"

extern hkStackTracerImpl *s_impl;

hkStackTracerImpl::~hkStackTracerImpl() {
    m_lockInitialized = false;
    DeleteCriticalSection(&m_lock);
}

void hkStackTracer::CallTree::releaseCallStack(int aiValue) {
    if (aiValue >= 0) {
        --m_nodes[aiValue].m_usageCount;
        removeNodeIfUnused(aiValue);
    }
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
