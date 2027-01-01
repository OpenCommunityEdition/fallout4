#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        LocalConstraint();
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclLocalRangeConstraintSet(hkFinishLoadedObjectFlag);
    hclLocalRangeConstraintSet();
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
