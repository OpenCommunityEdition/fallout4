#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkgenericconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkGenericConstraint.cpp"

NiImplementRTTI(bhkGenericConstraint, bhkConstraint);

void hkGenericConstraintCinfo::LoadBinary(NiStream &arStream) {
    hkConstraintCinfo::LoadBinary(arStream);
}

void hkGenericConstraintCinfo::SaveBinary(NiStream &arStream) {
    hkConstraintCinfo::SaveBinary(arStream);
}

unsigned int hkGenericConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 56);
    if (!pData)
        pData = new hkpGenericConstraintData;
    return 144;
}

void hkGenericConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkGenericConstraint::~bhkGenericConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkGenericConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 102);
    return new bhkGenericConstraint;
}

NiObject *bhkGenericConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 113);
    bhkGenericConstraint *pobj = new bhkGenericConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkGenericConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 138);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkGenericConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkGenericConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkGenericConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkGenericConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 161);
    if (abCreated && pInfo) {
        hkGenericConstraintCinfo *pcinfo = static_cast<hkGenericConstraintCinfo *>(pInfo);
        pcinfo->~hkGenericConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
