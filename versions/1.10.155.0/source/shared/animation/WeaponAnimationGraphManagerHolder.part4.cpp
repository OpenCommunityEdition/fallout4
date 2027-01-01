#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1408224e0
// WeaponAnimationGraphManagerHolder::TargetWeaponManager   weaponanimationgraphmanagerholder.cpp:53
namespace f4m_1408224f0 {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void*, void*, unsigned char);

void WeaponAnimationGraphManagerHolder_TargetWeaponManager(void* apArg1, void* apArg2)
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets(apArg1, apArg2, 1);
}
}   // namespace f4m_1408224f0

// @f4 0x1408224f0
// WeaponAnimationGraphManagerHolder::UpdateWeaponManager   weaponanimationgraphmanagerholder.cpp:60
namespace f4m_140822500 {
void IAnimationGraphManagerHolder_UpdateAnimationGraphManager();

void WeaponAnimationGraphManagerHolder_UpdateWeaponManager(void)
{
    IAnimationGraphManagerHolder_UpdateAnimationGraphManager();
    return;
}
}   // namespace f4m_140822500
