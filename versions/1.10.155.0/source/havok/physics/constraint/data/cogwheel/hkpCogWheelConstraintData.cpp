#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f714a0
// hkpCogWheelConstraintData::getType   hkpcogwheelconstraintdata.cpp:116
namespace f4m_141f714b0 {
class hkpCogWheelConstraintData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x141f714b0
int hkpCogWheelConstraintData::getType() const { return 22; }
}   // namespace f4m_141f714b0

// @f4 0x141f714b0
// hkpCogWheelConstraintData::isValid   hkpcogwheelconstraintdata.cpp:108
namespace f4m_141f714c0 {
// src: PC_PDB_2019 0x141f714c0
// hkpCogWheelConstraintData::isValid() const -- validates both rotations and
// the two angular limits stored at +0xb4/+0xb8 against a 1e-5 tolerance.

// The two isOrthonormal calls are bound by their decorated names via the
// shared hkRotationf declaration in hkPlanarPrelude.h.

extern "C" { extern const float DAT_142c89518; }

class hkpCogWheelConstraintData
{
public:
    virtual hkBool isValid() const;
private:
    char pad0[0x20];
    hkRotationf m_rotA;
    char padA[0x10];
    hkRotationf m_rotB;
    float pad1[5];
    float m_limitA;
    float m_limitB;
};

hkBool hkpCogWheelConstraintData::isValid() const
{
    bool ok = m_rotA.isOrthonormal(DAT_142c89518)
           && m_rotB.isOrthonormal(DAT_142c89518)
           && !hkMath::equal(0.0f, m_limitA, 1.192092896e-07F)
           && !hkMath::equal(0.0f, m_limitB, 1.192092896e-07F);
    return hkBool(ok);
}
}   // namespace f4m_141f714c0

// @f4 0x141f715a0
// hkpCogWheelConstraintData::getConstraintInfo   hkpcogwheelconstraintdata.cpp:121
namespace f4m_141f715b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpCogWheelConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace f4m_141f715b0

// @f4 0x141f715c0
// hkpCogWheelConstraintData::getRuntimeInfo   hkpcogwheelconstraintdata.cpp:126
namespace f4m_141f715d0 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpCogWheelConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 1;
    apArg3->m0 = 0x20;
}
}   // namespace f4m_141f715d0

// @f4 0x141f715d0
// hkpCogWheelConstraintData::Atoms::Atoms   hkpcogwheelconstraintdata.h:61
namespace f4m_141f715e0 {
struct Object
{
	unsigned short u0;
	char pad02[0x8e];
	unsigned short u90;
};


Object* hkpCogWheelConstraintData_Atoms_ctor(Object* apThis)
{
	apThis->u0 = 2;
	apThis->u90 = 0x16;
	return apThis;
}
}   // namespace f4m_141f715e0

// @f4 0x141f715f0
// hkpCogWheelConstraintAtom::hkpCogWheelConstraintAtom   hkpconstraintatom.h:1308
namespace f4m_141f71600 {
struct Object
{
	unsigned short u0;
};


Object* hkpCogWheelConstraintAtom_ctor(Object* apThis)
{
	apThis->u0 = 0x16;
	return apThis;
}
}   // namespace f4m_141f71600

// @f4 0x141f71600
// hkpCogWheelConstraintData::Atoms::getAtoms   hkpcogwheelconstraintdata.h:66
namespace f4m_141f71610 {
// Returns its argument unchanged.
void* hkpCogWheelConstraintData_Atoms_getAtoms(void* object)
{
    return object;
}
}   // namespace f4m_141f71610

// @f4 0x141f71610
// hkpCogWheelConstraintData::Atoms::getSizeOfAllAtoms   hkpcogwheelconstraintdata.h:69
namespace f4m_141f71620 {
// src: reasoned - constant getter
int hkpCogWheelConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 0xa0;
}
}   // namespace f4m_141f71620
