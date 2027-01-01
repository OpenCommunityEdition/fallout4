#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkcachingshapephantom.h"
#include "bshavokmigration/bhkshapephantom.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkCachingShapePhantom.cpp"

NiImplementRTTI(bhkCachingShapePhantom, bhkShapePhantom);

bhkCachingShapePhantom::~bhkCachingShapePhantom() {
    Kill();
    --iCount;
}

NiObject *bhkCachingShapePhantom::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 38);
    return new bhkCachingShapePhantom;
}

namespace CreateNS_bhkCachingShapePhantom {

NiObject *Create() {
    return bhkCachingShapePhantom::CreateObject();
}

}  // namespace CreateNS_bhkCachingShapePhantom

NiObject *bhkCachingShapePhantom::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 50);
    bhkCachingShapePhantom *pobj = new bhkCachingShapePhantom;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkCachingShapePhantom::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 77);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkCachingShapePhantomCinfo), 16);
        pInfo = new (pscrapMem) hkCachingShapePhantomCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkCachingShapePhantomCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkCachingShapePhantom::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 98);
    if (abCreated && pInfo) {
        hkCachingShapePhantomCinfo *pcinfo = static_cast<hkCachingShapePhantomCinfo *>(pInfo);
        pcinfo->~hkCachingShapePhantomCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkCachingShapePhantom::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 138);
    bhkShapePhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}
