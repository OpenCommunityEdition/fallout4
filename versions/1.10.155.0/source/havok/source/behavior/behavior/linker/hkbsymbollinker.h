#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkStringPtr;
class hkbSymbolIdMap;
struct hkContainerHeapAllocator;

class hkbSymbolLinker {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbSymbolLinker);
    hkbSymbolLinker(hkStringPtr *, int);
    hkbSymbolLinker(const char * const *, int);
    hkbSymbolLinker() {}
    hkbSymbolIdMap * link(const hkStringPtr *, int);
    hkbSymbolIdMap * link(const char * const *, int);
    int addSymbol(const char *);
    void addSymbols(const hkStringPtr *, int);
    void addSymbols(const char * const *, int);
    void clear();
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;  // 0x0
    hkStringMap<int, hkContainerHeapAllocator> m_nameToIdMap;  // 0x10
};
