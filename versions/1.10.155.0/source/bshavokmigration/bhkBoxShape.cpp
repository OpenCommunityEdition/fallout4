#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkboxshape.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkBoxShape.cpp"

NiImplementRTTI(bhkBoxShape, bhkConvexShape);

void hkBoxShapeCinfo::Scale(float afScale) {
    m_halfExtents.fX = afScale * m_halfExtents.fX;
    m_halfExtents.fY = afScale * m_halfExtents.fY;
    m_halfExtents.fZ = afScale * m_halfExtents.fZ;
    m_halfExtents.fW = afScale * m_halfExtents.fW;
}

bhkBoxShape::~bhkBoxShape() {
    Kill();
    --iCount;
}

NiObject *bhkBoxShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 58);
    return new bhkBoxShape;
}

namespace CreateNS_bhkBoxShape {

NiObject *Create() {
    return bhkBoxShape::CreateObject();
}

}  // namespace CreateNS_bhkBoxShape

NiObject *bhkBoxShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 71);
    bhkBoxShape *pobj = new bhkBoxShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkBoxShape::SaveBinary(NiStream &arStream) {
    bhkConvexShape::SaveBinary(arStream);
}

hkSerializableCinfo &bhkBoxShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 169);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkBoxShapeCinfo), __alignof(hkBoxShapeCinfo));
        pInfo = new (pscrapMem) hkBoxShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkBoxShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkBoxShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 190);
    if (abCreated && pInfo) {
        hkBoxShapeCinfo *pcinfo = static_cast<hkBoxShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
