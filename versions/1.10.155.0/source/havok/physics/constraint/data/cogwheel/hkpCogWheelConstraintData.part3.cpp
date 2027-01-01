#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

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
