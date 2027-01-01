#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhktriangleshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkTriangleShape.cpp"

NiImplementRTTI(bhkTriangleShape, bhkConvexShape);

bhkTriangleShape::~bhkTriangleShape() {
    Kill();
    --iCount;
}

NiObject *bhkTriangleShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 67);
    return new bhkTriangleShape;
}

namespace CreateNS_bhkTriangleShape {

NiObject *Create() {
    return bhkTriangleShape::CreateObject();
}

}  // namespace CreateNS_bhkTriangleShape

NiObject *bhkTriangleShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 79);
    bhkTriangleShape *pobj = new bhkTriangleShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkTriangleShape::SaveBinary(NiStream &arStream) {
    bhkConvexShape::SaveBinary(arStream);
}

hkSerializableCinfo &bhkTriangleShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 183);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkTriangleShapeCinfo), __alignof(hkTriangleShapeCinfo));
        pInfo = new (pscrapMem) hkTriangleShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkTriangleShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkTriangleShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 204);
    if (abCreated && pInfo) {
        hkTriangleShapeCinfo *pcinfo = static_cast<hkTriangleShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkTriangleShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 249);
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}
