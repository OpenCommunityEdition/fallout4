#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Mapping(const hkaMeshBinding::Mapping &);
        Mapping(hkFinishLoadedObjectFlag);
        Mapping();
        static const hkInternalClassMember Members[0];
        hkArray<short, hkContainerHeapAllocator> m_mapping;  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaMeshBinding(hkFinishLoadedObjectFlag);
    hkaMeshBinding();
    virtual ~hkaMeshBinding();
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkxMesh> m_mesh;  // 0x10
    hkStringPtr m_originalSkeletonName;  // 0x18
    hkStringPtr m_name;  // 0x20
    hkRefPtr<hkaSkeleton> m_skeleton;  // 0x28
    hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator> m_mappings;  // 0x30
    hkArray<hkTransformf, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;  // 0x40
};
