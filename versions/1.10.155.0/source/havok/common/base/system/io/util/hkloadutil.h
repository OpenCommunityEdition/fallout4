#pragma once
#include "havok/source/common/base/types/hkrefptr.h"

class hkIstream;
class hkMemoryAllocator;
class hkStreamReader;
class hkStringBuf;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkLoadUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkLoadUtil(hkIstream &);
    hkLoadUtil(hkStreamReader *);
    hkLoadUtil(const char *);
    ~hkLoadUtil();
    bool toArray(hkArrayBase<char> &, hkMemoryAllocator &);
    bool toArray(hkArray<char, hkContainerHeapAllocator> &);
    bool toArray(hkArray<char, hkContainerTempAllocator> &);
    void * toAllocation(int *, hkMemoryAllocator &);
    int toString(char *, int);
    bool toString(hkStringPtr &);
    bool toString(hkStringBuf &);
private:
    const char * m_fileName;  // 0x0
    hkRefPtr<hkStreamReader> m_reader;  // 0x8
};
