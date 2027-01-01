#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclSimClothPose : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclSimClothPose(hkFinishLoadedObjectFlag);
    hclSimClothPose();
    virtual ~hclSimClothPose();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;  // 0x18
};
