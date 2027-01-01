#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void _NiFree(void *);

NiPathController::NiPathController(NiPosData *pkPathData, NiFloatData *pkPctData) : m_spPathData(pkPathData), m_spPctData(pkPctData) {
    NiTFlags<unsigned short, NiPathController> *pf = &m_uFlags;
    *pf = 0;
    m_uiLastPathIdx = 0;
    m_uiLastPctIdx = 0;
    *pf = *pf & ~0x34;
    m_fMaxBankAngle = 0.0f;
    m_fSmoothing = 0.0f;
    m_eBankDir = POSITIVE;
    m_sFollowAxis = 0;
    *pf = *pf & ~0x40;
    *pf = *pf | 2;
    m_fMaxCurvature = 0.0f;
    m_pfPartialLength = 0;
    m_fTotalLength = -1.0f;
    *pf = *pf | 1;
}

NiPathController::~NiPathController() {
    m_spPathData = 0;
    m_spPctData = 0;
    _NiFree(m_pfPartialLength);
}

void NiPathController::SetConstantVelocityData() {
    if ((m_uFlags.QFlags() & 1) != 0) {
        m_fTotalLength = GetTotalPathLength();
        m_uFlags.SetBit(false, 1);
    }
}

void NiPathController::ProcessClone(NiCloningProcess &kCloning) {
    NiTimeController::ProcessClone(kCloning);
    if (m_spPathData)
        m_spPathData->ProcessClone(kCloning);
    if (m_spPctData)
        m_spPctData->ProcessClone(kCloning);
}

namespace CreateNS_NiPathController {

NiObject *Create() {
    return NiPathController::CreateObject();
}

}  // namespace CreateNS_NiPathController

void NiPathController::LoadBinary(NiStream &kStream) {
    NiTimeController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadBinary(kStream, m_eBankDir);
    NiStreamLoadBinary(kStream, m_fMaxBankAngle);
    NiStreamLoadBinary(kStream, m_fSmoothing);
    NiStreamLoadBinary(kStream, m_sFollowAxis);
    kStream.ReadLinkID();
    kStream.ReadLinkID();
}

bool NiPathController::RegisterStreamables(NiStream &kStream) {
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;
    if (m_spPathData)
        m_spPathData->RegisterStreamables(kStream);
    if (m_spPctData)
        m_spPctData->RegisterStreamables(kStream);
    return true;
}

void NiPathController::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveEnum(kStream, m_eBankDir);
    NiStreamSaveBinary(kStream, m_fMaxBankAngle);
    NiStreamSaveBinary(kStream, m_fSmoothing);
    NiStreamSaveBinary(kStream, m_sFollowAxis);
    kStream.SaveLinkID(m_spPathData);
    kStream.SaveLinkID(m_spPctData);
}
