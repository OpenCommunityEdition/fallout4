#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatsextradatapoint3controller.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiFloatsExtraDataPoint3Controller::~NiFloatsExtraDataPoint3Controller() {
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
