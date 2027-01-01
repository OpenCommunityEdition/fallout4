#include "bsanimation/bsanimationupdatedata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/weaponanimationgraphmanagerholder.h"

bool WeaponAnimationGraphManagerHolder::TargetWeaponManager(NiAVObject &ar3DToAnimate) {
    return SetAnimationGraphTargets(ar3DToAnimate, true);
}

void WeaponAnimationGraphManagerHolder::UpdateWeaponManager(const BSAnimationUpdateData &arUpdateData) {
    UpdateAnimationGraphManager(arUpdateData);
}
