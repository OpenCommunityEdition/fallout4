#pragma once
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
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
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceSkinOperator);
    static const hkClass & staticClass();

    hclObjectSpaceSkinOperator(hkFinishLoadedObjectFlag flag)
        : hclOperator(flag), m_boneFromSkinMeshTransforms(flag), m_transformSubset(flag), m_objectSpaceDeformer(flag) {}

    hclObjectSpaceSkinOperator(hclOperatorType type) : hclOperator(type), m_outputBufferIndex(0), m_transformSetIndex(0) {}
    virtual ~hclObjectSpaceSkinOperator();
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;  // 0x20
    hkArray<unsigned short, hkContainerHeapAllocator> m_transformSubset;  // 0x30
    unsigned int m_outputBufferIndex;  // 0x40
    unsigned int m_transformSetIndex;  // 0x44
    hclObjectSpaceDeformer m_objectSpaceDeformer;  // 0x48
};
