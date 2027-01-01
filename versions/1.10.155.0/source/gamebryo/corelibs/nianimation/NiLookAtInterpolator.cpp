#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiLookAtInterpolator::IsTransformValueSupported() const {
    return true;
}

void NiLookAtInterpolator::Collapse() {
    for (unsigned int i = 0; i < 3; ++i) {
        if (m_aspInterpolators[i])
            m_aspInterpolators[i]->Collapse();
    }
}

void NiLookAtInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    for (unsigned int i = 0; i < 3; ++i) {
        if (m_aspInterpolators[i])
            m_aspInterpolators[i]->GuaranteeTimeRange(fStartTime, fEndTime);
    }
}

void NiLookAtInterpolator::SetLookAtName(const BSFixedString &kName) {
    m_kLookAtName = kName;
}

bool NiLookAtInterpolator::ResolveDependencies(NiAVObjectPalette *pkPalette) {
    if (!m_pkLookAt) {
        NiAVObject *pAVObject = pkPalette->GetAVObject(m_kLookAtName);
        if (pAVObject) {
            m_pkLookAt = pAVObject;
            return true;
        }
        return false;
    }
    return true;
}

bool NiLookAtInterpolator::AlwaysUpdate() const {
    return true;
}

namespace CreateNS_NiLookAtInterpolator {

NiObject *Create() {
    return NiLookAtInterpolator::CreateObject();
}

}  // namespace CreateNS_NiLookAtInterpolator

NiObject *NiLookAtInterpolator::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiLookAtInterpolator(0, X, false);
}

void NiLookAtInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}

bool NiLookAtInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiInterpolator::RegisterStreamables(kStream))
        return false;
    for (unsigned int j = 0; j < 3; ++j) {
        if (m_aspInterpolators[j] && !m_aspInterpolators[j]->RegisterStreamables(kStream))
            return false;
    }
    kStream.RegisterFixedString(m_kLookAtName);
    return true;
}
