#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkaabbphantom.h"
#include "bshavokmigration/bhkphantom.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkAabbPhantom.cpp"

NiImplementRTTI(bhkAabbPhantom, bhkPhantom);

bhkAabbPhantom::~bhkAabbPhantom() {
    Kill();
    --iCount;
}

NiObject *bhkAabbPhantom::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 51);
    return new bhkAabbPhantom;
}

namespace CreateNS_bhkAabbPhantom {

NiObject *Create() {
    return bhkAabbPhantom::CreateObject();
}

}  // namespace CreateNS_bhkAabbPhantom

NiObject *bhkAabbPhantom::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 63);
    bhkAabbPhantom *pobj = new bhkAabbPhantom;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkAabbPhantom::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 114);
    if (abCreated && pInfo) {
        hkAabbPhantomCinfo *pcinfo = static_cast<hkAabbPhantomCinfo *>(pInfo);
        pcinfo->~hkAabbPhantomCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkAabbPhantom::LoadBinary(NiStream &arStream) {
    bhkWorldObject::LoadBinary(arStream);
}

void bhkAabbPhantom::SaveBinary(NiStream &arStream) {
    bhkWorldObject::SaveBinary(arStream);
}

void bhkAabbPhantom::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 202);
    bhkPhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void hkAabbPhantomCinfo::WriteCInfo(NiStream &arStream) const {
    hkWorldObjectCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), aabb.m_min);
    NiStreamSaveBinary(arStream.Ostr(), aabb.m_max);
}

bool bhkAabbPhantom::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkAabbPhantomCinfo &cinfo = static_cast<hkAabbPhantomCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
