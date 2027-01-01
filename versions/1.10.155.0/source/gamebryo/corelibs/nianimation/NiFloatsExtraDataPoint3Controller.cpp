#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendpoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatsextradatapoint3controller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiFloatsExtraDataPoint3Controller::NiFloatsExtraDataPoint3Controller(const BSFixedString &kFloatsExtraDataName,
    int iFloatsExtraDataIndex) : NiExtraDataController(kFloatsExtraDataName), m_iFloatsExtraDataIndex(iFloatsExtraDataIndex) {
}

NiFloatsExtraDataPoint3Controller::NiFloatsExtraDataPoint3Controller() : m_iFloatsExtraDataIndex(-1) {
}

NiFloatsExtraDataPoint3Controller::~NiFloatsExtraDataPoint3Controller() {
}

NiBlendInterpolator *NiFloatsExtraDataPoint3Controller::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
                                                                                bool bAccumulateAnimations, float fWeightThreshold,
                                                                                unsigned char ucArraySize) const {
    return new NiBlendPoint3Interpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiFloatsExtraDataPoint3Controller::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsPoint3ValueSupported();
}

void NiFloatsExtraDataPoint3Controller::CopyMembers(NiFloatsExtraDataPoint3Controller *pkDest, NiCloningProcess &kCloning) {
    NiExtraDataController::CopyMembers(pkDest, kCloning);
    pkDest->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
}

namespace CreateNS_NiFloatsExtraDataPoint3Controller {

NiObject *Create() {
    return NiFloatsExtraDataPoint3Controller::CreateObject();
}

}  // namespace CreateNS_NiFloatsExtraDataPoint3Controller

void NiFloatsExtraDataPoint3Controller::LoadBinary(NiStream &kStream) {
    NiExtraDataController::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_iFloatsExtraDataIndex, 4);
}

void NiFloatsExtraDataPoint3Controller::LinkObject(NiStream &kStream) {
    NiExtraDataController::LinkObject(kStream);
}

bool NiFloatsExtraDataPoint3Controller::RegisterStreamables(NiStream &kStream) {
    return NiExtraDataController::RegisterStreamables(kStream);
}

void NiFloatsExtraDataPoint3Controller::SaveBinary(NiStream &kStream) {
    NiExtraDataController::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_iFloatsExtraDataIndex, 4);
}
