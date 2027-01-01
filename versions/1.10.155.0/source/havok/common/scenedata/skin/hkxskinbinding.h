#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/scenedata/mesh/hkxmesh.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxSkinBinding : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSkinBinding);
    static const hkClass &staticClass();
    hkxSkinBinding(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_mesh(flag), m_nodeNames(flag), m_bindPose(flag) {}
    hkxSkinBinding();
    static const hkInternalClassMember Members[];
    hkRefPtr<hkxMesh> m_mesh;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nodeNames;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_bindPose;
    hkMatrix4f m_initSkinTransform;
};
