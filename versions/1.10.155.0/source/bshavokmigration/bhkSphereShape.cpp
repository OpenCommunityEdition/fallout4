#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhksphereshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkSphereShape.cpp"

NiImplementRTTI(bhkSphereShape, bhkConvexShape);

bhkSphereShape::~bhkSphereShape() {
    Kill();
    --iCount;
}

NiObject *bhkSphereShape::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 39);
    return new bhkSphereShape;
}

namespace CreateNS_bhkSphereShape {

NiObject *Create() {
    return bhkSphereShape::CreateObject();
}

}  // namespace CreateNS_bhkSphereShape

NiObject *bhkSphereShape::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 51);
    bhkSphereShape *pobj = new bhkSphereShape;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkSphereShape::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 94);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkSphereShapeCinfo), 16);
        pInfo = new (pscrapMem) hkSphereShapeCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkSphereShapeCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkSphereShape::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 116);
    if (abCreated && pInfo) {
        hkSphereShapeCinfo *pcinfo = static_cast<hkSphereShapeCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkSphereShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 155);
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void bhkSphereShape::BuildDisplayGeometry(NiNode *apNode, const NiColor &arColor) {}
