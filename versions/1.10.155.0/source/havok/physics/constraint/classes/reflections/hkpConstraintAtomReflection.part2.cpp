#include "f4_common.h"


// @f4 0x141df38a0
// finishLoadedObjecthkpAngMotorConstraintAtom   hkpconstraintatomreflection.cpp:379
namespace f4m_141df38b0 {
// Marks the three 16-bit indexes of the constraint atom (+0x4, +0x6, +0x8) as unset (-1), when there is an atom.
void finishLoadedObjecthkpAngMotorConstraintAtom_f(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
        *reinterpret_cast<int16_t*>(atom + 8) = unset;
    }
}
}   // namespace f4m_141df38b0

// @f4 0x141df39f0
// finishLoadedObjecthkpLinMotorConstraintAtom   hkpconstraintatomreflection.cpp:1119
namespace f4m_141df3a00 {
// Marks both 16-bit indexes of the constraint atom (+0x4 and +0x6) as unset (-1), when there is an atom.
void finishLoadedObjecthkpLinMotorConstraintAtom_f(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}
}   // namespace f4m_141df3a00

// @f4 0x141df3aa0
// finishLoadedObjecthkpRagdollMotorConstraintAtom   hkpconstraintatomreflection.cpp:1400
namespace f4m_141df3ab0 {
// Sets both 16-bit indexes of the constraint atom (+0x4 and +0x6) to -1 (unset), when there is an atom.
void finishLoadedObjecthkpRagdollMotorConstraintAtom_f(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}
}   // namespace f4m_141df3ab0
