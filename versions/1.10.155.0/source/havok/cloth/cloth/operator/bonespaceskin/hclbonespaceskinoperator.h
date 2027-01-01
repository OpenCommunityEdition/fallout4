#pragma once
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBoneSpaceSkinOperator : public hclOperator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBoneSpaceSkinOperator(hkFinishLoadedObjectFlag);
    hclBoneSpaceSkinOperator(hclOperatorType);
    virtual ~hclBoneSpaceSkinOperator();
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    static const hkInternalClassMember Members[0];
    hkArray<unsigned short, hkContainerHeapAllocator> m_transformSubset;  // 0x20
    unsigned int m_outputBufferIndex;  // 0x30
    unsigned int m_transformSetIndex;  // 0x34
    hclBoneSpaceDeformer m_boneSpaceDeformer;  // 0x38
};
