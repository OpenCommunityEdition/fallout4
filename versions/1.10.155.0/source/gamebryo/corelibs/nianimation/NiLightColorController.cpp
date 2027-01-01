#include "gamebryo/corelibs/nianimation/nilightcolorcontroller.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiLightColorController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pkTmp = pkTarget->GetRTTI();
        if (pkTmp) {
            do {
                if (pkTmp == &NiLight::ms_RTTI)
                    return true;
                pkTmp = pkTmp->GetBaseRTTI();
            } while (pkTmp);
        }
    }
    return false;
}

namespace CreateNS_NiLightColorController {

NiObject *Create() {
    return NiLightColorController::CreateObject();
}

}  // namespace CreateNS_NiLightColorController

void NiLightColorController::LoadBinary(NiStream &kStream) {
    NiPoint3InterpController::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_uFlags, 2);
}

void NiLightColorController::LinkObject(NiStream &kStream) {
    NiPoint3InterpController::LinkObject(kStream);
}

void NiLightColorController::SaveBinary(NiStream &kStream) {
    NiPoint3InterpController::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_uFlags, 2);
}

bool NiLightColorController::IsEqual(NiObject *pkObject) {
    if (!NiPoint3InterpController::IsEqual(pkObject))
        return false;
    if (GetAmbient() != static_cast<NiLightColorController *>(pkObject)->GetAmbient())
        return false;
    return true;
}
