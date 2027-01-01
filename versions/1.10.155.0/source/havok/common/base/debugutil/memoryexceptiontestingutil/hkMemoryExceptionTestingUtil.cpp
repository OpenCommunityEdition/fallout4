#include "havok/common/base/debugutil/memoryexceptiontestingutil/hkmemoryexceptiontestingutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

extern hkMemoryAllocator::MemoryState hkOutOfMemoryState;

void hkSetOutOfMemoryState(hkMemoryAllocator::MemoryState aeMemoryState) {
    hkOutOfMemoryState = aeMemoryState;
}

hkMemoryExceptionTestingUtil::hkMemoryExceptionTestingUtil() {
    m_frameCounter = 0;
    m_outOfMemory = false;
    m_allowMemoryExceptions = false;
}

hkMemoryExceptionTestingUtil::~hkMemoryExceptionTestingUtil() {}

void hkMemoryExceptionTestingUtil::destroy() {
    delete s_instance;
    s_instance = 0;
}

hkMemoryExceptionTestingUtil &hkMemoryExceptionTestingUtil::getInstance() {
    return *s_instance;
}

void hkMemoryExceptionTestingUtil::startFrameImpl() {
    ++m_frameCounter;
    m_outOfMemory = false;
}

void hkMemoryExceptionTestingUtil::endFrameImpl() {}

void hkMemoryExceptionTestingUtil::allowMemoryExceptionsImpl(bool abValue) {
    m_allowMemoryExceptions = abValue;
}
