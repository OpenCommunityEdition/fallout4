#pragma once
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclStretchLinkConstraintSetMx : public hclConstraintSet {
public:
    struct Batch {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_restLengths[16];  // 0x0
        float m_stiffnesses[16];  // 0x40
        unsigned short m_particlesA[16];  // 0x80
        unsigned short m_particlesB[16];  // 0xa0
    };
    struct Single {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_restLength;  // 0x0
        float m_stiffness;  // 0x4
        unsigned int m_particleA;  // 0x8
        unsigned int m_particleB;  // 0xc
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclStretchLinkConstraintSetMx(hkFinishLoadedObjectFlag);
    hclStretchLinkConstraintSetMx();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
private:
    void _solveSingles(hkVector4f *, const hkSimdFloat32 &) const;
public:
    static const hkInternalClassMember Members[0];
    static const int BATCH_SIZE;
    hkArray<hclStretchLinkConstraintSetMx::Batch, hkContainerHeapAllocator> m_batches;  // 0x20
    hkArray<hclStretchLinkConstraintSetMx::Single, hkContainerHeapAllocator> m_singles;  // 0x30
};
