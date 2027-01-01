#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkliquidaction.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkLiquidAction.cpp"

NiImplementRTTI(bhkLiquidAction, bhkUnaryAction);

void bhkLiquidAction::CopyCinfo(hkLiquidActionCinfo &arInfo) {
    bhkUnaryAction::CopyCinfo(arInfo);
    arInfo.fInitialStickForce = fInitialStickForce;
    arInfo.fStickStrength = fStickStrength;
    arInfo.fNeighborDistance = fNeighborDistance;
    arInfo.fNeighborStrength = fNeighborStrength;
}

NiObject *bhkLiquidAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 88);
    return new bhkLiquidAction;
}

namespace CreateNS_bhkLiquidAction {

NiObject *Create() {
    return bhkLiquidAction::CreateObject();
}

}  // namespace CreateNS_bhkLiquidAction

NiObject *bhkLiquidAction::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 100);
    bhkLiquidAction *pobj = new bhkLiquidAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkLiquidAction::LoadBinary(NiStream &arStream) {
    bhkUnaryAction::LoadBinary(arStream);
}

void bhkLiquidAction::SaveBinary(NiStream &arStream) {
    bhkUnaryAction::SaveBinary(arStream);
}

void bhkLiquidAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 204);
    if (abCreated && pInfo) {
        hkLiquidActionCinfo *pcinfo = static_cast<hkLiquidActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkLiquidAction::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 465);
    bhkUnaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void hkLiquidActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkUnaryActionCinfo::WriteCInfo(arStream);
    NiStreamSaveBinary(arStream.Ostr(), fInitialStickForce);
    NiStreamSaveBinary(arStream.Ostr(), fStickStrength);
    NiStreamSaveBinary(arStream.Ostr(), fNeighborDistance);
    NiStreamSaveBinary(arStream.Ostr(), fNeighborStrength);
}

bool bhkLiquidAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkLiquidActionCinfo &cinfo = static_cast<hkLiquidActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
