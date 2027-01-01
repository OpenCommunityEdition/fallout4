#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkhingeconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/data/hinge/hkphingeconstraintdata.h"
#include "havok/source/physics/constraint/data/hinge/hkphingeconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkHingeConstraint.cpp"

NiImplementRTTI(bhkHingeConstraint, bhkConstraint);

void hkHingeConstraintCinfo::ApplyScale(float afScale, hkpConstraintData *apInfo) {
    if (apInfo && afScale != 1.0f) {
        hkpHingeConstraintData *pdata = static_cast<hkpHingeConstraintData *>(apInfo);
        hkSimdFloat32 scale(afScale);
        pdata->m_atoms.m_transforms.m_transformA.getTranslation().mul4(scale);
        pdata->m_atoms.m_transforms.m_transformB.getTranslation().mul4(scale);
    }
}

void hkHingeConstraintCinfo::SaveBinary(NiStream &arStream) {
    hkConstraintCinfo::SaveBinary(arStream);
    hkpHingeConstraintData *pd = static_cast<hkpHingeConstraintData *>(pData);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_transforms.m_transformA);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_transforms.m_transformB);
}

unsigned int hkHingeConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 115);
    if (!pData)
        pData = new hkpHingeConstraintData;
    return 224;
}

bhkHingeConstraint::~bhkHingeConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkHingeConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 182);
    return new bhkHingeConstraint;
}

namespace CreateNS_bhkHingeConstraint {

NiObject *Create() {
    return bhkHingeConstraint::CreateObject();
}

}  // namespace CreateNS_bhkHingeConstraint

NiObject *bhkHingeConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 194);
    bhkHingeConstraint *pobj = new bhkHingeConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkHingeConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 219);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkHingeConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkHingeConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkHingeConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkHingeConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 240);
    if (abCreated && pInfo) {
        hkHingeConstraintCinfo *pcinfo = static_cast<hkHingeConstraintCinfo *>(pInfo);
        pcinfo->~hkHingeConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
