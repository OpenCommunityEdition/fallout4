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

class hclObjectSpaceSkinPNOperator : public hclObjectSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceSkinPNOperator);
    static const hkClass & staticClass();

    hclObjectSpaceSkinPNOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceSkinOperator(flag), m_localPNs(flag), m_localUnpackedPNs(flag) {}

    hclObjectSpaceSkinPNOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_PN) {}
    virtual ~hclObjectSpaceSkinPNOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator> m_localPNs;  // 0xa0
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator> m_localUnpackedPNs;  // 0xb0
};
