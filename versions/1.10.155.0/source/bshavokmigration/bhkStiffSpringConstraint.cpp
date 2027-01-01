#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkstiffspringconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkStiffSpringConstraint.cpp"

NiImplementRTTI(bhkStiffSpringConstraint, bhkConstraint);

void hkStiffSpringConstraintCinfo::SaveBinary(NiStream &arStream) {
    hkConstraintCinfo::SaveBinary(arStream);
    hkpStiffSpringConstraintData *pd = static_cast<hkpStiffSpringConstraintData *>(pData);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_pivots.m_translationA);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_pivots.m_translationB);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_spring.m_length);
}

unsigned int hkStiffSpringConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 87);
    if (!pData)
        pData = new hkpStiffSpringConstraintData;
    return 112;
}

void hkStiffSpringConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkStiffSpringConstraint::~bhkStiffSpringConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkStiffSpringConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 134);
    return new bhkStiffSpringConstraint;
}

namespace CreateNS_bhkStiffSpringConstraint {

NiObject *Create() {
    return bhkStiffSpringConstraint::CreateObject();
}

}  // namespace CreateNS_bhkStiffSpringConstraint

NiObject *bhkStiffSpringConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 146);
    bhkStiffSpringConstraint *pobj = new bhkStiffSpringConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkStiffSpringConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 173);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkStiffSpringConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkStiffSpringConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkStiffSpringConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkStiffSpringConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 194);
    if (abCreated && pInfo) {
        hkStiffSpringConstraintCinfo *pcinfo = static_cast<hkStiffSpringConstraintCinfo *>(pInfo);
        pcinfo->~hkStiffSpringConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
