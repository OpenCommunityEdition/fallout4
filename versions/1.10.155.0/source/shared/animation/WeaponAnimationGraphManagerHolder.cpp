#include <intrin.h>
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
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

namespace {

BSFixedString UncullBoneTagC("UncullBone");

}  // namespace

bool WeaponAnimationGraphManagerHolder::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager,
                                                                     BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) {
    spAnimationGraphManager = arspAnimGraphMgr;
    return true;
}

bool WeaponAnimationGraphManagerHolder::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph> &aspNewGraph) {
    if (aspNewGraph.GetPtr() && hOwner != BSUntypedPointerHandle<>::hNull)
        aspNewGraph->BSTEventSource<BSAnimationGraphEvent>::RegisterSink(this);
    return aspNewGraph.GetPtr() != 0;
}

void WeaponAnimationGraphManagerHolder::DetachWeaponManagerImpl(IAnimationGraphManagerHolder &arParentHolder) {
    BSTSmartPointer<BSAnimationGraphManager> spparentManager;
    BSTSmartPointer<BSAnimationGraphManager> spmyManager;
    if (arParentHolder.GetAnimationGraphManager(spparentManager)) {
        if (GetAnimationGraphManager(spmyManager))
            spparentManager->RemoveDependentManager(spmyManager);
    }
    if (spmyManager.GetPtr())
        ;
    if (spparentManager.GetPtr())
        ;
}
