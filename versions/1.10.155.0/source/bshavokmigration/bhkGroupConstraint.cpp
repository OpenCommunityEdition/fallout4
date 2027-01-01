#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkgroupconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"

#undef BS_FILE
#define BS_FILE "bhkGroupConstraint.cpp"

NiImplementRTTI(bhkGroupConstraint, bhkConstraint);

bhkGroupConstraint::bhkGroupConstraint() :
    uiOriginalGroupEntityB(0) {
    ++iCount;
}

bhkGroupConstraint::~bhkGroupConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkGroupConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 69);
    return new bhkGroupConstraint;
}

namespace CreateNS_bhkGroupConstraint {

NiObject *Create() {
    return bhkGroupConstraint::CreateObject();
}

}  // namespace CreateNS_bhkGroupConstraint

NiObject *bhkGroupConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 81);
    bhkGroupConstraint *pobj = new bhkGroupConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkGroupConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 103);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkGroupConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 125);
    if (abCreated && pInfo) {
        hkConstraintCinfo *pcinfo = static_cast<hkConstraintCinfo *>(pInfo);
        pcinfo->~hkConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
