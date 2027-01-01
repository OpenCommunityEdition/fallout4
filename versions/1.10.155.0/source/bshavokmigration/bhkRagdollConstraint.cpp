#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkragdollconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkRagdollConstraint.cpp"

NiImplementRTTI(bhkRagdollConstraint, bhkConstraint);

void hkRagdollConstraintCinfo::SetInBodySpace(hkVector4f &arPivotInA, hkVector4f &arPivotInB, hkVector4f &arPlaneInA,
                                              hkVector4f &arPlaneInB, hkVector4f &arTwistInA, hkVector4f &arTwistInB) {
    if (pData)
        static_cast<hkpRagdollConstraintData *>(pData)->setInBodySpace(arPivotInA, arPivotInB, arPlaneInA, arPlaneInB, arTwistInA,
            arTwistInB);
}

void hkRagdollConstraintCinfo::SetMaxFrictionTorque(float afVal) {
    if (pData)
        static_cast<hkpRagdollConstraintData *>(pData)->setMaxFrictionTorque(afVal);
}

unsigned int hkRagdollConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 279);
    if (!pData)
        pData = new hkpRagdollConstraintData;
    return 416;
}

bhkRagdollConstraint::~bhkRagdollConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkRagdollConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 355);
    return new bhkRagdollConstraint;
}

namespace CreateNS_bhkRagdollConstraint {

NiObject *Create() {
    return bhkRagdollConstraint::CreateObject();
}

}  // namespace CreateNS_bhkRagdollConstraint

NiObject *bhkRagdollConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 367);
    bhkRagdollConstraint *pobj = new bhkRagdollConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkRagdollConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 394);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkRagdollConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkRagdollConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkRagdollConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkRagdollConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 415);
    if (abCreated && pInfo) {
        hkRagdollConstraintCinfo *pcinfo = static_cast<hkRagdollConstraintCinfo *>(pInfo);
        pcinfo->~hkRagdollConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
