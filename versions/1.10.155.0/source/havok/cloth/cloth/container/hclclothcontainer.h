#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothData;
class hclCollidable;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

struct hclClothContainer : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hclClothContainer);
    static const hkClass & staticClass();
    hclClothContainer(hkFinishLoadedObjectFlag flag);
    hclClothContainer();
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hclCollidable>, hkContainerHeapAllocator> m_collidables;  // 0x10
    hkArray<hkRefPtr<hclClothData>, hkContainerHeapAllocator> m_clothDatas;  // 0x20
};
