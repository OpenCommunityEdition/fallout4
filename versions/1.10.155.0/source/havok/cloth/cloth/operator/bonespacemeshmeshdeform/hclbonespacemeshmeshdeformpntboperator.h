#pragma once
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBoneSpaceMeshMeshDeformPNTBOperator(hkFinishLoadedObjectFlag);
    hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> m_localPNTBs;  // 0x98
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> m_localUnpackedPNTBs;  // 0xa8
};
