#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkClass;
struct hkInternalClassMember;

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
    static const hkClass &staticClass();
    HK_DECLARE_PLACEMENT_ALLOCATOR();
protected:
    hkBaseObject() {}
public:
    hkBaseObject(hkFinishLoadedObjectFlag) {}
    static const hkInternalClassMember Members[];
};
