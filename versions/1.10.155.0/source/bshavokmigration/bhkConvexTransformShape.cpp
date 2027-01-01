#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkconvextransformshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkConvexTransformShape.cpp"

NiImplementRTTI(bhkConvexTransformShape, bhkConvexShape);

bhkConvexTransformShape::~bhkConvexTransformShape() {
    Kill();
    --iCount;
}

NiObject *bhkConvexTransformShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 62);
    return new bhkConvexTransformShape;
}

namespace CreateNS_bhkConvexTransformShape {

NiObject *Create() {
    return bhkConvexTransformShape::CreateObject();
}

}  // namespace CreateNS_bhkConvexTransformShape

NiObject *bhkConvexTransformShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 74);
    bhkConvexTransformShape *pobj = new bhkConvexTransformShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkConvexTransformShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 136);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkConvexTransformShapeCinfo), __alignof(hkConvexTransformShapeCinfo));
        pInfo = new (pscrapMem) hkConvexTransformShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkConvexTransformShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkConvexTransformShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 158);
    if (abCreated && pInfo) {
        hkConvexTransformShapeCinfo *pcinfo = static_cast<hkConvexTransformShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkConvexTransformShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkConvexShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_transform);
}

bool bhkConvexTransformShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkConvexTransformShapeCinfo &cinfo = static_cast<hkConvexTransformShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
