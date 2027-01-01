#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkragdolllimitsconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"

#undef BS_FILE
#define BS_FILE "bhkRagdollLimitsConstraint.cpp"

NiImplementRTTI(bhkRagdollLimitsConstraint, bhkConstraint);

void hkRagdollLimitsConstraintCinfo::SetInWorldSpace(hkpRigidBody *apBodyA, hkpRigidBody *apBodyB, const hkVector4f &arTwistAxisW, const hkVector4f &arPlaneAxisW) {
    hkpRagdollLimitsData *pdata = static_cast<hkpRagdollLimitsData *>(pData);
    if (pdata)
        pdata->setInWorldSpace(apBodyA->getTransform(), apBodyB->getTransform(), arTwistAxisW, arPlaneAxisW);
}

void hkRagdollLimitsConstraintCinfo::SetInBodySpace(hkVector4f &arPlaneInA, hkVector4f &arPlaneInB, hkVector4f &arTwistInA,
                                                    hkVector4f &arTwistInB) {
    if (pData)
        static_cast<hkpRagdollLimitsData *>(pData)->setInBodySpace(arPlaneInA, arPlaneInB, arTwistInA, arTwistInB);
}

void hkRagdollLimitsConstraintCinfo::SetConeMinAngle(float afVal) {
    hkpRagdollLimitsData *pdata = static_cast<hkpRagdollLimitsData *>(pData);
    if (pdata)
        pdata->setConeAngularLimit(afVal);
}

void hkRagdollLimitsConstraintCinfo::SetPlaneMinAngle(float afVal) {
    hkpRagdollLimitsData *pdata = static_cast<hkpRagdollLimitsData *>(pData);
    if (pdata)
        pdata->setPlaneMinAngularLimit(afVal);
}

void hkRagdollLimitsConstraintCinfo::SetPlaneMaxAngle(float afVal) {
    hkpRagdollLimitsData *pdata = static_cast<hkpRagdollLimitsData *>(pData);
    if (pdata)
        pdata->setPlaneMaxAngularLimit(afVal);
}

void hkRagdollLimitsConstraintCinfo::SetTwistMinAngle(float afVal) {
    hkpRagdollLimitsData *pdata = static_cast<hkpRagdollLimitsData *>(pData);
    if (pdata)
        pdata->setTwistMinAngularLimit(afVal);
}

void hkRagdollLimitsConstraintCinfo::SetTwistMaxAngle(float afVal) {
    hkpRagdollLimitsData *pdata = static_cast<hkpRagdollLimitsData *>(pData);
    if (pdata)
        pdata->setTwistMaxAngularLimit(afVal);
}

unsigned int hkRagdollLimitsConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 154);
    if (!pData)
        pData = new hkpRagdollLimitsData;
    return 240;
}

bhkRagdollLimitsConstraint::~bhkRagdollLimitsConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkRagdollLimitsConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 214);
    return new bhkRagdollLimitsConstraint;
}

namespace CreateNS_bhkRagdollLimitsConstraint {

NiObject *Create() {
    return bhkRagdollLimitsConstraint::CreateObject();
}

}  // namespace CreateNS_bhkRagdollLimitsConstraint

NiObject *bhkRagdollLimitsConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 226);
    bhkRagdollLimitsConstraint *pobj = new bhkRagdollLimitsConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkRagdollLimitsConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 253);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkRagdollLimitsConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkRagdollLimitsConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkRagdollLimitsConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkRagdollLimitsConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 274);
    if (abCreated && pInfo) {
        hkRagdollLimitsConstraintCinfo *pcinfo = static_cast<hkRagdollLimitsConstraintCinfo *>(pInfo);
        pcinfo->~hkRagdollLimitsConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
