#include "gamebryo/corelibs/nianimation/nilookatcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace CreateNS_NiLookAtController {

NiObject *Create() {
    return NiLookAtController::CreateObject();
}

}  // namespace CreateNS_NiLookAtController

void NiLookAtController::LoadBinary(NiStream &kStream) {
    NiTimeController::LoadBinary(kStream);
    kStream.Istr().Read(&m_uFlags, 2);
    kStream.ReadLinkID();
}

void NiLookAtController::LinkObject(NiStream &kStream) {
    NiTimeController::LinkObject(kStream);
    m_pkLookAt = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiLookAtController::RegisterStreamables(NiStream &kStream) {
    if (!NiTimeController::RegisterStreamables(kStream))
        return false;
    if (m_pkLookAt)
        m_pkLookAt->RegisterStreamables(kStream);
    return true;
}

void NiLookAtController::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
    NiBinaryStream *rbx = &kStream.Ostr();
    rbx->Write(&m_uFlags, 2);
    kStream.SaveLinkID(m_pkLookAt);
}
