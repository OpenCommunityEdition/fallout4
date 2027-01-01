#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBehaviorGraphStringData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorGraphStringData);
    static const hkClass & staticClass();

    hkbBehaviorGraphStringData(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_eventNames(flag), m_attributeNames(flag), m_variableNames(flag), m_characterPropertyNames(flag) {}

    hkbBehaviorGraphStringData() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;  // 0x10
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_attributeNames;  // 0x20
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_variableNames;  // 0x30
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_characterPropertyNames;  // 0x40
};
