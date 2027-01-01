#pragma once
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclObjectSpaceSkinOperator : public hclOperator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclObjectSpaceSkinOperator(hkFinishLoadedObjectFlag);
    hclObjectSpaceSkinOperator(hclOperatorType);
    virtual ~hclObjectSpaceSkinOperator();
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;  // 0x20
    hkArray<unsigned short, hkContainerHeapAllocator> m_transformSubset;  // 0x30
    unsigned int m_outputBufferIndex;  // 0x40
    unsigned int m_transformSetIndex;  // 0x44
    hclObjectSpaceDeformer m_objectSpaceDeformer;  // 0x48
};
