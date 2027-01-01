#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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
    NiBinaryStream *writer = &kStream.Istr();
    writer->Read(&m_uFlags, 2);
    NiBinaryStream *writer2 = &kStream.Istr();
    writer2->Read(&m_eBankDir, 4);
    NiBinaryStream *writer3 = &kStream.Istr();
    writer3->Read(&m_fMaxBankAngle, 4);
    NiBinaryStream *writer4 = &kStream.Istr();
    writer4->Read(&m_fSmoothing, 4);
    NiBinaryStream *writer5 = &kStream.Istr();
    writer5->Read(&m_sFollowAxis, 2);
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
