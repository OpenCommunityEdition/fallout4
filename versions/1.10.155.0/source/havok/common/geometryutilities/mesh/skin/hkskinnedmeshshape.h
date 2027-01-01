#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

class hkSkinnedMeshShape : public hkReferencedObject {
public:
    struct BoneSetIdDiscriminant {
    };
    struct BoneSet {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_boneBufferOffset;  // 0x0
        unsigned short m_numBones;  // 0x2
    };
    struct BoneSection {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        BoneSection(hkFinishLoadedObjectFlag);
        BoneSection();
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkMeshShape> m_meshBuffer;  // 0x0
        hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> m_startBoneSetId;  // 0x8
        short m_numBoneSets;  // 0xa
    };
    struct Part {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static bool less(const hkSkinnedMeshShape::Part &, const hkSkinnedMeshShape::Part &);
        static const hkInternalClassMember Members[0];
        int m_startVertex;  // 0x0
        int m_numVertices;  // 0x4
        int m_startIndex;  // 0x8
        int m_numIndices;  // 0xc
        hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> m_boneSetId;  // 0x10
        unsigned short m_meshSectionIndex;  // 0x12
        hkVector4f m_boundingSphere;  // 0x20
    };
    typedef hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> BoneSetId;
    virtual int getNumBoneSections() const = 0;
    virtual void getBoneSection(int, hkSkinnedMeshShape::BoneSection &) const = 0;
    virtual void getBoneSet(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>, hkSkinnedMeshShape::BoneSet &) const = 0;
    virtual void getBoneSetBones(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>, hkArray<short, hkContainerHeapAllocator> &) const = 0;
    virtual int getNumParts() const = 0;
    virtual void getPart(int, hkSkinnedMeshShape::Part &) const = 0;
    virtual void dbgOut() const;
    virtual const char * getName() const;
    virtual void setName(const char *);
    virtual void addBoneSection(hkMeshShape *, hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>, short);
    virtual void addPart(const hkSkinnedMeshShape::Part &);
    virtual void sortParts();
    virtual hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> addBoneSet(const short *, int);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkSkinnedMeshShape(hkFinishLoadedObjectFlag);
    hkSkinnedMeshShape();
    virtual ~hkSkinnedMeshShape();
    void computeBoneSectionMapping(int, hkMeshBoneIndexMapping &) const;
    void computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static const hkInternalClassMember Members[0];
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkStorageSkinnedMeshShape(hkFinishLoadedObjectFlag);
    hkStorageSkinnedMeshShape();
    void setBoneSectionMeshShape(int, hkMeshShape *);
    virtual int getNumBoneSections() const;
    virtual void getBoneSection(int, hkSkinnedMeshShape::BoneSection &) const;
    virtual void getBoneSet(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>, hkSkinnedMeshShape::BoneSet &) const;
    virtual void getBoneSetBones(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>, hkArray<short, hkContainerHeapAllocator> &) const;
    virtual int getNumParts() const;
    virtual void getPart(int, hkSkinnedMeshShape::Part &) const;
    virtual void sortParts();
    virtual void addBoneSection(hkMeshShape *, hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>, short);
    virtual void addPart(const hkSkinnedMeshShape::Part &);
    virtual const hkClass * getClassType() const;
    virtual const char * getName() const;
    virtual void setName(const char *);
    virtual hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> addBoneSet(const short *, int);
    static const hkInternalClassMember Members[0];
protected:
    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;  // 0x10
    hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator> m_boneSets;  // 0x20
    hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator> m_boneSections;  // 0x30
    hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator> m_parts;  // 0x40
    hkStringPtr m_name;  // 0x50
};
