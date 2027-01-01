#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkbreakableconstraint.h"
#include "bshavokmigration/bhkconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/constraint/breakable/hkpbreakableconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/breakable/hkpbreakableconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkBreakableConstraint.cpp"

NiImplementRTTI(bhkBreakableConstraint, bhkConstraint);

void hkBreakableConstraintCinfo::SetThreshold(float afValue) {
    hkpBreakableConstraintData *pdata = static_cast<hkpBreakableConstraintData *>(pData);
    if (pdata)
        pdata->setThreshold(afValue);
}

void hkBreakableConstraintCinfo::SetRemoveWhenBroken(bool abTF) {
    hkpBreakableConstraintData *pdata = static_cast<hkpBreakableConstraintData *>(pData);
    if (pdata)
        pdata->setRemoveWhenBroken(abTF);
}

float hkBreakableConstraintCinfo::GetThreshold() {
    if (pData)
        return static_cast<hkpBreakableConstraintData *>(pData)->m_solverResultLimit;
    return 0.0f;
}

void hkBreakableConstraintCinfo::SetWrappedConstraintData(hkpConstraintData *apData) {
    if (pData)
        static_cast<ahkpBreakableConstraintData *>(pData)->SetChild(apData);
}

bhkBreakableConstraint::~bhkBreakableConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkBreakableConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 237);
    return new bhkBreakableConstraint;
}

namespace CreateNS_bhkBreakableConstraint {

NiObject *Create() {
    return bhkBreakableConstraint::CreateObject();
}

}  // namespace CreateNS_bhkBreakableConstraint

NiObject *bhkBreakableConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 249);
    bhkBreakableConstraint *pobj = new bhkBreakableConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkBreakableConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 276);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkBreakableConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkBreakableConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkBreakableConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkBreakableConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 298);
    if (abCreated && pInfo) {
        hkBreakableConstraintCinfo *pcinfo = static_cast<hkBreakableConstraintCinfo *>(pInfo);
        pcinfo->~hkBreakableConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkBreakableConstraint::LoadBinary(NiStream &arStream) {
    bhkConstraint::LoadBinary(arStream);
}

void bhkBreakableConstraint::LinkObject(NiStream &arStream) {
    bool bResult;
    CreateCinfo(bResult);
    bhkConstraint::LinkObject(arStream);
    arStream.GetNumberOfLinkIDs();
    arStream.GetObjectFromLinkID();
    arStream.GetObjectFromLinkID();
}
