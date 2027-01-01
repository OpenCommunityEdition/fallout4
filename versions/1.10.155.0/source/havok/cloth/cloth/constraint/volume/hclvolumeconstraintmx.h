#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkReferencedObject;
class hkSimdFloat32;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclVolumeConstraintMxInstanceData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclVolumeConstraintMxInstanceData);
    hkTransformf m_transform;  // 0x10
    hkMatrix3f m_cachedEigenVec;  // 0x50
};

class hclVolumeConstraintMx : public hclConstraintSet {
public:
    struct FrameBatchData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FrameBatchData);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_frameVector[16];  // 0x0
        unsigned short m_particleIndex[16];  // 0x100
        float m_weight[16];  // 0x120
    };
    struct FrameSingleData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FrameSingleData);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_frameVector;  // 0x0
        unsigned short m_particleIndex;  // 0x10
        float m_weight;  // 0x14
    };
    struct ApplyBatchData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ApplyBatchData);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_frameVector[16];  // 0x0
        unsigned short m_particleIndex[16];  // 0x100
        float m_stiffness[16];  // 0x120
    };
    struct ApplySingleData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ApplySingleData);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_frameVector;  // 0x0
        unsigned short m_particleIndex;  // 0x10
        float m_stiffness;  // 0x14
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclVolumeConstraintMx);
    static const hkClass & staticClass();

    hclVolumeConstraintMx(hkFinishLoadedObjectFlag flag)
        : hclConstraintSet(flag), m_frameBatchDatas(flag), m_frameSingleDatas(flag), m_applyBatchDatas(flag), m_applySingleDatas(flag) {}

    hclVolumeConstraintMx() : hclConstraintSet(HCL_CONSTRAINTSET_VOLUME_MX) {}
    virtual hkReferencedObject * createInstanceData(const hclSimClothInstance *) const;
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
protected:
    void _calculateSinglesFramePosition(hkTransformf &, const hkVector4f *) const;
    void _calculateSinglesOptimalRigidTransform(const hkTransformf &, hkMatrix3f &, const hkVector4f *) const;
    void _extractFrameRotation(hkTransformf &, hkMatrix3f &, hkMatrix3f &) const;
    void _applySinglesForces(const hkTransformf &, hkVector4f *, const hkSimdFloat32 &) const;
public:
    static const hkInternalClassMember Members[0];
    static const int BATCH_SIZE;
    hkArray<hclVolumeConstraintMx::FrameBatchData, hkContainerHeapAllocator> m_frameBatchDatas;  // 0x20
    hkArray<hclVolumeConstraintMx::FrameSingleData, hkContainerHeapAllocator> m_frameSingleDatas;  // 0x30
    hkArray<hclVolumeConstraintMx::ApplyBatchData, hkContainerHeapAllocator> m_applyBatchDatas;  // 0x40
    hkArray<hclVolumeConstraintMx::ApplySingleData, hkContainerHeapAllocator> m_applySingleDatas;  // 0x50
};
