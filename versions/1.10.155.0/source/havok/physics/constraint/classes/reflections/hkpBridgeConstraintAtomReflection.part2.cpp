#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4310
// finishLoadedObjecthkpBridgeAtoms   hkpbridgeconstraintatomreflection.cpp:69
namespace f4m_141df4320 {
void hkpBridgeConstraintAtom_init(void* atom, void* data);

// When there is an atom and the count is non-zero, hands the atom and its data (+0x10) to hkpBridgeConstraintAtom_init.
void finishLoadedObjecthkpBridgeAtoms_f(char* atom, int count)
{
    if (atom && count) {
        hkpBridgeConstraintAtom_init(atom, *reinterpret_cast<void**>(atom + 0x10));
    }
}
}   // namespace f4m_141df4320

// @f4 0x141df4340
// finishLoadedObjecthkpBridgeConstraintAtom   hkpbridgeconstraintatomreflection.cpp:124
namespace f4m_141df4350 {
void hkpBridgeConstraintAtom_init(void* atom, void* data);

// When there is an atom and the count is not zero, passes the atom and its data pointer (+0x10) to hkpBridgeConstraintAtom_init.
void finishLoadedObjecthkpBridgeConstraintAtom_f(char* atom, int count)
{
    if (atom && count) {
        hkpBridgeConstraintAtom_init(atom, *reinterpret_cast<void**>(atom + 0x10));
    }
}
}   // namespace f4m_141df4350
