#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilightcolorcontroller.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiLightColorController.cpp"

NiLightColorController::NiLightColorController() {}

NiLightColorController::~NiLightColorController() {
}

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

const char *NiLightColorController::GetCtlrID() {
    if (static_cast<unsigned char>(m_uFlags.QFlags()) & 1)
        return "Ambient";
    return "Diffuse";
}

NiObject *NiLightColorController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 132);
    NiLightColorController *pkObject = new NiLightColorController;
    NiPoint3InterpController::CopyMembers(pkObject, kCloning);
    pkObject->m_uFlags = m_uFlags;
    return pkObject;
}

void NiLightColorController::CopyMembers(NiLightColorController *pkDest, NiCloningProcess &kCloning) {
    NiPoint3InterpController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
}

namespace CreateNS_NiLightColorController {

NiObject *Create() {
    return NiLightColorController::CreateObject();
}

}  // namespace CreateNS_NiLightColorController

NiObject *NiLightColorController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 145);
    return new NiLightColorController;
}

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
