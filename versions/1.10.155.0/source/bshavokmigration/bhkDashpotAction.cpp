#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "bshavokmigration/bhkdashpotaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkDashpotAction.cpp"

NiImplementRTTI(bhkDashpotAction, bhkBinaryAction);

bhkDashpotAction::~bhkDashpotAction() {
    Kill();
    --iCount;
}

NiObject *bhkDashpotAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 55);
    return new bhkDashpotAction;
}

namespace CreateNS_bhkDashpotAction {

NiObject *Create() {
    return bhkDashpotAction::CreateObject();
}

}  // namespace CreateNS_bhkDashpotAction

NiObject *bhkDashpotAction::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 67);
    bhkDashpotAction *pobj = new bhkDashpotAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkDashpotAction::LoadBinary(NiStream &arStream) {
    bhkBinaryAction::LoadBinary(arStream);
}

void bhkDashpotAction::SaveBinary(NiStream &arStream) {
    bhkBinaryAction::SaveBinary(arStream);
}

hkSerializableCinfo &bhkDashpotAction::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 171);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkDashpotActionCinfo), __alignof(hkDashpotActionCinfo));
        pInfo = new (pscrapMem) hkDashpotActionCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkDashpotActionCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkDashpotAction::KillCinfo(bool abCreated) {
    if (abCreated && pInfo) {
        hkDashpotActionCinfo *pcinfo = static_cast<hkDashpotActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkDashpotActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkBinaryActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_pivotA);
    NiStreamSaveBinary(arStream.Ostr(), m_pivotB);
    NiStreamSaveBinary(arStream.Ostr(), m_strength);
    NiStreamSaveBinary(arStream.Ostr(), m_damping);
}

bool bhkDashpotAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkDashpotActionCinfo &cinfo = static_cast<hkDashpotActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
