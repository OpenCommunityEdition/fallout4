#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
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
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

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

const char *NiFloatsExtraDataPoint3Controller::GetCtlrID() {
    if (m_kCtlrID.QString())
        return m_kCtlrID.QString();
    m_kCtlrID = BSFixedString(0);
    const char *pcExtraDataName = GetExtraDataName().QString();
    if (pcExtraDataName) {
        unsigned __int64 uilength = BSstrlen(pcExtraDataName) + 15;
        char *acString = static_cast<char *>(_NiMalloc(uilength));
        BSsprintf(acString, uilength, "%s[%d]", pcExtraDataName, m_iFloatsExtraDataIndex);
        m_kCtlrID = BSFixedString(acString);
        _NiFree(acString);
    }
    return m_kCtlrID.QString();
}

bool NiFloatsExtraDataPoint3Controller::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsPoint3ValueSupported();
}

NiObject *NiFloatsExtraDataPoint3Controller::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiFloatsExtraDataPoint3Controller *pFloatsExtraDataPoint3Controller = new NiFloatsExtraDataPoint3Controller;
    NiExtraDataController::CopyMembers(pFloatsExtraDataPoint3Controller, kCloning);
    pFloatsExtraDataPoint3Controller->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
    return pFloatsExtraDataPoint3Controller;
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
