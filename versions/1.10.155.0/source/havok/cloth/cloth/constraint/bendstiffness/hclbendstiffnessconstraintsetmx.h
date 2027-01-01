#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    struct Batch {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_weightsA[16];  // 0x0
        float m_weightsB[16];  // 0x40
        float m_weightsC[16];  // 0x80
        float m_weightsD[16];  // 0xc0
        float m_bendStiffnesses[16];  // 0x100
        float m_restCurvatures[16];  // 0x140
        float m_invMassesA[16];  // 0x180
        float m_invMassesB[16];  // 0x1c0
        float m_invMassesC[16];  // 0x200
        float m_invMassesD[16];  // 0x240
        unsigned short m_particlesA[16];  // 0x280
        unsigned short m_particlesB[16];  // 0x2a0
        unsigned short m_particlesC[16];  // 0x2c0
        unsigned short m_particlesD[16];  // 0x2e0
    };
    struct Single {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_weightA;  // 0x0
        float m_weightB;  // 0x4
        float m_weightC;  // 0x8
        float m_weightD;  // 0xc
        float m_bendStiffness;  // 0x10
        float m_restCurvature;  // 0x14
        float m_invMassA;  // 0x18
        float m_invMassB;  // 0x1c
        float m_invMassC;  // 0x20
        float m_invMassD;  // 0x24
        unsigned short m_particleA;  // 0x28
        unsigned short m_particleB;  // 0x2a
        unsigned short m_particleC;  // 0x2c
        unsigned short m_particleD;  // 0x2e
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBendStiffnessConstraintSetMx(hkFinishLoadedObjectFlag);
    hclBendStiffnessConstraintSetMx();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
private:
    void _solveSingles(hkVector4f *, const hkSimdFloat32 &) const;
    void _solveSinglesRestPoseConfig(hkVector4f *, const hkSimdFloat32 &) const;
public:
    static const hkInternalClassMember Members[0];
    static const int BATCH_SIZE;
    hkArray<hclBendStiffnessConstraintSetMx::Batch, hkContainerHeapAllocator> m_batches;  // 0x20
    hkArray<hclBendStiffnessConstraintSetMx::Single, hkContainerHeapAllocator> m_singles;  // 0x30
    hkBool m_useRestPoseConfig;  // 0x40
};
