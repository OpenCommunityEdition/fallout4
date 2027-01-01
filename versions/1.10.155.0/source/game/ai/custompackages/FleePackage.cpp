#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/custompackages/fleepackage.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void FleePackage::SetTeleportDoor(TESObjectREFR *apdoor) {
    hTeleportDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apdoor);
}

void FleePackage::SetRefFleeTo(TESObjectREFR *apRef) {
    FleePackage *pFleePackage = this;
    if (apRef && !apRef->QRefCount()) {
        pFleePackage->hRefFleeTo = BSUntypedPointerHandle<21, 5>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
        pFleePackage->hRefFleeTo = hRef;
    }
}
