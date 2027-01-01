#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_sync.local.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESObjectREFR_Sync.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace TESObjectREFRSync {

const NiRTTI *REFRSyncController::GetRTTI() const {
    return &ms_RTTI;
}

REFRSyncController::~REFRSyncController() {}

bool REFRSyncController::TargetIsRequiredType() const {
    return true;
}

NiAVObject *REFRSyncController::GetAVTarget() const {
    return static_cast<NiAVObject *>(m_pkTarget);
}

REFRSyncController::REFRSyncController() {
    ExtraTrans.m_fScale = 1.0f;
}

NiObject *REFRSyncController::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    REFRSyncController *pREFRSyncController = new REFRSyncController;
    etMemContextS = MC_GB_ANIMATION;
    NiTimeController::CopyMembers(pREFRSyncController, arCloneData);
    return pREFRSyncController;
}

void REFRSyncController::CopyMembers(REFRSyncController *pDest, NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 195);
    NiTimeController::CopyMembers(pDest, arCloneData);
}

bool REFRSyncController::Remove(NiAVObject *apTarget) {
    if (apTarget) {
        NiTimeController *pController = apTarget->GetController(&ms_RTTI);
        if (pController) {
            apTarget->RemoveController(pController);
            return true;
        }
        return false;
    }
    return false;
}

void Remove(TESObjectREFR *apRef) {
    NiAVObject *pGet3D = apRef->Get3D(false);
    if (pGet3D) {
        NiTimeController *pController = pGet3D->GetController(&REFRSyncController::ms_RTTI);
        if (pController)
            pGet3D->RemoveController(pController);
    }
    NiAVObject *pGet3D2 = apRef->Get3D(true);
    if (pGet3D2) {
        NiTimeController *pController2 = pGet3D2->GetController(&REFRSyncController::ms_RTTI);
        if (pController2)
            pGet3D2->RemoveController(pController2);
    }
}

}  // namespace TESObjectREFRSync
