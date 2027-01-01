#include "gamebryo/corelibs/nicollision/nibox.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiBox::GetPoint(NiPoint3 &result, float fP0, float fP1, float fP2) const {
    result = m_kCenter;
    result += operator*(fP0, m_akAxis[0]);
    result += operator*(fP1, m_akAxis[1]);
    result += operator*(fP2, m_akAxis[2]);
}

bool NiBox::operator!=(const NiBox &kBox) const {
    return !(*this == kBox);
}

void NiBox::LoadBinary(NiStream &stream) {
    m_kCenter.LoadBinary(stream);
    NiPoint3 *pPoint3 = &m_akAxis[0];
    for (int i = 0; i < 3; ++i) {
        pPoint3->LoadBinary(stream);
        pPoint3 += 1;
    }
    NiBinaryStream *sub = &stream.Istr();
    sub->Read(m_afExtent, 12);
}

void NiBox::SaveBinary(NiStream &stream) {
    m_kCenter.SaveBinary(stream);
    NiPoint3 *point = &m_akAxis[0];
    unsigned __int64 written = 3;
    do {
        point->SaveBinary(stream);
        ++point;
        --written;
    } while (written);
    NiStreamSaveBinary(stream, m_afExtent, 3);
}
