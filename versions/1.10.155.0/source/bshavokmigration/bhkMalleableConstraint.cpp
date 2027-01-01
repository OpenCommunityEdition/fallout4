#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkmalleableconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/malleable/hkpmalleableconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/malleable/hkpmalleableconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkMalleableConstraint.cpp"

NiImplementRTTI(bhkMalleableConstraint, bhkConstraint);

void ahkpMalleableConstraintData::SetChild(hkpConstraintData *apData) {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 24);
    if (apData)
        apData->addReference();
    if (m_constraintData)
        m_constraintData->removeReference();
    m_constraintData = apData;
}

void hkMalleableConstraintCinfo::SetStrength(float afStrength) {
    hkpMalleableConstraintData *pdata = static_cast<hkpMalleableConstraintData *>(pData);
    if (pdata)
        pdata->setStrength(afStrength);
}

float hkMalleableConstraintCinfo::GetStrength() {
    if (pData)
        return static_cast<hkpMalleableConstraintData *>(pData)->m_strength;
    return 0.0f;
}

void hkMalleableConstraintCinfo::SetWrappedConstraintData(hkpConstraintData *apData) {
    if (pData)
        static_cast<ahkpMalleableConstraintData *>(pData)->SetChild(apData);
}

bhkMalleableConstraint::~bhkMalleableConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkMalleableConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 241);
    return new bhkMalleableConstraint;
}

namespace CreateNS_bhkMalleableConstraint {

NiObject *Create() {
    return bhkMalleableConstraint::CreateObject();
}

}  // namespace CreateNS_bhkMalleableConstraint

NiObject *bhkMalleableConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 253);
    bhkMalleableConstraint *pobj = new bhkMalleableConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkMalleableConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 280);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkMalleableConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkMalleableConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkMalleableConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkMalleableConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 301);
    if (abCreated && pInfo) {
        hkMalleableConstraintCinfo *pcinfo = static_cast<hkMalleableConstraintCinfo *>(pInfo);
        pcinfo->~hkMalleableConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkMalleableConstraint::LoadBinary(NiStream &arStream) {
    bhkConstraint::LoadBinary(arStream);
}

void bhkMalleableConstraint::LinkObject(NiStream &arStream) {
    bool bResult;
    CreateCinfo(bResult);
    bhkConstraint::LinkObject(arStream);
    arStream.GetNumberOfLinkIDs();
    arStream.GetObjectFromLinkID();
    arStream.GetObjectFromLinkID();
}
