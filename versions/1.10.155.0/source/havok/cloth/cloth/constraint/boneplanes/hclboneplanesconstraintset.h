#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hclTransformSetUsageTracker;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBonePlanesConstraintSet : public hclConstraintSet {
public:
    struct BonePlane {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        BonePlane();
        static const hkInternalClassMember Members[0];
        hkVector4f m_planeEquationBone;  // 0x0
        unsigned short m_particleIndex;  // 0x10
        unsigned short m_transformIndex;  // 0x12
        float m_stiffness;  // 0x14
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBonePlanesConstraintSet(hkFinishLoadedObjectFlag);
    hclBonePlanesConstraintSet();
    virtual ~hclBonePlanesConstraintSet();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator> m_bonePlanes;  // 0x20
    unsigned int m_transformSetIndex;  // 0x30
};
