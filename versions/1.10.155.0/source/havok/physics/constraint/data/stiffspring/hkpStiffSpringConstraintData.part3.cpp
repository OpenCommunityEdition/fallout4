#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14192d140
// hkpStiffSpringConstraintData::hkpStiffSpringConstraintData   hkpstiffspringconstraintdata.cpp:14
namespace f4m_14192d150 {
// addr: 0x14192d150
// src: RTTI hkpStiffSpringConstraintData, constructor; atom layout reasoned from the stored atom type ids

extern void* DAT_142dd5f98[];

struct hkBool_14192d150
{
    hkBool_14192d150(bool b) { m_bool = b; }
    hkBool_14192d150& operator=(bool e) { m_bool = e; return *this; }

    char m_bool;
};

struct hkEnum_14192d150
{
    hkEnum_14192d150(int e) : m_storage((uint16_t)e) {}

    uint16_t m_storage;
};

struct hkVector4_14192d150
{
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

struct hkpConstraintAtom_14192d150
{
    hkpConstraintAtom_14192d150(int type) : m_type(type) {}

    hkEnum_14192d150 m_type;   // 00
};

struct hkpSetLocalTranslationsConstraintAtom_14192d150 : public hkpConstraintAtom_14192d150
{
    hkpSetLocalTranslationsConstraintAtom_14192d150() : hkpConstraintAtom_14192d150(3) {}

    uint8_t pad02[0xe];
    hkVector4_14192d150 m_translationA;     // 10
    hkVector4_14192d150 m_translationB;     // 20
};

struct hkpSetupStabilizationAtom_14192d150 : public hkpConstraintAtom_14192d150
{
    hkpSetupStabilizationAtom_14192d150() : hkpConstraintAtom_14192d150(0x17), m_enabled(false), m_maxLinImpulse(3.40282e38f), m_maxAngImpulse(3.40282e38f), m_maxAngle(1.8446726e19f) {}

    hkBool_14192d150 m_enabled;  // 02
    uint8_t pad03[0x1];
    float m_maxLinImpulse;     // 04
    float m_maxAngImpulse;     // 08
    float m_maxAngle;          // 0C
};

struct hkpStiffSpringConstraintAtom_14192d150 : public hkpConstraintAtom_14192d150
{
    hkpStiffSpringConstraintAtom_14192d150() : hkpConstraintAtom_14192d150(6) {}

    uint8_t pad02[0x2];
    float m_length;            // 04
    float m_maxLength;         // 08
};

struct Atoms_14192d150
{
    hkpSetLocalTranslationsConstraintAtom_14192d150 m_pivots;      // 00
    hkpSetupStabilizationAtom_14192d150 m_setupStabilization;      // 30
    hkpStiffSpringConstraintAtom_14192d150 m_spring;               // 40
    uint8_t pad4C[0x4];
};

struct hkpConstraintData_14192d150
{
    hkpConstraintData_14192d150() : m_memSizeAndRefCount(0xffff0001), m_userData(0) {}

    void* vftable;                 // 00
    uint32_t m_memSizeAndRefCount; // 08
    uint8_t pad0C[0x4];
    uint64_t m_userData;           // 10
    uint8_t pad18[0x8];
};

struct hkpStiffSpringConstraintBase_14192d150 : public hkpConstraintData_14192d150
{
    hkpStiffSpringConstraintBase_14192d150() { vftable = DAT_142dd5f98; }
};

struct hkpStiffSpringConstraintData_14192d150 : public hkpStiffSpringConstraintBase_14192d150
{
    hkpStiffSpringConstraintData_14192d150()
    {
        m_atoms.m_pivots.m_translationA.setZero();
        m_atoms.m_pivots.m_translationB.setZero();
        m_atoms.m_setupStabilization.m_enabled = true;
        m_atoms.m_spring.m_length = 0.0f;
        m_atoms.m_spring.m_maxLength = 0.0f;
    }

    hkpStiffSpringConstraintData_14192d150* hkpStiffSpringConstraintData_ctor();

    Atoms_14192d150 m_atoms;       // 20
};

hkpStiffSpringConstraintData_14192d150* hkpStiffSpringConstraintData_14192d150::hkpStiffSpringConstraintData_ctor()
{
    this->hkpStiffSpringConstraintData_14192d150::hkpStiffSpringConstraintData_14192d150();
    return this;
}
}   // namespace f4m_14192d150

// @f4 0x14192d1e0
// hkpStiffSpringConstraintData::getType   hkpstiffspringconstraintdata.cpp:50
namespace f4m_14192d1f0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkpStiffSpringConstraintData_getType()
{
    return 8;
}
}   // namespace f4m_14192d1f0

// @f4 0x14192d1f0
// hkpStiffSpringConstraintData::getConstraintInfo   hkpstiffspringconstraintdata.cpp:23
namespace f4m_14192d200 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpStiffSpringConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x4c, apArg2);
}
}   // namespace f4m_14192d200

// @f4 0x14192d210
// hkpStiffSpringConstraintData::getRuntimeInfo   hkpstiffspringconstraintdata.cpp:29
namespace f4m_14192d220 {
struct hkBool
{
    char m_bool;
};

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime;
    int m_numSolverResults;
};

class hkpStiffSpringConstraintData
{
public:
    void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
};

// src: PC_PDB_2019 0x14192d220
void hkpStiffSpringConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
{
    if (wantRuntime.m_bool)
    {
        infoOut.m_numSolverResults = 1;
        infoOut.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        infoOut.m_sizeOfExternalRuntime = 0;
        infoOut.m_numSolverResults = 0;
    }
}
}   // namespace f4m_14192d220

// @f4 0x14192d230
// hkpStiffSpringConstraintData::Atoms::Atoms   hkpstiffspringconstraintdata.h:43
namespace f4m_14192d240 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x2e];
    unsigned short m30; // +0x30
    unsigned char m32; // +0x32
    uint8_t pad33[0x1];
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned short m40; // +0x40
};


Object* hkpStiffSpringConstraintData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 3;
    apArg1->m30 = 0x17;
    (&apArg1->m32)[0] = 0;
    apArg1->m34 = 0x7f7fffee;
    apArg1->m38 = 0x7f7fffee;
    apArg1->m3c = 0x5f7ffff0;
    (&apArg1->m40)[0] = 6;
    return apArg1;
}
}   // namespace f4m_14192d240
