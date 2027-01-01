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

bool NiBound::TestIntersect(float fTime, const NiBound &kB0, const NiPoint3 &kV0, const NiBound &kB1, const NiPoint3 &kV1) {
    NiPoint3 kDeltaC(kV1.x - kV0.x, kV1.y - kV0.y, kV1.z - kV0.z);
    float fRadiusSumSqr = kDeltaC.SqrLength();
    NiPoint3 kDeltaV(kB1.m_kCenter.x - kB0.m_kCenter.x, kB1.m_kCenter.y - kB0.m_kCenter.y, kB1.m_kCenter.z - kB0.m_kCenter.z);
    float fRadiusSum = kDeltaV.SqrLength();
    float fC = kB0.m_fRadius + kB1.m_fRadius;
    float fA = fC * fC;
    if (fRadiusSumSqr > 0.0f) {
        float fB = kDeltaV.Dot(kDeltaC);
        if (fB <= 0.0f) {
            if (-fTime * fRadiusSumSqr <= fB)
                return fRadiusSumSqr * fRadiusSum - fB * fB <= fRadiusSumSqr * fA;
            return fTime * (fTime * fRadiusSumSqr + 2.0f * fB) + fRadiusSum <= fA;
        }
    }
    return fRadiusSum <= fA;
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
