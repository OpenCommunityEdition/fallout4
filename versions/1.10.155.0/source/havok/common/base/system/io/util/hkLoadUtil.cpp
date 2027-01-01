#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/system/io/util/hkloadutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkLoadUtil::hkLoadUtil(const char *apString) : m_fileName(apString) {
    m_reader = 0;
}

hkLoadUtil::~hkLoadUtil() {}

void *hkLoadUtil::toAllocation(int *sizeOut, hkMemoryAllocator &mem) {
    hkArray<char, hkContainerTempAllocator> kArray;
    if (toArray(kArray)) {
        *sizeOut = kArray.getSize();
        void *pData = mem.blockAlloc(kArray.getSize());
        hkMemUtil::memCpy(pData, kArray.begin(), kArray.getSize());
        return pData;
    }
    return 0;
}

int hkLoadUtil::toString(char *buf, int bufSize) {
    hkArray<char, hkContainerTempAllocator> kArray;
    if (toArray(kArray)) {
        int length = bufSize - 1;
        if (kArray.getSize() < length)
            length = kArray.getSize();
        hkMemUtil::memCpy(buf, kArray.begin(), length);
        buf[length] = '\0';
        return length;
    }
    return 0;
}
