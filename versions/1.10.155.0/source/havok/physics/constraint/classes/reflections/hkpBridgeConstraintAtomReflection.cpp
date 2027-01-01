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

// @f4 0x141df4330
// cleanupLoadedObjecthkpBridgeAtoms   hkpbridgeconstraintatomreflection.cpp:75
namespace f4m_141df4340 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBridgeAtoms_f()
{
}
}   // namespace f4m_141df4340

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

// @f4 0x141df4360
// cleanupLoadedObjecthkpBridgeConstraintAtom   hkpbridgeconstraintatomreflection.cpp:130
namespace f4m_141df4370 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBridgeConstraintAtom_f()
{
}
}   // namespace f4m_141df4370

// @f4 0x141df4370
// hkpBridgeAtoms::operator new   hkpbridgeconstraintatom.h:72
namespace f4m_141df4380 {
void* hkpBridgeAtoms_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df4380

// @f4 0x141df4380
// hkpBridgeConstraintAtom::operator new   hkpbridgeconstraintatom.h:28
namespace f4m_141df4390 {
void* hkpBridgeConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df4390

// @f4 0x142b0ab10
// `dynamic initializer for 'hkpBridgeAtomsClass''   hkpbridgeconstraintatomreflection.cpp:59
namespace f4m_142b0ab20 {
extern unsigned char hkpBridgeAtomsClass_Members[];
extern unsigned char hkpBridgeAtomsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBridgeAtomsClass()
{
    hkClass_ctor(hkpBridgeAtomsClass_f, "hkpBridgeAtoms", 0, 32, 0, 0, 0, 0, hkpBridgeAtomsClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ab20

// @f4 0x142b0ab70
// `dynamic initializer for 'hkpBridgeConstraintAtomClass''   hkpbridgeconstraintatomreflection.cpp:114
namespace f4m_142b0ab80 {
extern unsigned char hkpBridgeConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hkpBridgeConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBridgeConstraintAtomClass()
{
    hkClass_ctor(hkpBridgeConstraintAtomClass_f, "hkpBridgeConstraintAtom", hkpConstraintAtomClass, 32, 0, 0, 0, 0, hkpBridgeConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ab80
