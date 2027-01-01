#include <string.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"

NiParticleInfo::NiParticleInfo() : m_kVelocity(NiPoint3::ZERO) {
    memset(&m_fAge, 0, 16);
}

bool NiParticleInfo::IsEqual(const NiParticleInfo &kData) {
    return m_kVelocity == kData.m_kVelocity && m_fAge == kData.m_fAge && m_fLifeSpan == kData.m_fLifeSpan
        && m_fLastUpdate == kData.m_fLastUpdate && m_usGeneration == kData.m_usGeneration && m_usCode == kData.m_usCode;
}
