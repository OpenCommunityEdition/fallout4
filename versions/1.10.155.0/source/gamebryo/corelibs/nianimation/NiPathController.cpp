#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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
