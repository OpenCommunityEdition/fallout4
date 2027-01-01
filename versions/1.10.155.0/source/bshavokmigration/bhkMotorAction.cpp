#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkmotoraction.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkMotorAction.cpp"

NiImplementRTTI(bhkMotorAction, bhkUnaryAction);

bhkMotorAction::~bhkMotorAction() {
    Kill();
    --iCount;
}

NiObject *bhkMotorAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 51);
    return new bhkMotorAction;
}

namespace CreateNS_bhkMotorAction {

NiObject *Create() {
    return bhkMotorAction::CreateObject();
}

}  // namespace CreateNS_bhkMotorAction

NiObject *bhkMotorAction::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 63);
    bhkMotorAction *pobj = new bhkMotorAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkMotorAction::LoadBinary(NiStream &arStream) {
    bhkUnaryAction::LoadBinary(arStream);
}

void bhkMotorAction::SaveBinary(NiStream &arStream) {
    bhkUnaryAction::SaveBinary(arStream);
}

void bhkMotorAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 163);
    if (abCreated && pInfo) {
        hkMotorActionCinfo *pcinfo = static_cast<hkMotorActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkMotorActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkUnaryActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_axis);
    NiStreamSaveBinary(arStream.Ostr(), m_spinRate);
    NiStreamSaveBinary(arStream.Ostr(), m_gain);
    NiStreamSaveBinary(arStream.Ostr(), m_active);
}

bool bhkMotorAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkMotorActionCinfo &cinfo = static_cast<hkMotorActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
