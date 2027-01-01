#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

#undef BS_FILE
#define BS_FILE "bhkConstraint.cpp"

NiImplementRTTI(bhkConstraint, bhkRefObject);

void hkConstraintCinfo::CloneData(hkpConstraintData *apConstraintData, NiCloningProcess &arCloningProcess) {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 34);
    SetData(apConstraintData);
    apConstraintData->removeReference();
}

void hkConstraintCinfo::LoadBinary(NiStream &arStream) {
    arStream.ReadMultipleLinkIDs();
    CreateData();
    NiStreamLoadBinary(arStream, ePriority);
}

void hkConstraintCinfo::SetData(hkpConstraintData *apData) {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 83);
    if (pData) {
        pData->m_userData = 0;
        pData->removeReference();
    }
    if (apData) {
        apData->addReference();
        apData->m_userData = 0;
    }
    pData = apData;
}

void ahkpConstraintInstance::setEntityA(hkpEntity *apEntity) {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 218);
    if (apEntity)
        apEntity->addReference();
    if (m_entities[0])
        m_entities[0]->removeReference();
    m_entities[0] = apEntity;
}

void ahkpConstraintInstance::setEntityB(hkpEntity *apEntity) {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, BS_FILE, 235);
    if (apEntity)
        apEntity->addReference();
    if (m_entities[1])
        m_entities[1]->removeReference();
    m_entities[1] = apEntity;
}

bhkConstraint::~bhkConstraint() {
    Kill();
    --iCount;
}

void bhkConstraint::LoadBinary(NiStream &arStream) {
    bhkSerializable::LoadBinary(arStream);
}

void bhkConstraint::SetEntityA(hkpEntity *apEntity) {
    if (phkObject)
        static_cast<ahkpConstraintInstance *>(phkObject)->setEntityA(apEntity);
}

void bhkConstraint::SetEntityB(hkpEntity *apEntity) {
    if (phkObject)
        static_cast<ahkpConstraintInstance *>(phkObject)->setEntityB(apEntity);
}

hkpWorld *bhkConstraint::GethkWorldRw() const {
    return const_cast<hkpWorld *>(GethkWorld());
}
