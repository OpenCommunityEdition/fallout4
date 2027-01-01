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

class hclObjectSpaceSkinPOperator : public hclObjectSpaceSkinOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclObjectSpaceSkinPOperator);
    static const hkClass & staticClass();

    hclObjectSpaceSkinPOperator(hkFinishLoadedObjectFlag flag)
        : hclObjectSpaceSkinOperator(flag), m_localPs(flag), m_localUnpackedPs(flag) {}

    hclObjectSpaceSkinPOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_P) {}
    virtual ~hclObjectSpaceSkinPOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;  // 0xa0
    hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;  // 0xb0
};
