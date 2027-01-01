#include "gamebryo/corelibs/nicollision/nisphere.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiSphere::operator==(const NiSphere &kSphere) const {
    if (m_kCenter == kSphere.m_kCenter && m_fRadius == kSphere.m_fRadius)
        return true;
    return false;
}

bool NiSphere::operator!=(const NiSphere &kSphere) const {
    int nEqual = m_kCenter.x == kSphere.m_kCenter.x && m_kCenter.y == kSphere.m_kCenter.y && m_kCenter.z == kSphere.m_kCenter.z
        && m_fRadius == kSphere.m_fRadius;
    return static_cast<unsigned char>(nEqual) == 0;
}

void NiSphere::LoadBinary(NiStream &kStream) {
    m_kCenter.LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fRadius, 4);
}

void NiSphere::SaveBinary(NiStream &kStream) {
    m_kCenter.SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_fRadius, 4);
}
