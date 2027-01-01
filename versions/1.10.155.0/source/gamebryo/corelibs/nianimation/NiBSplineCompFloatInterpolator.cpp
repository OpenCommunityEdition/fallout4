#include "gamebryo/corelibs/nianimation/nibsplinecompfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplinefloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET *__formal, float &fValue) {
    if (m_fLastTime == fTime) {
        fValue = m_fFloatValue;
        return true;
    }
    if (m_kFloatCPHandle != 65535)
        m_spData->GetCompactedValueDegree3((fTime - m_fStartTime) / (m_fEndTime - m_fStartTime), &m_fFloatValue, 1, m_spBasisData,
            m_kFloatCPHandle, m_afCompScalars[0], m_afCompScalars[1]);
    fValue = m_fFloatValue;
    m_fLastTime = fTime;
    return true;
}

bool NiBSplineCompFloatInterpolator::UsesCompressedControlPoints() const {
    return true;
}

namespace CreateNS_NiBSplineCompFloatInterpolator {

NiObject * Create() {
    return NiBSplineCompFloatInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompFloatInterpolator

void NiBSplineCompFloatInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineFloatInterpolator::LinkObject(kStream);
}

bool NiBSplineCompFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineFloatInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}
