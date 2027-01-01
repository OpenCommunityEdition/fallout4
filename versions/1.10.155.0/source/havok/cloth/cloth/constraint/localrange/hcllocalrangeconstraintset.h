#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    enum ForceUpgrade6 {
        HCL_FORCE_UPGRADE6,
    };
    struct LocalConstraint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LocalConstraint);
        static const hkClass & staticClass();

        LocalConstraint()
            : m_particleIndex(0), m_referenceVertex(0), m_maximumDistance(3.40282e+38f), m_maxNormalDistance(3.40282e+38f),
              m_minNormalDistance(-3.40282e+38f) {}

        static const hkInternalClassMember Members[0];
        unsigned short m_particleIndex;  // 0x0
        unsigned short m_referenceVertex;  // 0x2
        float m_maximumDistance;  // 0x4
        float m_maxNormalDistance;  // 0x8
        float m_minNormalDistance;  // 0xc
    };
    enum ShapeType {
        SHAPE_SPHERE,
        SHAPE_CYLINDER,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclLocalRangeConstraintSet);
    static const hkClass & staticClass();
    hclLocalRangeConstraintSet(hkFinishLoadedObjectFlag flag) : hclConstraintSet(flag), m_localConstraints(flag) {}
    hclLocalRangeConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_LOCAL_RANGE), m_stiffness(1.0f), m_shapeType(SHAPE_SPHERE) {}
    virtual ~hclLocalRangeConstraintSet();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclLocalRangeConstraintSet::LocalConstraint, hkContainerHeapAllocator> m_localConstraints;  // 0x20
    unsigned int m_referenceMeshBufferIdx;  // 0x30
    float m_stiffness;  // 0x34
    hkEnum<hclLocalRangeConstraintSet::ShapeType, unsigned int> m_shapeType;  // 0x38
    hkBool m_applyNormalComponent;  // 0x3c
};
