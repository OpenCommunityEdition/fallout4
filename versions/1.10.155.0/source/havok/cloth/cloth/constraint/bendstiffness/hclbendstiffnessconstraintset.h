#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    struct Link {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Link();
        static const hkInternalClassMember Members[0];
        float m_weightA;  // 0x0
        float m_weightB;  // 0x4
        float m_weightC;  // 0x8
        float m_weightD;  // 0xc
        float m_bendStiffness;  // 0x10
        float m_restCurvature;  // 0x14
        unsigned short m_particleA;  // 0x18
        unsigned short m_particleB;  // 0x1a
        unsigned short m_particleC;  // 0x1c
        unsigned short m_particleD;  // 0x1e
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBendStiffnessConstraintSet(hkFinishLoadedObjectFlag);
    hclBendStiffnessConstraintSet();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBendStiffnessConstraintSet::Link, hkContainerHeapAllocator> m_links;  // 0x20
    hkBool m_useRestPoseConfig;  // 0x30
};
