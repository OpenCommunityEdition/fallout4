#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "bshavokmigration/bhkspringaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkSpringAction.cpp"

NiImplementRTTI(bhkSpringAction, bhkBinaryAction);

bhkSpringAction::~bhkSpringAction() {
    Kill();
    --iCount;
}

NiObject *bhkSpringAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 104);
    return new bhkSpringAction;
}

namespace CreateNS_bhkSpringAction {

NiObject *Create() {
    return bhkSpringAction::CreateObject();
}

}  // namespace CreateNS_bhkSpringAction

NiObject *bhkSpringAction::CreateClone(NiCloningProcess &arCloneData) {
    bhkSpringAction *pobj = new bhkSpringAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkSpringAction::LoadBinary(NiStream &arStream) {
    bhkBinaryAction::LoadBinary(arStream);
}

void bhkSpringAction::SaveBinary(NiStream &arStream) {
    bhkBinaryAction::SaveBinary(arStream);
}

void bhkSpringAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 241);
    if (abCreated && pInfo) {
        hkSpringActionCinfo *pcinfo = static_cast<hkSpringActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkSpringAction::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 292);
    bhkBinaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

bool bhkSpringAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkSpringActionCinfo &cinfo = static_cast<hkSpringActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
