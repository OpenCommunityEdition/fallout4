#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77660
// hkpRotationalConstraintData::setInWorldSpace   hkprotationalconstraintdata.cpp:23
namespace f4m_141f77670 {
void hkRotationf_set(void* member, void* value);

// Hands the first value to the member at +0x30 and the second to the member at +0x60 (hkRotationf_set each).
void hkpRotationalConstraintData_setInWorldSpace(char* object, void* first, void* second)
{
    hkRotationf_set(object + 0x30, first);
    hkRotationf_set(object + 0x60, second);
}
}   // namespace f4m_141f77670

// @f4 0x141f776a0
// hkpRotationalConstraintData::getType   hkprotationalconstraintdata.cpp:59
namespace f4m_141f776b0 {
// hkpRotationalConstraintData::getType - virtual function slot 4.
// Returns the constraint data type identifier.
int hkpRotationalConstraintData_getType()
{
    return 16;
}
}   // namespace f4m_141f776b0

// @f4 0x141f776b0
// hkpRotationalConstraintData::isValid   hkprotationalconstraintdata.cpp:54
namespace f4m_141f776c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    unsigned char m60; // +0x60
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char hkRotationf_isOrthonormal(void*, float);

void* hkpRotationalConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if ((hkRotationf_isOrthonormal(&apArg1->m30, 1e-05f)) != 0)
    {
        if ((hkRotationf_isOrthonormal(&apArg1->m60, 1e-05f)) != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141f776c0

// @f4 0x141f77720
// hkpRotationalConstraintData::getConstraintInfo   hkprotationalconstraintdata.cpp:35
namespace f4m_141f77730 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRotationalConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x80, apArg2);
}
}   // namespace f4m_141f77730

// @f4 0x141f77740
// hkpRotationalConstraintData::getRuntimeInfo   hkprotationalconstraintdata.cpp:40
namespace f4m_141f77750 {
// src: PC_PDB_2019 0x141f77750
class hkBool {
public:
    char m_bool;
    operator bool() const { return m_bool != 0; }
};

class hkpConstraintData {
public:
    struct RuntimeInfo {
        int m_sizeOfExternalRuntime;
        int m_numSolverResults;
    };
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
};

class hkpRotationalConstraintData : public hkpConstraintData {
public:
    enum { SOLVER_RESULT_MAX = 3 };
    struct Runtime {
        char m_solverResults[0x18];
    };
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

// Solver results and runtime size are only reported when the caller wants a runtime.
void hkpRotationalConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    if (wantRuntime) {
        infoOut.m_numSolverResults = SOLVER_RESULT_MAX;
        infoOut.m_sizeOfExternalRuntime = sizeof(Runtime);
    } else {
        infoOut.m_numSolverResults = 0;
        infoOut.m_sizeOfExternalRuntime = 0;
    }
}
}   // namespace f4m_141f77750

// @f4 0x141f77760
// hkpRotationalConstraintData::Atoms::Atoms   hkprotationalconstraintdata.h:43
namespace f4m_141f77770 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m70; // +0x70
};


Object* hkpRotationalConstraintData_Atoms_ctor(Object* apArg1)
{
    apArg1->m0 = 4;
    apArg1->m70 = 0xd;
    return apArg1;
}
}   // namespace f4m_141f77770

// @f4 0x141f77780
// hkpRotationalConstraintData::Atoms::getAtoms   hkprotationalconstraintdata.h:48
namespace f4m_141f77790 {
struct Obj_141f77790
{
    void* hkpRotationalConstraintData_Atoms_getAtoms();
};

void* Obj_141f77790::hkpRotationalConstraintData_Atoms_getAtoms()
{
    return this;
}
}   // namespace f4m_141f77790

// @f4 0x141f77790
// hkpRotationalConstraintData::Atoms::getSizeOfAllAtoms   hkprotationalconstraintdata.h:51
namespace f4m_141f777a0 {
// hkpRotationalConstraintData::Atoms occupies 128 bytes: a
// hkpSetLocalRotationsConstraintAtom (112 bytes) followed by a
// hkpAngConstraintAtom (16 bytes).  getSizeOfAllAtoms reports that total.

int hkpRotationalConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 128;
}
}   // namespace f4m_141f777a0
