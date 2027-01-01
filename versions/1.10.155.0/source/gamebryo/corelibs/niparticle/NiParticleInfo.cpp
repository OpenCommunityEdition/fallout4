#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"

NiParticleInfo::NiParticleInfo() : m_kVelocity(NiPoint3::ZERO), m_fAge(0.0f), m_fLifeSpan(0.0f), m_fLastUpdate(0.0f), m_usGeneration(0),
                               m_usCode(0) {}

bool NiParticleInfo::IsEqual(const NiParticleInfo &kData) {
    return m_kVelocity == kData.m_kVelocity && m_fAge == kData.m_fAge && m_fLifeSpan == kData.m_fLifeSpan
        && m_fLastUpdate == kData.m_fLastUpdate && m_usGeneration == kData.m_usGeneration && m_usCode == kData.m_usCode;
}
