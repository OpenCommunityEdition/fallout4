#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkhingelimitsconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/source/physics/constraint/data/hingelimits/hkphingelimitsdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkHingeLimitsConstraint.cpp"

NiImplementRTTI(bhkHingeLimitsConstraint, bhkConstraint);

unsigned int hkHingeLimitsConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 76);
    if (!pData)
        pData = new hkpHingeLimitsData;
    return 176;
}

bhkHingeLimitsConstraint::~bhkHingeLimitsConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkHingeLimitsConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 141);
    return new bhkHingeLimitsConstraint;
}

namespace CreateNS_bhkHingeLimitsConstraint {

NiObject *Create() {
    return bhkHingeLimitsConstraint::CreateObject();
}

}  // namespace CreateNS_bhkHingeLimitsConstraint

NiObject *bhkHingeLimitsConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 153);
    bhkHingeLimitsConstraint *pobj = new bhkHingeLimitsConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkHingeLimitsConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 178);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkHingeLimitsConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkHingeLimitsConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkHingeLimitsConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkHingeLimitsConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 199);
    if (abCreated && pInfo) {
        hkHingeLimitsConstraintCinfo *pcinfo = static_cast<hkHingeLimitsConstraintCinfo *>(pInfo);
        pcinfo->~hkHingeLimitsConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkHingeLimitsConstraint::SetEntityB(hkpEntity *apEntity) {
    bhkConstraint::SetEntityB(apEntity);
}
