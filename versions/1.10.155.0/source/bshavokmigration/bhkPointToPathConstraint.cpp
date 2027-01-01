#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkpointtopathconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkPointToPathConstraint.cpp"

NiImplementRTTI(bhkPointToPathConstraint, bhkConstraint);

void hkPointToPathConstraintCinfo::LoadBinary(NiStream &arStream) {
    hkConstraintCinfo::LoadBinary(arStream);
    hkpPointToPathConstraintData *pd = static_cast<hkpPointToPathConstraintData *>(pData);
    NiStreamLoadBinary(arStream.Istr(), pd->m_maxFrictionForce);
    NiStreamLoadBinary(arStream.Istr(), pd->m_angularConstrainedDOF);
    NiStreamLoadBinary(arStream.Istr(), pd->m_transform_OS_KS[0]);
    NiStreamLoadBinary(arStream.Istr(), pd->m_transform_OS_KS[1]);
}

unsigned int hkPointToPathConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 91);
    if (!pData)
        pData = new hkpPointToPathConstraintData;
    return 208;
}

void hkPointToPathConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkPointToPathConstraint::~bhkPointToPathConstraint() {
    Kill();
    --iCount;
}

void bhkPointToPathConstraint::CopyCinfo(hkPointToPathConstraintCinfo &arInfo) {
    bhkConstraint::CopyCinfo(arInfo);
}

NiObject *bhkPointToPathConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 147);
    return new bhkPointToPathConstraint;
}

NiObject *bhkPointToPathConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 158);
    bhkPointToPathConstraint *pobj = new bhkPointToPathConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkPointToPathConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 185);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkPointToPathConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkPointToPathConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkPointToPathConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkPointToPathConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 206);
    if (abCreated && pInfo) {
        hkPointToPathConstraintCinfo *pcinfo = static_cast<hkPointToPathConstraintCinfo *>(pInfo);
        pcinfo->~hkPointToPathConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
