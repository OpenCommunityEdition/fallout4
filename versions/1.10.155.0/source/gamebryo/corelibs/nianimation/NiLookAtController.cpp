#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nianimation/nilookatcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiLookAtController.cpp"

void NiLookAtController::CopyMembers(NiLookAtController *pkDest, NiCloningProcess &kCloning) {
    NiTimeController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (GetFlip())
        pkDest->m_uFlags = pkDest->m_uFlags | 1;
    else
        pkDest->m_uFlags = pkDest->m_uFlags & 0xFFFFFFFE;
    pkDest->m_uFlags = pkDest->m_uFlags & 65529 | static_cast<unsigned short>(m_uFlags & 6) & 6;
    pkDest->SetLookAt(m_pkLookAt);
}

namespace CreateNS_NiLookAtController {

NiObject *Create() {
    return NiLookAtController::CreateObject();
}

}  // namespace CreateNS_NiLookAtController

NiObject *NiLookAtController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 167);
    return new NiLookAtController;
}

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

bool NiLookAtController::IsEqual(NiObject *pkObject) {
    if (!NiTimeController::IsEqual(pkObject))
        return false;
    if ((m_pkLookAt && !static_cast<NiLookAtController *>(pkObject)->m_pkLookAt) || (!m_pkLookAt
        && static_cast<NiLookAtController *>(pkObject)->m_pkLookAt))
        return false;
    if (m_pkLookAt && !m_pkLookAt->IsEqual(static_cast<NiLookAtController *>(pkObject)->m_pkLookAt))
        return false;
    return true;
}
