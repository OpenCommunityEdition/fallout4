#pragma once
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSet;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBoneSpaceSkinPOperator : public hclBoneSpaceSkinOperator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBoneSpaceSkinPOperator(hkFinishLoadedObjectFlag);
    hclBoneSpaceSkinPOperator();
    virtual ~hclBoneSpaceSkinPOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;  // 0x90
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;  // 0xa0
};
