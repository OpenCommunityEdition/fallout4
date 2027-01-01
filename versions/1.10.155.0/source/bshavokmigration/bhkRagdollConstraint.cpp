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
#include "havok/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkRagdollConstraint.cpp"

NiImplementRTTI(bhkRagdollConstraint, bhkConstraint);

void hkRagdollConstraintCinfo::SetInWorldSpace(hkpRigidBody *apBodyA, hkpRigidBody *apBodyB, const hkVector4f &arPivot, const hkVector4f &arTwistAxisW, const hkVector4f &arPlaneAxisW) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->setInWorldSpace(apBodyA->getTransform(), apBodyB->getTransform(), arPivot, arTwistAxisW, arPlaneAxisW);
}

void hkRagdollConstraintCinfo::SetInBodySpace(hkVector4f &arPivotInA, hkVector4f &arPivotInB, hkVector4f &arPlaneInA,
                                              hkVector4f &arPlaneInB, hkVector4f &arTwistInA, hkVector4f &arTwistInB) {
    if (pData)
        static_cast<hkpRagdollConstraintData *>(pData)->setInBodySpace(arPivotInA, arPivotInB, arPlaneInA, arPlaneInB, arTwistInA,
            arTwistInB);
}

void hkRagdollConstraintCinfo::SetConeMinAngle(float afVal) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->setConeAngularLimit(afVal);
}

void hkRagdollConstraintCinfo::SetPlaneMinAngle(float afVal) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->setPlaneMinAngularLimit(afVal);
}

void hkRagdollConstraintCinfo::SetPlaneMaxAngle(float afVal) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->setPlaneMaxAngularLimit(afVal);
}

void hkRagdollConstraintCinfo::SetTwistMinAngle(float afVal) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->setTwistMinAngularLimit(afVal);
}

void hkRagdollConstraintCinfo::SetTwistMaxAngle(float afVal) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->setTwistMaxAngularLimit(afVal);
}

void hkRagdollConstraintCinfo::SetMaxFrictionTorque(float afVal) {
    if (pData)
        static_cast<hkpRagdollConstraintData *>(pData)->setMaxFrictionTorque(afVal);
}

void hkRagdollConstraintCinfo::SetPivotInB(hkVector4f &arPivot) {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    if (pdata)
        pdata->m_atoms.m_transforms.m_transformB.getTranslation() = arPivot;
}

const hkVector4f &hkRagdollConstraintCinfo::GetPivotInB() {
    hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(pData);
    return pdata ? pdata->m_atoms.m_transforms.m_transformB.getTranslation() : hkVector4f::getZero();
}

void hkRagdollConstraintCinfo::ApplyScale(float afScale, hkpConstraintData *apInfo) {
    if (apInfo && afScale != 1.0f) {
        hkpRagdollConstraintData *pdata = static_cast<hkpRagdollConstraintData *>(apInfo);
        hkSimdFloat32 scale(afScale);
        pdata->m_atoms.m_transforms.m_transformA.getTranslation().mul4(scale);
        pdata->m_atoms.m_transforms.m_transformB.getTranslation().mul4(scale);
    }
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
