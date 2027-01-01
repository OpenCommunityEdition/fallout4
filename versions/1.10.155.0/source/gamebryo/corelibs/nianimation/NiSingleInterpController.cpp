#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiSingleInterpController::NiSingleInterpController() {
    m_spInterpolator = 0;
}

unsigned short NiSingleInterpController::GetInterpolatorCount() const {
    return 1;
}

NiInterpolator *NiSingleInterpController::GetInterpolator(unsigned short usIndex) const {
    return m_spInterpolator;
}

const char *NiSingleInterpController::GetInterpolatorID(unsigned short usIndex) {
    return 0;
}

unsigned short NiSingleInterpController::GetInterpolatorIndex(const char *pcID) const {
    return 0;
}

void NiSingleInterpController::LinkObject(NiStream &kStream) {
    NiInterpController::LinkObject(kStream);
}

bool NiSingleInterpController::RegisterStreamables(NiStream &kStream) {
    bool updated = NiInterpController::RegisterStreamables(kStream);
    if (!updated)
        return updated;
    NiInterpolator *attached = m_spInterpolator;
    if (attached)
        attached->RegisterStreamables(kStream);
    return true;
}

void NiSingleInterpController::SaveBinary(NiStream &kStream) {
    NiInterpController::SaveBinary(kStream);
    kStream.SaveLinkID(m_spInterpolator);
}

unsigned short NiSingleInterpController::GetInterpolatorIndexFx(const BSFixedString &arName) const {
    if (operator==(m_pkTarget->GetName(), arName))
        return 0;
    return INVALID_INDEX;
}
