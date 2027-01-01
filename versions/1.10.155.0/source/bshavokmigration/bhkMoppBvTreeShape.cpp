#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkbvtreeshape.h"
#include "bshavokmigration/bhkmoppbvtreeshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkMoppBvTreeShape.cpp"

NiImplementRTTI(bhkMoppBvTreeShape, bhkBvTreeShape);

bhkMoppBvTreeShape::~bhkMoppBvTreeShape() {
    Kill();
    --iCount;
}

NiObject *bhkMoppBvTreeShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 71);
    return new bhkMoppBvTreeShape;
}

namespace CreateNS_bhkMoppBvTreeShape {

NiObject *Create() {
    return bhkMoppBvTreeShape::CreateObject();
}

}  // namespace CreateNS_bhkMoppBvTreeShape

NiObject *bhkMoppBvTreeShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 83);
    bhkMoppBvTreeShape *pobj = new bhkMoppBvTreeShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkMoppBvTreeShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 154);
    if (abCreated && pInfo) {
        hkMoppBvTreeShapeCinfo *pcinfo = static_cast<hkMoppBvTreeShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

bool bhkMoppBvTreeShape::RegisterStreamables(NiStream &arStream) {
    return bhkBvTreeShape::RegisterStreamables(arStream);
}

void hkMoppBvTreeShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkBvTreeShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), fScale);
}

bool bhkMoppBvTreeShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkMoppBvTreeShapeCinfo &cinfo = static_cast<hkMoppBvTreeShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
