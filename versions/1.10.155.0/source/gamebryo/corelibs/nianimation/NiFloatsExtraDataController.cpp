#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatsextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifloatsextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiFloatsExtraDataController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiFloatsExtraDataController::NiFloatsExtraDataController(const BSFixedString &kFloatsExtraDataName,
    int iFloatsExtraDataIndex) : NiExtraDataController(kFloatsExtraDataName), m_iFloatsExtraDataIndex(iFloatsExtraDataIndex), m_kCtlrID(0) {
}

NiFloatsExtraDataController::NiFloatsExtraDataController() : m_iFloatsExtraDataIndex(-1), m_kCtlrID(0) {
}

NiFloatsExtraDataController::~NiFloatsExtraDataController() {}

NiInterpolator *NiFloatsExtraDataController::CreatePoseInterpolator(unsigned short usIndex) {
    return new NiFloatInterpolator(static_cast<NiFloatsExtraData *>(m_spExtraData.getPtr())->GetValue(m_iFloatsExtraDataIndex));
}

NiBlendInterpolator *NiFloatsExtraDataController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
    bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const {
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

const char *NiFloatsExtraDataController::GetCtlrID() {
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

void NiFloatsExtraDataController::Update(NiUpdateData &UpdateData) {
    bool b = (m_uFlags.QFlags() & 0x20) != 0;
    if (b & 1) {
        m_fScaledTime = INVALID_TIME;
    } else if (DontDoUpdate(UpdateData.fTime)) {
        if (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate())
            return;
    }
    if (m_spInterpolator) {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fValue)) {
            if (m_spExtraData)
                static_cast<NiFloatsExtraData *>(m_spExtraData.getPtr())->SetValue(m_iFloatsExtraDataIndex, fValue);
        }
    }
}

bool NiFloatsExtraDataController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsFloatValueSupported();
}

NiObject *NiFloatsExtraDataController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiFloatsExtraDataController *pFloatsExtraDataController = new NiFloatsExtraDataController;
    NiExtraDataController::CopyMembers(pFloatsExtraDataController, kCloning);
    pFloatsExtraDataController->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
    return pFloatsExtraDataController;
}

void NiFloatsExtraDataController::CopyMembers(NiFloatsExtraDataController *pkDest, NiCloningProcess &kCloning) {
    NiExtraDataController::CopyMembers(pkDest, kCloning);
    pkDest->m_iFloatsExtraDataIndex = m_iFloatsExtraDataIndex;
}

namespace CreateNS_NiFloatsExtraDataController {

NiObject *Create() {
    return NiFloatsExtraDataController::CreateObject();
}

}  // namespace CreateNS_NiFloatsExtraDataController

NiObject *NiFloatsExtraDataController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 151);
    return new NiFloatsExtraDataController;
}

void NiFloatsExtraDataController::LoadBinary(NiStream &kStream) {
    NiExtraDataController::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_iFloatsExtraDataIndex, 4);
}

void NiFloatsExtraDataController::LinkObject(NiStream &kStream) {
    NiExtraDataController::LinkObject(kStream);
}

bool NiFloatsExtraDataController::RegisterStreamables(NiStream &kStream) {
    return NiExtraDataController::RegisterStreamables(kStream);
}

void NiFloatsExtraDataController::SaveBinary(NiStream &kStream) {
    NiExtraDataController::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_iFloatsExtraDataIndex, 4);
}
