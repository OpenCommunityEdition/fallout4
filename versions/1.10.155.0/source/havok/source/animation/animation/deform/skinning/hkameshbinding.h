#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkaSkeleton;
class hkxMesh;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaMeshBinding : public hkReferencedObject {
public:
    struct Mapping {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Mapping);
        static const hkClass & staticClass();
        Mapping(const hkaMeshBinding::Mapping &);
        Mapping(hkFinishLoadedObjectFlag flag) : m_mapping(flag) {}
        Mapping();
        static const hkInternalClassMember Members[0];
        hkArray<short, hkContainerHeapAllocator> m_mapping;  // 0x0
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaMeshBinding);
    static const hkClass & staticClass();

    hkaMeshBinding(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_mesh(flag), m_originalSkeletonName(flag), m_name(flag), m_skeleton(flag), m_mappings(flag),
          m_boneFromSkinMeshTransforms(flag) {}

    hkaMeshBinding() {}
    virtual ~hkaMeshBinding();
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkxMesh> m_mesh;  // 0x10
    hkStringPtr m_originalSkeletonName;  // 0x18
    hkStringPtr m_name;  // 0x20
    hkRefPtr<hkaSkeleton> m_skeleton;  // 0x28
    hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator> m_mappings;  // 0x30
    hkArray<hkTransformf, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;  // 0x40
};
