#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclClothSetupObject;
class hclNamedSetupMesh;
class hclNamedTransformSetSetupObject;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

struct hclClothSetupContainer : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hclClothSetupContainer);
    static const hkClass &staticClass();
    hclClothSetupContainer(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_clothSetupDatas(flag),
        m_namedSetupMeshWrappers(flag),
        m_namedTransformSetWrappers(flag) {
    }
    hclClothSetupContainer();
    static const hkInternalClassMember Members[];
    hkArray<hkRefPtr<hclClothSetupObject>, hkContainerHeapAllocator> m_clothSetupDatas;
    hkArray<hkRefPtr<hclNamedSetupMesh>, hkContainerHeapAllocator> m_namedSetupMeshWrappers;
    hkArray<hkRefPtr<hclNamedTransformSetSetupObject>, hkContainerHeapAllocator> m_namedTransformSetWrappers;
};
