#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkconvexverticesshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkConvexVerticesShape.cpp"

NiImplementRTTI(bhkConvexVerticesShape, bhkConvexShape);

bhkConvexVerticesShape::~bhkConvexVerticesShape() {
    Kill();
    --iCount;
}

NiObject *bhkConvexVerticesShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 76);
    return new bhkConvexVerticesShape;
}

namespace CreateNS_bhkConvexVerticesShape {

NiObject *Create() {
    return bhkConvexVerticesShape::CreateObject();
}

}  // namespace CreateNS_bhkConvexVerticesShape

NiObject *bhkConvexVerticesShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 88);
    bhkConvexVerticesShape *pobj = new bhkConvexVerticesShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkConvexVerticesShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 155);
    if (abCreated && pInfo) {
        hkConvexVerticesShapeCinfo *pcinfo = static_cast<hkConvexVerticesShapeCinfo *>(pInfo);
        pcinfo->~hkConvexVerticesShapeCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkConvexVerticesShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 281);
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

bool bhkConvexVerticesShape::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkConvexVerticesShapeCinfo &cinfo = static_cast<hkConvexVerticesShapeCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}
