#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkStringPtr;
class hkbSymbolIdMap;
struct hkContainerHeapAllocator;

class hkbSymbolLinker {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSymbolLinker(hkStringPtr *, int);
    hkbSymbolLinker(const char * const *, int);
    hkbSymbolLinker();
    hkbSymbolIdMap * link(const hkStringPtr *, int);
    hkbSymbolIdMap * link(const char * const *, int);
    int addSymbol(const char *);
    void addSymbols(const hkStringPtr *, int);
    void addSymbols(const char * const *, int);
    void clear();
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;  // 0x0
    hkStringMap<int, hkContainerHeapAllocator> m_nameToIdMap;  // 0x10
};
