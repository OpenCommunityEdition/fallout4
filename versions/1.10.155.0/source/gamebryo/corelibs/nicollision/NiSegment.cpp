#include "gamebryo/corelibs/nicollision/nisegment.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiPoint3 NiSegment::GetPoint(float fS) const {
    return NiPoint3(fS * m_kDirection.x + m_kOrigin.x, fS * m_kDirection.y + m_kOrigin.y, fS * m_kDirection.z + m_kOrigin.z);
}

bool NiSegment::operator==(const NiSegment &kSegment) const {
    if (m_kOrigin == kSegment.m_kOrigin && m_kDirection.x == kSegment.m_kDirection.x && m_kDirection.y == kSegment.m_kDirection.y
        && m_kDirection.z == kSegment.m_kDirection.z)
        return true;
    return false;
}

void NiSegment::LoadBinary(NiStream &kStream) {
    m_kOrigin.LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
}

void NiSegment::SaveBinary(NiStream &kStream) {
    m_kOrigin.SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}
