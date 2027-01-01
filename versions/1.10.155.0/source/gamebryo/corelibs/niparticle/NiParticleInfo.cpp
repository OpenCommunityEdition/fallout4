#include <string.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"

NiParticleInfo::NiParticleInfo() {
    m_kVelocity.x = NiPoint3::ZERO.x;
    m_kVelocity.y = NiPoint3::ZERO.y;
    m_kVelocity.z = NiPoint3::ZERO.z;
    memset(&m_fAge, 0, 16);
}

bool NiParticleInfo::IsEqual(const NiParticleInfo &kData) {
    return m_kVelocity.x == kData.m_kVelocity.x && m_kVelocity.y == kData.m_kVelocity.y && m_kVelocity.z == kData.m_kVelocity.z
        && m_fAge == kData.m_fAge && m_fLifeSpan == kData.m_fLifeSpan && m_fLastUpdate == kData.m_fLastUpdate
            && m_usGeneration == kData.m_usGeneration && m_usCode == kData.m_usCode;
}
