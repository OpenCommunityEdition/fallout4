#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSequenceStringData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbSequenceStringData);
    static const hkClass & staticClass();
    hkbSequenceStringData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_eventNames(flag), m_variableNames(flag) {}
    hkbSequenceStringData();
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;  // 0x10
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_variableNames;  // 0x20
};
