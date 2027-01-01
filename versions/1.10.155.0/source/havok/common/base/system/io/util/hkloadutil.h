#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkrefptr.h"

class hkIstream;
class hkMemoryAllocator;
class hkStreamReader;
class hkStringBuf;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkLoadUtil {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkLoadUtil(hkIstream &);
    hkLoadUtil(hkStreamReader *);
    hkLoadUtil(const char *);
    ~hkLoadUtil();
    bool toArray(hkArrayBase<char> &, hkMemoryAllocator &);
    bool toArray(hkArray<char, hkContainerHeapAllocator> &);
    bool toArray(hkArray<char, hkContainerTempAllocator> &);
    void *toAllocation(int *, hkMemoryAllocator &);
    int toString(char *, int);
    bool toString(hkStringPtr &);
    bool toString(hkStringBuf &);
private:
    const char *m_fileName;
    hkRefPtr<hkStreamReader> m_reader;
};
