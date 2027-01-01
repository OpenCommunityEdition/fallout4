#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkfixedconstraint.h"
#include "bshavokmigration/bhkgenericconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkFixedConstraint.cpp"

NiImplementRTTI(bhkFixedConstraint, bhkGenericConstraint);

void hkFixedConstraintCinfo::LoadBinary(NiStream &arStream) {
    hkGenericConstraintCinfo::LoadBinary(arStream);
}

void hkFixedConstraintCinfo::SaveBinary(NiStream &arStream) {
    hkGenericConstraintCinfo::SaveBinary(arStream);
}

unsigned int hkFixedConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 56);
    if (!pData)
        pData = new hkpGenericConstraintData;
    return 144;
}

void hkFixedConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkGenericConstraintCinfo::GetViewerStrings(apStrings);
}

bhkFixedConstraint::~bhkFixedConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkFixedConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 162);
    return new bhkFixedConstraint;
}

namespace CreateNS_bhkFixedConstraint {

NiObject *Create() {
    return bhkFixedConstraint::CreateObject();
}

}  // namespace CreateNS_bhkFixedConstraint

NiObject *bhkFixedConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 174);
    bhkFixedConstraint *pobj = new bhkFixedConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkFixedConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 221);
    if (abCreated && pInfo) {
        hkFixedConstraintCinfo *pcinfo = static_cast<hkFixedConstraintCinfo *>(pInfo);
        pcinfo->~hkFixedConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
