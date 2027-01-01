#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiPSysData.cpp"
void _NiFree(void *);

NiPSysData::NiPSysData(unsigned short usMaxNumParticles, bool, bool bHasRotations) : NiParticlesData(usMaxNumParticles),
    m_pkParticleInfo(0), m_pfRotationSpeeds(0), m_usNumAddedParticles(0), m_usAddedParticlesBase(0) {
    if (bHasRotations) {
        m_pfRotationAngles = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(usMaxNumParticles) * 4));
        ourMemset(m_pfRotationAngles, 0, static_cast<unsigned __int64>(usMaxNumParticles) * 4);
        m_pfRotationSpeeds = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(usMaxNumParticles) * 4));
        ourMemset(m_pfRotationSpeeds, 0, static_cast<unsigned __int64>(usMaxNumParticles) * 4);
    }
    m_pkParticleInfo = new NiParticleInfo[usMaxNumParticles];
    m_usActive = 0;
}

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

void NiPSysData::RemoveParticle(unsigned short usParticle) {
    unsigned short usLastParticle = m_usActive - 1;
    NiParticlesData::RemoveParticle(usParticle);
    if (usParticle != usLastParticle) {
        m_pkParticleInfo[usParticle] = m_pkParticleInfo[usLastParticle];
        if (m_pfRotationSpeeds)
            m_pfRotationSpeeds[usParticle] = m_pfRotationSpeeds[usLastParticle];
    }
}

void NiPSysData::ResolveAddedParticles() {
    if (m_usActive < m_usAddedParticlesBase) {
        unsigned short usIndex = m_usActive;
        m_usActive = m_usAddedParticlesBase + m_usNumAddedParticles;
        for (; usIndex < m_usAddedParticlesBase; ++usIndex) {
            if (m_usActive <= m_usAddedParticlesBase)
                break;
            RemoveParticle(usIndex);
        }
        if (usIndex < m_usAddedParticlesBase)
            m_usActive = usIndex;
        for (unsigned int i = m_usAddedParticlesBase; i < m_usActive; ++i)
            pPositions[i] = NiPoint3::ZERO;
    } else {
        m_usActive += m_usNumAddedParticles;
    }
    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = m_usActive;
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

NiObject *NiPSysData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 266);
    NiPSysData *pkObject = new NiPSysData;
    return pkObject;
}

void NiPSysData::LoadBinary(NiStream &kStream) {
    NiParticlesData::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 167968773 && m_pkRotations) {
        m_pfRotationAngles = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(m_usVertices) * 4));
        m_pkRotationAxes = new NiPoint3[m_usVertices];
        for (unsigned short us = 0; us < m_usVertices; ++us)
            m_pkRotations[us].ToAngleAxis(m_pfRotationAngles[us], m_pkRotationAxes[us]);
        ReplaceRotations(0);
    }
    m_pkParticleInfo = new NiParticleInfo[m_usVertices];
    if (kStream.GetFileVersion() >= 0x14000002) {
        bool bHasRotationSpeeds;
        NiStreamLoadBinary(kStream, bHasRotationSpeeds);
        if (bHasRotationSpeeds)
            m_pfRotationSpeeds = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(m_usVertices) * 4));
    } else if (m_pfRotationAngles) {
        m_pfRotationSpeeds = static_cast<float *>(_NiMalloc(static_cast<unsigned __int64>(m_usVertices) * 4));
        ourMemset(m_pfRotationSpeeds, 0, static_cast<unsigned __int64>(m_usVertices) * 4);
    }
}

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
