#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicapsule.h"
#include "gamebryo/corelibs/nicollision/nicapsulebv.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiCapsuleBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*const_cast<NiCapsuleBV *>(this) == kABV);
}

NiBoundingVolume *NiCapsuleBV::Clone() const {
    return new NiCapsuleBV(*this);
}

void NiCapsuleBV::LoadBinary(NiStream &stream) {
    NiBoundingVolume::LoadBinary(stream);
    m_kCenter.LoadBinary(stream);
    m_kAxis.LoadBinary(stream);
    NiBinaryStream *pBinaryStream = &stream.Istr();
    unsigned __int64 read = pBinaryStream->Read(&m_fExtent, 4);
    NiBinaryStream *pBinaryStream2 = &stream.Istr();
    unsigned __int64 callResult5 = pBinaryStream2->Read(&m_kCapsule.m_fRadius, 4);
    CalculateCapsule();
}

void NiCapsuleBV::SaveBinary(NiStream &stream) {
    NiBoundingVolume::SaveBinary(stream);
    m_kCenter.SaveBinary(stream);
    m_kAxis.SaveBinary(stream);
    NiBinaryStream *stream2 = &stream.Ostr();
    stream2->Write(&m_fExtent, 4);
    NiBinaryStream *stream3 = &stream.Ostr();
    stream3->Write(&m_kCapsule.m_fRadius, 4);
}
