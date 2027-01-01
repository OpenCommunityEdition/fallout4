#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkconvextranslateshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkConvexTranslateShape.cpp"

NiImplementRTTI(bhkConvexTranslateShape, bhkConvexShape);

bhkConvexTranslateShape::~bhkConvexTranslateShape() {
    Kill();
    --iCount;
}

NiObject *bhkConvexTranslateShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 62);
    return new bhkConvexTranslateShape;
}

namespace CreateNS_bhkConvexTranslateShape {

NiObject *Create() {
    return bhkConvexTranslateShape::CreateObject();
}

}  // namespace CreateNS_bhkConvexTranslateShape

NiObject *bhkConvexTranslateShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 74);
    bhkConvexTranslateShape *pobj = new bhkConvexTranslateShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkConvexTranslateShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 158);
    if (abCreated && pInfo) {
        hkConvexTranslateShapeCinfo *pcinfo = static_cast<hkConvexTranslateShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void hkConvexTranslateShapeCinfo::WriteCInfo(NiStream &arStream) const {
    hkConvexShapeCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), m_translation);
}

bool bhkConvexTranslateShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkConvexTranslateShapeCinfo &cinfo = static_cast<hkConvexTranslateShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
