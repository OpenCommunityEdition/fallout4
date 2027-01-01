#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkprismaticconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkPrismaticConstraint.cpp"

NiImplementRTTI(bhkPrismaticConstraint, bhkConstraint);

unsigned int hkPrismaticConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 127);
    if (!pData)
        pData = new hkpPrismaticConstraintData;
    return 288;
}

void hkPrismaticConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkPrismaticConstraint::~bhkPrismaticConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkPrismaticConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 173);
    return new bhkPrismaticConstraint;
}

namespace CreateNS_bhkPrismaticConstraint {

NiObject *Create() {
    return bhkPrismaticConstraint::CreateObject();
}

}  // namespace CreateNS_bhkPrismaticConstraint

NiObject *bhkPrismaticConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 185);
    bhkPrismaticConstraint *pobj = new bhkPrismaticConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkPrismaticConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 212);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkPrismaticConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkPrismaticConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkPrismaticConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkPrismaticConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 233);
    if (abCreated && pInfo) {
        hkPrismaticConstraintCinfo *pcinfo = static_cast<hkPrismaticConstraintCinfo *>(pInfo);
        pcinfo->~hkPrismaticConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
