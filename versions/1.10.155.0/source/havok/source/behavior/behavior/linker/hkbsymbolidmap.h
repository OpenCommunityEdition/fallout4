#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

struct hkContainerHeapAllocator;

class hkbSymbolIdMap : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    int getExternal(int internal) const;
    int getInternal(int external) const;
    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;  // 0x10
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;  // 0x20
};
