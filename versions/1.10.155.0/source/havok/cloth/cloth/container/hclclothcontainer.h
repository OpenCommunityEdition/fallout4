#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothData;
class hclCollidable;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

struct hclClothContainer : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclClothContainer(hkFinishLoadedObjectFlag);
    hclClothContainer();
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hclCollidable>, hkContainerHeapAllocator> m_collidables;  // 0x10
    hkArray<hkRefPtr<hclClothData>, hkContainerHeapAllocator> m_clothDatas;  // 0x20
};
