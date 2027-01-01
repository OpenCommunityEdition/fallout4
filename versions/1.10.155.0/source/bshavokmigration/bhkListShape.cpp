#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhklistshape.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkListShape.cpp"

NiImplementRTTI(bhkListShape, bhkShapeCollection);

bhkListShape::~bhkListShape() {
    Kill();
    --iCount;
}

NiObject *bhkListShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 66);
    return new bhkListShape;
}

namespace CreateNS_bhkListShape {

NiObject *Create() {
    return bhkListShape::CreateObject();
}

}  // namespace CreateNS_bhkListShape

NiObject *bhkListShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 78);
    bhkListShape *pobj = new bhkListShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkListShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 150);
    if (abCreated && pInfo) {
        hkListShapeCinfo *pcinfo = static_cast<hkListShapeCinfo *>(pInfo);
        pcinfo->~hkListShapeCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

bool bhkListShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkListShapeCinfo &cinfo = static_cast<hkListShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
