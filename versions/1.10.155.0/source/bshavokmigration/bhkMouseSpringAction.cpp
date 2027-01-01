#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkmousespringaction.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkMouseSpringAction.cpp"

NiImplementRTTI(bhkMouseSpringAction, bhkUnaryAction);

bhkMouseSpringAction::~bhkMouseSpringAction() {
    Kill();
    --iCount;
}

NiObject *bhkMouseSpringAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 65);
    return new bhkMouseSpringAction;
}

namespace CreateNS_bhkMouseSpringAction {

NiObject *Create() {
    return bhkMouseSpringAction::CreateObject();
}

}  // namespace CreateNS_bhkMouseSpringAction

NiObject *bhkMouseSpringAction::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 77);
    bhkMouseSpringAction *pobj = new bhkMouseSpringAction;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkMouseSpringAction::LoadBinary(NiStream &arStream) {
    bhkUnaryAction::LoadBinary(arStream);
}

void bhkMouseSpringAction::SaveBinary(NiStream &arStream) {
    bhkUnaryAction::SaveBinary(arStream);
}

void bhkMouseSpringAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 186);
    if (abCreated && pInfo) {
        hkMouseSpringActionCinfo *pcinfo = static_cast<hkMouseSpringActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkMouseSpringActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkUnaryActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_positionInRbLocal);
    NiStreamSaveBinary(arStream.Ostr(), m_mousePositionInWorld);
    NiStreamSaveBinary(arStream.Ostr(), m_springDamping);
    NiStreamSaveBinary(arStream.Ostr(), m_springElasticity);
    NiStreamSaveBinary(arStream.Ostr(), m_maxRelativeForce);
    NiStreamSaveBinary(arStream.Ostr(), m_objectDamping);
}

bool bhkMouseSpringAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkMouseSpringActionCinfo &cinfo = static_cast<hkMouseSpringActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
