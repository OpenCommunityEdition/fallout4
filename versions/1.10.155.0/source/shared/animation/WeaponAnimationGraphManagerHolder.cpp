#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/weaponanimationgraphmanagerholder.h"
#include "shared/tesforms/world/tesobjectrefr.h"

WeaponAnimationGraphManagerHolder::WeaponAnimationGraphManagerHolder() {
}

WeaponAnimationGraphManagerHolder::~WeaponAnimationGraphManagerHolder() {}

bool WeaponAnimationGraphManagerHolder::CreateWeaponManager(const char *apProjectPath, IAnimationGraphManagerHolder &arParentHolder,
                                                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner) {
    hOwner = ahOwner;
    if (apProjectPath && CreateAnimationGraphManager(apProjectPath)) {
        SetManagerAsDependent(arParentHolder);
        return true;
    }
    return false;
}

bool WeaponAnimationGraphManagerHolder::TargetWeaponManager(NiAVObject &ar3DToAnimate) {
    return SetAnimationGraphTargets(ar3DToAnimate, true);
}

void WeaponAnimationGraphManagerHolder::UpdateWeaponManager(const BSAnimationUpdateData &arUpdateData) {
    UpdateAnimationGraphManager(arUpdateData);
}

bool WeaponAnimationGraphManagerHolder::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager,
                                                                     BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) {
    spAnimationGraphManager = arspAnimGraphMgr;
    return true;
}
