#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdragmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysDragModifier::NiPSysDragModifier(const char *pcName, NiAVObject *pkDragObj, NiPoint3 kDragAxis, float fPercentage, float fRange,
    float fFalloff) : NiPSysModifier(BSFixedString(pcName), 4000) {
    m_pkDragObj = pkDragObj;
    m_kDragAxis = kDragAxis;
    m_fPercentage = fPercentage;
    m_fRange = fRange;
    m_fFalloff = fFalloff;
}

NiPSysDragModifier::NiPSysDragModifier() : m_pkDragObj(0), m_kDragAxis(NiPoint3::UNIT_X), m_fPercentage(0.05f), m_fRange(FLT_MAX),
                                       m_fFalloff(FLT_MAX) {}

NiObject *NiPSysDragModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysDragModifier *pPSysDragModifier = new NiPSysDragModifier;
    NiPSysModifier::CopyMembers(pPSysDragModifier, kCloning);
    pPSysDragModifier->m_kDragAxis = m_kDragAxis;
    pPSysDragModifier->m_fPercentage = m_fPercentage;
    pPSysDragModifier->m_fRange = m_fRange;
    pPSysDragModifier->m_fFalloff = m_fFalloff;
    return pPSysDragModifier;
}

void NiPSysDragModifier::CopyMembers(NiPSysDragModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_kDragAxis = m_kDragAxis;
    pkDest->m_fPercentage = m_fPercentage;
    pkDest->m_fRange = m_fRange;
    float fValue = m_fFalloff;
    pkDest->m_fFalloff = fValue;
}

namespace CreateNS_NiPSysDragModifier {

NiObject *Create() {
    return NiPSysDragModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysDragModifier

NiObject *NiPSysDragModifier::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    return new NiPSysDragModifier;
}

void NiPSysDragModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
    m_kDragAxis.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fPercentage);
    NiStreamLoadBinary(kStream, m_fRange);
    NiStreamLoadBinary(kStream, m_fFalloff);
}

void NiPSysDragModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
    m_pkDragObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysDragModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysDragModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkDragObj);
    m_kDragAxis.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fPercentage);
    NiStreamSaveBinary(kStream, m_fRange);
    NiStreamSaveBinary(kStream, m_fFalloff);
}

bool NiPSysDragModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && !((m_pkDragObj && !static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj)
        || (!m_pkDragObj && static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj)) && (!m_pkDragObj
        || !static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj
        || m_pkDragObj->IsEqual(static_cast<NiPSysDragModifier *>(pkObject)->m_pkDragObj))
        && static_cast<NiPSysDragModifier *>(pkObject)->m_kDragAxis.x == m_kDragAxis.x
        && static_cast<NiPSysDragModifier *>(pkObject)->m_kDragAxis.y == m_kDragAxis.y
        && static_cast<NiPSysDragModifier *>(pkObject)->m_kDragAxis.z == m_kDragAxis.z
        && static_cast<NiPSysDragModifier *>(pkObject)->m_fPercentage == m_fPercentage
        && static_cast<NiPSysDragModifier *>(pkObject)->m_fRange == m_fRange
        && static_cast<NiPSysDragModifier *>(pkObject)->m_fFalloff == m_fFalloff;
}
