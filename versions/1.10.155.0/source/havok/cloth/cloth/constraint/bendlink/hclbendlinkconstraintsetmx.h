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

class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    struct Batch {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_bendMinLengths[16];  // 0x0
        float m_stretchMaxLengths[16];  // 0x40
        float m_stretchStiffnesses[16];  // 0x80
        float m_bendStiffnesses[16];  // 0xc0
        float m_invMassesA[16];  // 0x100
        float m_invMassesB[16];  // 0x140
        unsigned short m_particlesA[16];  // 0x180
        unsigned short m_particlesB[16];  // 0x1a0
    };
    struct Single {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_bendMinLength;  // 0x0
        float m_stretchMaxLength;  // 0x4
        float m_stretchStiffness;  // 0x8
        float m_bendStiffness;  // 0xc
        float m_invMassA;  // 0x10
        float m_invMassB;  // 0x14
        unsigned short m_particleA;  // 0x18
        unsigned short m_particleB;  // 0x1a
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBendLinkConstraintSetMx(hkFinishLoadedObjectFlag);
    hclBendLinkConstraintSetMx();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
private:
    void _solveSingles(hkVector4f *, const hkSimdFloat32 &) const;
public:
    static const hkInternalClassMember Members[0];
    static const int BATCH_SIZE;
    hkArray<hclBendLinkConstraintSetMx::Batch, hkContainerHeapAllocator> m_batches;  // 0x20
    hkArray<hclBendLinkConstraintSetMx::Single, hkContainerHeapAllocator> m_singles;  // 0x30
};
