#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxMaterialShader;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

class hkxMaterialShaderSet : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxMaterialShaderSet);
    static const hkClass &staticClass();
    hkxMaterialShaderSet(hkFinishLoadedObjectFlag);
    hkxMaterialShaderSet();
    static const hkInternalClassMember Members[];
    hkArray<hkRefPtr<hkxMaterialShader>, hkContainerHeapAllocator> m_shaders;
};
