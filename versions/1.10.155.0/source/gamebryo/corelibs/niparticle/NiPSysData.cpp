#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void _NiFree(void *);

NiPSysData::NiPSysData() {
    m_pkParticleInfo = 0;
    m_pfRotationSpeeds = 0;
    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = 0;
}

NiPSysData::~NiPSysData() {
    NiParticleInfo *pParticleInfo = m_pkParticleInfo;
    MemoryManager::Instance().Deallocate(pParticleInfo);
    _NiFree(m_pfRotationSpeeds);
}

void NiPSysData::Replace(NiParticleInfo *pkParticleInfo) {
    NiParticleInfo *pParticleInfo = m_pkParticleInfo;
    MemoryManager::Instance().Deallocate(pParticleInfo);
    m_pkParticleInfo = pkParticleInfo;
}

void NiPSysData::ReplaceRotationSpeeds(float *pfRotationSpeeds) {
    _NiFree(m_pfRotationSpeeds);
    m_pfRotationSpeeds = pfRotationSpeeds;
}

NiObject *NiPSysData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext5(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiPSysData *pkObject = new NiPSysData;
    CopyMembers(pkObject, kCloning);
    etMemContextS = tempMemContext5.iOldMemContext;
    return pkObject;
}

namespace CreateNS_NiPSysData {

NiObject *Create() {
    return NiPSysData::CreateObject();
}

}  // namespace CreateNS_NiPSysData

void NiPSysData::LinkObject(NiStream &kStream) {
    NiParticlesData::LinkObject(kStream);
}

bool NiPSysData::RegisterStreamables(NiStream &kStream) {
    return NiParticlesData::RegisterStreamables(kStream);
}

void NiPSysData::SaveBinary(NiStream &kStream) {
    NiParticlesData::SaveBinary(kStream);
    bool bResult = m_pfRotationSpeeds != 0;
    NiStreamSaveBinary(kStream, bResult);
}

bool NiPSysData::IsEqual(NiObject *pkObject) {
    if (!NiParticlesData::IsEqual(pkObject))
        return false;
    if ((m_pfRotationSpeeds && !static_cast<NiPSysData *>(pkObject)->m_pfRotationSpeeds) || (!m_pfRotationSpeeds
        && static_cast<NiPSysData *>(pkObject)->m_pfRotationSpeeds))
        return false;
    for (unsigned short us = 0; us < m_usActive; ++us) {
        if (!m_pkParticleInfo[us].IsEqual(static_cast<NiPSysData *>(pkObject)->m_pkParticleInfo[us]))
            return false;
        if (m_pfRotationSpeeds && m_pfRotationSpeeds[us] != static_cast<NiPSysData *>(pkObject)->m_pfRotationSpeeds[us])
            return false;
    }
    if (m_usNumAddedParticles != static_cast<NiPSysData *>(pkObject)->m_usNumAddedParticles
        || m_usAddedParticlesBase != static_cast<NiPSysData *>(pkObject)->m_usAddedParticlesBase)
        return false;
    return true;
}
