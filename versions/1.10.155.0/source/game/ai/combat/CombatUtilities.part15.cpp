#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x1410b8830
// CombatUtilities::CheckLocationSide   combatutilities.cpp:3409
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410b8840 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatUtilities
{
public:
    static bool CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation);
};

extern NiPoint3 NiPoint3_UNIT_Z;

// src: PC_PDB_2019 0x1410b8840
bool CombatUtilities::CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation)
{
    NiPoint3 diff = arLocation - arStartLocation;
    NiPoint3 side = NiPoint3(
        arVector.y * NiPoint3_UNIT_Z.z - arVector.z * NiPoint3_UNIT_Z.y,
        arVector.z * NiPoint3_UNIT_Z.x - arVector.x * NiPoint3_UNIT_Z.z,
        arVector.x * NiPoint3_UNIT_Z.y - arVector.y * NiPoint3_UNIT_Z.x
    );
    return (diff.x * side.x + diff.y * side.y + diff.z * side.z) > 0.0f;
}
}   // namespace f4m_1410b8840
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
