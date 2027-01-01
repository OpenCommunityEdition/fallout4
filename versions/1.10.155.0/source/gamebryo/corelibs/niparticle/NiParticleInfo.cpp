#include <string.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticleinfo.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiParticleInfo::NiParticleInfo() : m_kVelocity(NiPoint3::ZERO) {
    memset(&m_fAge, 0, 16);
}

void NiParticleInfo::SaveBinary(NiStream &kStream) {
    m_kVelocity.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fAge);
    NiStreamSaveBinary(kStream, m_fLifeSpan);
    NiStreamSaveBinary(kStream, m_fLastUpdate);
    NiStreamSaveBinary(kStream, m_usGeneration);
    NiStreamSaveBinary(kStream, m_usCode);
}

bool NiParticleInfo::IsEqual(const NiParticleInfo &kData) {
    return m_kVelocity == kData.m_kVelocity && m_fAge == kData.m_fAge && m_fLifeSpan == kData.m_fLifeSpan
        && m_fLastUpdate == kData.m_fLastUpdate && m_usGeneration == kData.m_usGeneration && m_usCode == kData.m_usCode;
}
