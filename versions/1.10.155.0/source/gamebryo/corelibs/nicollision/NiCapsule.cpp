#include "gamebryo/corelibs/nicollision/nicapsule.h"
#include "gamebryo/corelibs/nicollision/nisegment.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiCapsule::operator==(const NiCapsule &kCapsule) const {
    if (m_kSegment == kCapsule.m_kSegment && m_fRadius == kCapsule.m_fRadius)
        return true;
    return false;
}

void NiCapsule::LoadBinary(NiStream &kStream) {
    m_kSegment.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fRadius);
}

void NiCapsule::SaveBinary(NiStream &kStream) {
    m_kSegment.SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_fRadius, 4);
}
