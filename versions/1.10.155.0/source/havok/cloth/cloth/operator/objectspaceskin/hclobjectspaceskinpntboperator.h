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

class hclObjectSpaceSkinPNTBOperator : public hclObjectSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceSkinPNTBOperator);
    static const hkClass & staticClass();

    hclObjectSpaceSkinPNTBOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceSkinOperator(flag), m_localPNTBs(flag), m_localUnpackedPNTBs(flag) {}

    hclObjectSpaceSkinPNTBOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_PNTB) {}
    virtual ~hclObjectSpaceSkinPNTBOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> m_localPNTBs;  // 0xa0
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> m_localUnpackedPNTBs;  // 0xb0
};
