#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiBound::ComputeMinimalBound(NiTPrimitiveArray<const NiBound *> &kBounds) {
    const NiBound *pkBound = *kBounds.QBase();
    m_kCenter = pkBound->m_kCenter;
    m_iRadiusAsInt = pkBound->m_iRadiusAsInt;
    unsigned int i = 1;
    if (i < kBounds.GetSize()) {
        do {
            const NiBound *rdx = kBounds.GetAt(i);
            Merge(rdx);
            unsigned int n = kBounds.GetSize();
            ++i;
            if (i >= n)
                break;
        } while (true);
    }
}

void NiBound::LoadBinary(NiStream &kStream) {
    m_kCenter.LoadBinary(kStream);
    NiBinaryStream *pBinaryStream = &kStream.Istr();
    pBinaryStream->Read(&m_fRadius, 4);
}

void NiBound::SaveBinary(NiStream &kStream) {
    m_kCenter.SaveBinary(kStream);
    NiBinaryStream *pBinaryStream = &kStream.Ostr();
    pBinaryStream->Write(&m_fRadius, 4);
}
