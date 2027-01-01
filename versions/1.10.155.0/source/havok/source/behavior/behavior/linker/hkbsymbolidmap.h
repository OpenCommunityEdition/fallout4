#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

struct hkContainerHeapAllocator;

class hkbSymbolIdMap : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbSymbolIdMap);
    virtual int getExternal(int internal) const;
    virtual int getInternal(int external) const;
    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;  // 0x10
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;  // 0x20
};

#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.inl"
