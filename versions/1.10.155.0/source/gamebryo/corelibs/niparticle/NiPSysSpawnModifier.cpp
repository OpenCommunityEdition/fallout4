#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysSpawnModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysSpawnModifier::NiPSysSpawnModifier(const char *pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
    unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos, float fLifeSpan,
    float fLifeSpanVar) : NiPSysModifier(BSFixedString(pcName), 1000), m_usNumSpawnGenerations(usNumSpawnGenerations),
    m_fPercentageSpawned(fPercentageSpawned), m_usMinNumToSpawn(usMinNumToSpawn), m_usMaxNumToSpawn(usMaxNumToSpawn),
    m_fSpawnSpeedChaos(fSpawnSpeedChaos), m_fSpawnDirChaos(fSpawnDirChaos), m_fLifeSpan(fLifeSpan), m_fLifeSpanVar(fLifeSpanVar) {
}

NiPSysSpawnModifier::NiPSysSpawnModifier() : m_usNumSpawnGenerations(1), m_fPercentageSpawned(1.0f), m_usMinNumToSpawn(1),
                                         m_usMaxNumToSpawn(1), m_fSpawnSpeedChaos(0.0f), m_fSpawnDirChaos(0.0f), m_fLifeSpan(0.0f),
                                         m_fLifeSpanVar(0.0f) {}

bool NiPSysSpawnModifier::Update(float afValue, NiPSysData *apPSysData, NiPoint3 *apPoint3, NiPoint3 *apPoint32, NiColorA *apColorA) {
    return true;
}

NiObject *NiPSysSpawnModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 249);
    NiPSysSpawnModifier *pkObject = new NiPSysSpawnModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->m_usNumSpawnGenerations = m_usNumSpawnGenerations;
    pkObject->m_fPercentageSpawned = m_fPercentageSpawned;
    pkObject->m_usMinNumToSpawn = m_usMinNumToSpawn;
    pkObject->m_usMaxNumToSpawn = m_usMaxNumToSpawn;
    pkObject->m_fSpawnSpeedChaos = m_fSpawnSpeedChaos;
    pkObject->m_fSpawnDirChaos = m_fSpawnDirChaos;
    pkObject->m_fLifeSpan = m_fLifeSpan;
    pkObject->m_fLifeSpanVar = m_fLifeSpanVar;
    return pkObject;
}

void NiPSysSpawnModifier::CopyMembers(NiPSysSpawnModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_usNumSpawnGenerations = m_usNumSpawnGenerations;
    pkDest->m_fPercentageSpawned = m_fPercentageSpawned;
    pkDest->m_usMinNumToSpawn = m_usMinNumToSpawn;
    pkDest->m_usMaxNumToSpawn = m_usMaxNumToSpawn;
    pkDest->m_fSpawnSpeedChaos = m_fSpawnSpeedChaos;
    pkDest->m_fSpawnDirChaos = m_fSpawnDirChaos;
    pkDest->m_fLifeSpan = m_fLifeSpan;
    pkDest->m_fLifeSpanVar = m_fLifeSpanVar;
}

namespace CreateNS_NiPSysSpawnModifier {

NiObject *Create() {
    return NiPSysSpawnModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysSpawnModifier

NiObject *NiPSysSpawnModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysSpawnModifier;
}

void NiPSysSpawnModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_usNumSpawnGenerations);
    NiStreamLoadBinary(kStream, m_fPercentageSpawned);
    NiStreamLoadBinary(kStream, m_usMinNumToSpawn);
    NiStreamLoadBinary(kStream, m_usMaxNumToSpawn);
    NiStreamLoadBinary(kStream, m_fSpawnSpeedChaos);
    NiStreamLoadBinary(kStream, m_fSpawnDirChaos);
    NiStreamLoadBinary(kStream, m_fLifeSpan);
    NiStreamLoadBinary(kStream, m_fLifeSpanVar);
}

void NiPSysSpawnModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysSpawnModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysSpawnModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_usNumSpawnGenerations);
    NiStreamSaveBinary(kStream, m_fPercentageSpawned);
    NiStreamSaveBinary(kStream, m_usMinNumToSpawn);
    NiStreamSaveBinary(kStream, m_usMaxNumToSpawn);
    NiStreamSaveBinary(kStream, m_fSpawnSpeedChaos);
    NiStreamSaveBinary(kStream, m_fSpawnDirChaos);
    NiStreamSaveBinary(kStream, m_fLifeSpan);
    NiStreamSaveBinary(kStream, m_fLifeSpanVar);
}

bool NiPSysSpawnModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject)
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_usNumSpawnGenerations == m_usNumSpawnGenerations
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_fPercentageSpawned == m_fPercentageSpawned
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_usMinNumToSpawn == m_usMinNumToSpawn
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_usMaxNumToSpawn == m_usMaxNumToSpawn
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_fSpawnSpeedChaos == m_fSpawnSpeedChaos
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_fSpawnDirChaos == m_fSpawnDirChaos
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_fLifeSpan == m_fLifeSpan
        && static_cast<NiPSysSpawnModifier *>(pkObject)->m_fLifeSpanVar == m_fLifeSpanVar;
}
