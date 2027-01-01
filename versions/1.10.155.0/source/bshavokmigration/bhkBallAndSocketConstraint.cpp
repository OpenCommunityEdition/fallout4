#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkballandsocketconstraint.h"
#include "bshavokmigration/bhkconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"
#include "havok/source/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkBallAndSocketConstraint.cpp"

NiImplementRTTI(bhkBallAndSocketConstraint, bhkConstraint);

void hkBallAndSocketConstraintCinfo::ApplyScale(float afScale, hkpConstraintData *apInfo) {
    if (apInfo && afScale != 1.0f) {
        hkpBallAndSocketConstraintData *pdata = static_cast<hkpBallAndSocketConstraintData *>(apInfo);
        hkSimdFloat32 scale(afScale);
        pdata->m_atoms.m_pivots.m_translationA.mul4(scale);
        pdata->m_atoms.m_pivots.m_translationB.mul4(scale);
    }
}

void hkBallAndSocketConstraintCinfo::LoadBinary(NiStream &arStream) {
    hkConstraintCinfo::LoadBinary(arStream);
    hkpBallAndSocketConstraintData *pd = static_cast<hkpBallAndSocketConstraintData *>(pData);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_pivots.m_translationA);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_pivots.m_translationB);
}

void hkBallAndSocketConstraintCinfo::SaveBinary(NiStream &arStream) {
    hkConstraintCinfo::SaveBinary(arStream);
    hkpBallAndSocketConstraintData *pd = static_cast<hkpBallAndSocketConstraintData *>(pData);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_pivots.m_translationA);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_pivots.m_translationB);
}

unsigned int hkBallAndSocketConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 89);
    if (!pData)
        pData = new hkpBallAndSocketConstraintData;
    return 112;
}

void hkBallAndSocketConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkBallAndSocketConstraint::~bhkBallAndSocketConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkBallAndSocketConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 135);
    return new bhkBallAndSocketConstraint;
}

namespace CreateNS_bhkBallAndSocketConstraint {

NiObject *Create() {
    return bhkBallAndSocketConstraint::CreateObject();
}

}  // namespace CreateNS_bhkBallAndSocketConstraint

NiObject *bhkBallAndSocketConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 147);
    bhkBallAndSocketConstraint *pobj = new bhkBallAndSocketConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

void bhkBallAndSocketConstraint::LoadBinary(NiStream &arStream) {
    bhkConstraint::LoadBinary(arStream);
}

hkSerializableCinfo &bhkBallAndSocketConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 184);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkBallAndSocketConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkBallAndSocketConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkBallAndSocketConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkBallAndSocketConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 206);
    if (abCreated && pInfo) {
        hkBallAndSocketConstraintCinfo *pcinfo = static_cast<hkBallAndSocketConstraintCinfo *>(pInfo);
        pcinfo->~hkBallAndSocketConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
