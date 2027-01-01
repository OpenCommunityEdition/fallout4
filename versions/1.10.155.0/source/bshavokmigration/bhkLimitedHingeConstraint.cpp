#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhklimitedhingeconstraint.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkLimitedHingeConstraint.cpp"

NiImplementRTTI(bhkLimitedHingeConstraint, bhkConstraint);

void hkLimitedHingeConstraintCinfo::ApplyScale(float afScale, hkpConstraintData *apInfo) {
    if (apInfo && afScale != 1.0f) {
        hkpLimitedHingeConstraintData *pdata = static_cast<hkpLimitedHingeConstraintData *>(apInfo);
        hkSimdFloat32 scale(afScale);
        pdata->m_atoms.m_transforms.m_transformA.getTranslation().mul4(scale);
        pdata->m_atoms.m_transforms.m_transformB.getTranslation().mul4(scale);
    }
}

unsigned int hkLimitedHingeConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 179);
    if (!pData)
        pData = new hkpLimitedHingeConstraintData;
    return 304;
}

bhkLimitedHingeConstraint::~bhkLimitedHingeConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkLimitedHingeConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 252);
    return new bhkLimitedHingeConstraint;
}

namespace CreateNS_bhkLimitedHingeConstraint {

NiObject *Create() {
    return bhkLimitedHingeConstraint::CreateObject();
}

}  // namespace CreateNS_bhkLimitedHingeConstraint

hkSerializableCinfo &bhkLimitedHingeConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 309);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkLimitedHingeConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkLimitedHingeConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkLimitedHingeConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkLimitedHingeConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 330);
    if (abCreated && pInfo) {
        hkLimitedHingeConstraintCinfo *pcinfo = static_cast<hkLimitedHingeConstraintCinfo *>(pInfo);
        pcinfo->~hkLimitedHingeConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkLimitedHingeConstraint::SetEntityB(hkpEntity *apEntity) {
    bhkConstraint::SetEntityB(apEntity);
}
