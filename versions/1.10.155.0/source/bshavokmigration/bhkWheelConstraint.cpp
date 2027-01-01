#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkwheelconstraint.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/data/wheel/hkpwheelconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/wheel/hkpwheelconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkWheelConstraint.cpp"

NiImplementRTTI(bhkWheelConstraint, bhkConstraint);

void hkWheelConstraintCinfo::LoadBinary(NiStream &arStream) {
    hkConstraintCinfo::LoadBinary(arStream);
    hkpWheelConstraintData *pd = static_cast<hkpWheelConstraintData *>(pData);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_suspensionBase.m_transformA);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_suspensionBase.m_transformB);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_steeringBase.m_rotationA);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_steeringBase.m_rotationB);
    NiStreamLoadBinary(arStream.Istr(), pd->m_initialAxleInB);
    NiStreamLoadBinary(arStream.Istr(), pd->m_initialSteeringAxisInB);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_lin0Limit.m_min);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_lin0Limit.m_max);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_lin0Soft.m_tau);
    NiStreamLoadBinary(arStream.Istr(), pd->m_atoms.m_lin0Soft.m_damping);
}

void hkWheelConstraintCinfo::SaveBinary(NiStream &arStream) {
    hkConstraintCinfo::SaveBinary(arStream);
    hkpWheelConstraintData *pd = static_cast<hkpWheelConstraintData *>(pData);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_suspensionBase.m_transformA);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_suspensionBase.m_transformB);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_steeringBase.m_rotationA);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_steeringBase.m_rotationB);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_initialAxleInB);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_initialSteeringAxisInB);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_lin0Limit.m_min);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_lin0Limit.m_max);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_lin0Soft.m_tau);
    NiStreamSaveBinary(arStream.Ostr(), pd->m_atoms.m_lin0Soft.m_damping);
}

unsigned int hkWheelConstraintCinfo::CreateData() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 102);
    if (!pData)
        pData = new hkpWheelConstraintData;
    return 400;
}

void hkWheelConstraintCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkWheelConstraint::~bhkWheelConstraint() {
    Kill();
    --iCount;
}

NiObject *bhkWheelConstraint::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 149);
    return new bhkWheelConstraint;
}

namespace CreateNS_bhkWheelConstraint {

NiObject *Create() {
    return bhkWheelConstraint::CreateObject();
}

}  // namespace CreateNS_bhkWheelConstraint

NiObject *bhkWheelConstraint::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 161);
    bhkWheelConstraint *pobj = new bhkWheelConstraint;
    CloneCritLock();
    CopyMembers(pobj, arCloneData);
    CloneCritUnlock();
    return pobj;
}

hkSerializableCinfo &bhkWheelConstraint::CreateCinfo(bool &arCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 188);
    arCreated = pInfo == 0;
    if (arCreated) {
        void *pscrapMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(hkWheelConstraintCinfo), 16);
        pInfo = new (pscrapMem) hkWheelConstraintCinfo;
        if (phkObject)
            CopyCinfo(static_cast<hkWheelConstraintCinfo &>(*pInfo));
    }
    return *pInfo;
}

void bhkWheelConstraint::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 209);
    if (abCreated && pInfo) {
        hkWheelConstraintCinfo *pcinfo = static_cast<hkWheelConstraintCinfo *>(pInfo);
        pcinfo->~hkWheelConstraintCinfo();
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}
