#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkcylindershape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkCylinderShape.cpp"

NiImplementRTTI(bhkCylinderShape, bhkConvexShape);

bhkCylinderShape::~bhkCylinderShape() {
    Kill();
    --iCount;
}

NiObject *bhkCylinderShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 84);
    return new bhkCylinderShape;
}

namespace CreateNS_bhkCylinderShape {

NiObject *Create() {
    return bhkCylinderShape::CreateObject();
}

}  // namespace CreateNS_bhkCylinderShape

NiObject *bhkCylinderShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 96);
    bhkCylinderShape *pobj = new bhkCylinderShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkCylinderShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 163);
    if (abCreated && pInfo) {
        hkCylinderShapeCinfo *pcinfo = static_cast<hkCylinderShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkCylinderShape::SaveBinary(NiStream &arStream) {
    bhkConvexShape::SaveBinary(arStream);
}
