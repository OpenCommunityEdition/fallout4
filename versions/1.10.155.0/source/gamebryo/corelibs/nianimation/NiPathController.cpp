#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

void _NiFree(void *);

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

bool NiPathController::RegisterStreamables(NiStream &kStream) {
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;
    if (m_spPathData)
        m_spPathData->RegisterStreamables(kStream);
    if (m_spPctData)
        m_spPctData->RegisterStreamables(kStream);
    return true;
}
