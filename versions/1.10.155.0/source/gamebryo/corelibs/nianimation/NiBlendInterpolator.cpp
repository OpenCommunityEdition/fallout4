#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

unsigned char NiBlendInterpolator::GetHighestWeightedIndex() const {
    if (m_ucInterpCount == 1)
        return m_ucSingleIdx;
    float fHighestWeight = 0.0f;
    unsigned char ucHighIndex = 255;
    for (unsigned char uc = 0; uc < m_ucArraySize; ++uc) {
        if (m_pkInterpArray[uc].m_spInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > fHighestWeight) {
            ucHighIndex = uc;
            fHighestWeight = m_pkInterpArray[uc].m_fNormalizedWeight;
        }
    }
    if (ucHighIndex == 255)
        return 255;
    return ucHighIndex;
}

void NiBlendInterpolator::InterpArrayItem::SaveBinary(NiStream &kStream) {
    kStream.SaveLinkID(m_spInterpolator);
    NiStreamSaveBinary(kStream, m_fWeight);
    NiStreamSaveBinary(kStream, m_fNormalizedWeight);
    NiStreamSaveBinary(kStream, m_cPriority);
    NiStreamSaveBinary(kStream, m_fEaseSpinner);
}

void NiBlendInterpolator::InterpArrayItem::RegisterStreamables(NiStream &kStream) {
    if (m_spInterpolator)
        m_spInterpolator->RegisterStreamables(kStream);
}

void NiBlendInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}
