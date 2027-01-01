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

void NiLookAtController::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
    NiBinaryStream *rbx = &kStream.Ostr();
    rbx->Write(&m_uFlags, 2);
    kStream.SaveLinkID(m_pkLookAt);
}
