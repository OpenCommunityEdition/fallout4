#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhktransformshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkTransformShape.cpp"

NiImplementRTTI(bhkTransformShape, bhkShape);

void hkTransformShapeCinfo::Scale(float afScale) {
    m_transform.Trans.fX = afScale * m_transform.Trans.fX;
    m_transform.Trans.fY = afScale * m_transform.Trans.fY;
    m_transform.Trans.fZ = afScale * m_transform.Trans.fZ;
    m_transform.Trans.fW = afScale * m_transform.Trans.fW;
}

bhkTransformShape::~bhkTransformShape() {
    Kill();
    --iCount;
}

NiObject *bhkTransformShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 65);
    return new bhkTransformShape;
}

namespace CreateNS_bhkTransformShape {

NiObject *Create() {
    return bhkTransformShape::CreateObject();
}

}  // namespace CreateNS_bhkTransformShape

NiObject *bhkTransformShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 77);
    bhkTransformShape *pobj = new bhkTransformShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkTransformShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 161);
    if (abCreated && pInfo) {
        hkTransformShapeCinfo *pcinfo = static_cast<hkTransformShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkTransformShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_transform);
}

bool bhkTransformShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkTransformShapeCinfo &cinfo = static_cast<hkTransformShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
