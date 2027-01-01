#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/tesforms/world/tesobjectrefr_sync.local.h"

extern MEM_CONTEXT etMemContextS;

namespace TESObjectREFRSync {

const NiRTTI *REFRSyncController::GetRTTI() const {
    return &ms_RTTI;
}

bool REFRSyncController::TargetIsRequiredType() const {
    return true;
}

NiAVObject *REFRSyncController::GetAVTarget() const {
    return static_cast<NiAVObject *>(m_pkTarget);
}

void REFRSyncController::CopyMembers(REFRSyncController *pDest, NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiTimeController::CopyMembers(pDest, arCloneData);
}

}  // namespace TESObjectREFRSync
