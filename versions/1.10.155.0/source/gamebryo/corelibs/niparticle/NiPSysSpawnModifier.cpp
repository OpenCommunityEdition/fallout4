#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysSpawnModifier::NiPSysSpawnModifier() : m_usNumSpawnGenerations(1), m_fPercentageSpawned(1.0f), m_usMinNumToSpawn(1),
                                         m_usMaxNumToSpawn(1), m_fSpawnSpeedChaos(0.0f), m_fSpawnDirChaos(0.0f), m_fLifeSpan(0.0f),
                                         m_fLifeSpanVar(0.0f) {}

bool NiPSysSpawnModifier::Update(float afValue, NiPSysData *apPSysData, NiPoint3 *apPoint3, NiPoint3 *apPoint32, NiColorA *apColorA) {
    return true;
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

void NiPSysSpawnModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysSpawnModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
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
