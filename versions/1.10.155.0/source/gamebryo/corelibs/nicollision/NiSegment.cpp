#include "gamebryo/corelibs/nicollision/nisegment.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiSegment::operator==(const NiSegment &kSegment) const {
    if (m_kOrigin.x == kSegment.m_kOrigin.x && m_kOrigin.y == kSegment.m_kOrigin.y && m_kOrigin.z == kSegment.m_kOrigin.z
        && m_kDirection.x == kSegment.m_kDirection.x && m_kDirection.y == kSegment.m_kDirection.y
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
