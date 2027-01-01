#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;
template <class T, class Allocator> class hkArray;
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT> struct hkHandle;

class hkSkinnedMeshShape : public hkReferencedObject {
public:
    struct BoneSetIdDiscriminant {
    };
    struct BoneSet {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoneSet);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        unsigned short m_boneBufferOffset;
        unsigned short m_numBones;
    };
    struct BoneSection {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoneSection);
        static const hkClass &staticClass();
        BoneSection(hkFinishLoadedObjectFlag);
        BoneSection();
        static const hkInternalClassMember Members[];
        hkRefPtr<hkMeshShape> m_meshBuffer;
        hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> m_startBoneSetId;
        short m_numBoneSets;
    };
    struct Part {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Part);
        static const hkClass &staticClass();
        static bool less(const Part &a, const Part &b) { return a.m_boneSetId < b.m_boneSetId; }
        static const hkInternalClassMember Members[];
        int m_startVertex;
        int m_numVertices;
        int m_startIndex;
        int m_numIndices;
        hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> m_boneSetId;
        unsigned short m_meshSectionIndex;
        hkVector4f m_boundingSphere;
    };
    typedef hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> BoneSetId;
    virtual int getNumBoneSections() const = 0;
    virtual void getBoneSection(int, BoneSection &) const = 0;
    virtual void getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant>, BoneSet &) const = 0;
    virtual void getBoneSetBones(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant>, hkArray<short, hkContainerHeapAllocator> &) const = 0;
    virtual int getNumParts() const = 0;
    virtual void getPart(int, Part &) const = 0;
    virtual void dbgOut() const;
    virtual const char *getName() const { return 0; }
    virtual void setName(const char *) {}
    virtual void addBoneSection(hkMeshShape *meshBuffer, hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> startBoneSetId, short numBoneSets) {}
    virtual void addPart(const Part &p) {}
    virtual void sortParts() {}
    virtual hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> addBoneSet(const short *__restrict bones, int numBones) { return hkHandle<unsigned short, 65535, BoneSetIdDiscriminant>::invalid(); }
    HK_DECLARE_CLASS_ALLOCATOR(hkSkinnedMeshShape);
    static const hkClass &staticClass();
    hkSkinnedMeshShape(hkFinishLoadedObjectFlag);
    hkSkinnedMeshShape();
    virtual ~hkSkinnedMeshShape();
    void computeBoneSectionMapping(int, hkMeshBoneIndexMapping &) const;
    void computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static const hkInternalClassMember Members[];
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkStorageSkinnedMeshShape);
    static const hkClass &staticClass();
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
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual void setName(const char *);
    virtual hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> addBoneSet(const short *, int);
    static const hkInternalClassMember Members[];
protected:
    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;
    hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator> m_boneSets;
    hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator> m_boneSections;
    hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator> m_parts;
    hkStringPtr m_name;
};
