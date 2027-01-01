#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkangulardashpotaction.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkAngularDashpotAction.cpp"

NiImplementRTTI(bhkAngularDashpotAction, bhkBinaryAction);

bhkAngularDashpotAction::~bhkAngularDashpotAction() {
    Kill();
    --iCount;
}

NiObject *bhkAngularDashpotAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 50);
    return new bhkAngularDashpotAction;
}

namespace CreateNS_bhkAngularDashpotAction {

NiObject *Create() {
    return bhkAngularDashpotAction::CreateObject();
}

}  // namespace CreateNS_bhkAngularDashpotAction

NiObject *bhkAngularDashpotAction::CreateClone(NiCloningProcess &arCloneData) {
    bhkAngularDashpotAction *pobj = new bhkAngularDashpotAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkAngularDashpotAction::LoadBinary(NiStream &arStream) {
    bhkBinaryAction::LoadBinary(arStream);
}

void bhkAngularDashpotAction::SaveBinary(NiStream &arStream) {
    bhkBinaryAction::SaveBinary(arStream);
}

hkSerializableCinfo &bhkAngularDashpotAction::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 138);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkAngularDashpotActionCinfo), __alignof(hkAngularDashpotActionCinfo));
        pInfo = new (pscrapMem) hkAngularDashpotActionCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkAngularDashpotActionCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkAngularDashpotAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 160);
    if (abCreated && pInfo) {
        hkAngularDashpotActionCinfo *pcinfo = static_cast<hkAngularDashpotActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkAngularDashpotAction::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 205);
    bhkBinaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void hkAngularDashpotActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkBinaryActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_rotation);
    NiStreamSaveBinary(arStream.Ostr(), m_strength);
    NiStreamSaveBinary(arStream.Ostr(), m_damping);
}

bool bhkAngularDashpotAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkAngularDashpotActionCinfo &cinfo = static_cast<hkAngularDashpotActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
