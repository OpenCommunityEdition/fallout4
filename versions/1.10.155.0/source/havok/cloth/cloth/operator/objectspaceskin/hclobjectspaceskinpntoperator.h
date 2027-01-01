#pragma once
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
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

class hclObjectSpaceSkinPNTOperator : public hclObjectSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceSkinPNTOperator);
    static const hkClass & staticClass();

    hclObjectSpaceSkinPNTOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceSkinOperator(flag), m_localPNTs(flag), m_localUnpackedPNTs(flag) {}

    hclObjectSpaceSkinPNTOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_PNT) {}
    virtual ~hclObjectSpaceSkinPNTOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator> m_localPNTs;  // 0xa0
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator> m_localUnpackedPNTs;  // 0xb0
};
