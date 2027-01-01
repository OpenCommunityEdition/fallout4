#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkshapephantom.h"
#include "bshavokmigration/bhksimpleshapephantom.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkSimpleShapePhantom.cpp"

NiImplementRTTI(bhkSimpleShapePhantom, bhkShapePhantom);

bhkSimpleShapePhantom::~bhkSimpleShapePhantom() {
    Kill();
    --iCount;
}

NiObject *bhkSimpleShapePhantom::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 39);
    return new bhkSimpleShapePhantom;
}

namespace CreateNS_bhkSimpleShapePhantom {

NiObject *Create() {
    return bhkSimpleShapePhantom::CreateObject();
}

}  // namespace CreateNS_bhkSimpleShapePhantom

NiObject *bhkSimpleShapePhantom::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 51);
    bhkSimpleShapePhantom *pobj = new bhkSimpleShapePhantom;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkSimpleShapePhantom::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 78);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkSimpleShapePhantomCinfo), 16);
        pInfo = new (pscrapMem) hkSimpleShapePhantomCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkSimpleShapePhantomCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkSimpleShapePhantom::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 101);
    if (abCreated && pInfo) {
        hkSimpleShapePhantomCinfo *pcinfo = static_cast<hkSimpleShapePhantomCinfo *>(pInfo);
        pcinfo->~hkSimpleShapePhantomCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkSimpleShapePhantom::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 157);
    bhkShapePhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}
