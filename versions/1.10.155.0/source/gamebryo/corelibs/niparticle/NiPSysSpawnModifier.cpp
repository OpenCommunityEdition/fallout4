#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"

bool NiPSysSpawnModifier::Update(float __formal, NiPSysData *__formal_, NiPoint3 *__formal__, NiPoint3 *__formal___,
    NiColorA *__formal____) {
    return true;
}

namespace CreateNS_NiPSysSpawnModifier {

NiObject * Create() {
    return NiPSysSpawnModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysSpawnModifier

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
