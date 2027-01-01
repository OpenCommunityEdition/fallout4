#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkorienthingedbodyaction.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkOrientHingedBodyAction.cpp"

NiImplementRTTI(bhkOrientHingedBodyAction, bhkUnaryAction);

bhkOrientHingedBodyAction::bhkOrientHingedBodyAction() {
}

bhkOrientHingedBodyAction::~bhkOrientHingedBodyAction() {
    Kill();
    --iCount;
}

NiObject *bhkOrientHingedBodyAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 61);
    return new bhkOrientHingedBodyAction;
}

namespace CreateNS_bhkOrientHingedBodyAction {

NiObject *Create() {
    return bhkOrientHingedBodyAction::CreateObject();
}

}  // namespace CreateNS_bhkOrientHingedBodyAction

NiObject *bhkOrientHingedBodyAction::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 73);
    bhkOrientHingedBodyAction *pobj = new bhkOrientHingedBodyAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkOrientHingedBodyAction::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    bhkUnaryAction::CopyMembers(apDest, arCloneData);
}

void bhkOrientHingedBodyAction::LoadBinary(NiStream &arStream) {
    bhkUnaryAction::LoadBinary(arStream);
}

void bhkOrientHingedBodyAction::SaveBinary(NiStream &arStream) {
    bhkUnaryAction::SaveBinary(arStream);
}

void bhkOrientHingedBodyAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 187);
    if (abCreated && pInfo) {
        hkOrientHingedBodyActionCinfo *pcinfo = static_cast<hkOrientHingedBodyActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkOrientHingedBodyAction::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 226);
    bhkUnaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void hkOrientHingedBodyActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkUnaryActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), HingeAxisLS);
    NiStreamSaveBinary(arStream.Ostr(), ForwardLS);
    NiStreamSaveBinary(arStream.Ostr(), fStrength);
    NiStreamSaveBinary(arStream.Ostr(), fDamping);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
}

bool bhkOrientHingedBodyAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkOrientHingedBodyActionCinfo &cinfo = static_cast<hkOrientHingedBodyActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
