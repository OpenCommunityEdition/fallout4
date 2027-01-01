#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiLookAtInterpolator.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiLookAtInterpolator::~NiLookAtInterpolator() {
    m_kLookAtName = BSFixedString::QEmptyString();
}

bool NiLookAtInterpolator::IsTransformValueSupported() const {
    return true;
}

void NiLookAtInterpolator::Collapse() {
    for (unsigned int i = 0; i < 3; ++i) {
        if (m_aspInterpolators[i])
            m_aspInterpolators[i]->Collapse();
    }
}

void NiLookAtInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    for (unsigned int i = 0; i < 3; ++i) {
        if (m_aspInterpolators[i])
            m_aspInterpolators[i]->GuaranteeTimeRange(fStartTime, fEndTime);
    }
}

NiInterpolator *NiLookAtInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) {
    NiInterpolator *ptmp = NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime);
    if (ptmp) {
        for (int i = 0; i < 3; ++i) {
            if (m_aspInterpolators[i])
                static_cast<NiLookAtInterpolator *>(ptmp)->m_aspInterpolators[i] = m_aspInterpolators[i]->GetSequenceInterpolator(aStartTime, aEndTime);
        }
    }
    return ptmp;
}

void NiLookAtInterpolator::SetLookAtName(const BSFixedString &kName) {
    m_kLookAtName = kName;
}

bool NiLookAtInterpolator::ResolveDependencies(NiAVObjectPalette *pkPalette) {
    if (!m_pkLookAt) {
        NiAVObject *pAVObject = pkPalette->GetAVObject(m_kLookAtName);
        if (pAVObject) {
            m_pkLookAt = pAVObject;
            return true;
        }
        return false;
    }
    return true;
}

bool NiLookAtInterpolator::AlwaysUpdate() const {
    return true;
}

NiObject *NiLookAtInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 311);
    NiLookAtInterpolator *pLookAtInterpolator = new NiLookAtInterpolator(0, X, false);
    CopyMembers(pLookAtInterpolator, kCloning);
    return pLookAtInterpolator;
}

namespace CreateNS_NiLookAtInterpolator {

NiObject *Create() {
    return NiLookAtInterpolator::CreateObject();
}

}  // namespace CreateNS_NiLookAtInterpolator

NiObject *NiLookAtInterpolator::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiLookAtInterpolator(0, X, false);
}

void NiLookAtInterpolator::LoadBinary(NiStream &kStream) {
    NiInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
    m_pkLookAt = static_cast<NiAVObject *>(kStream.ResolveLinkID());
    kStream.LoadFixedString(m_kLookAtName);
    m_kTransformValue.LoadBinary(kStream);
    for (unsigned int i = 0; i < 3; ++i) {
        NiObject *pResolveLinkID = kStream.ResolveLinkID();
        m_aspInterpolators[i] = static_cast<NiInterpolator *>(pResolveLinkID);
    }
}

void NiLookAtInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}

bool NiLookAtInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiInterpolator::RegisterStreamables(kStream))
        return false;
    for (unsigned int j = 0; j < 3; ++j) {
        if (m_aspInterpolators[j] && !m_aspInterpolators[j]->RegisterStreamables(kStream))
            return false;
    }
    kStream.RegisterFixedString(m_kLookAtName);
    return true;
}

void NiLookAtInterpolator::SaveBinary(NiStream &kStream) {
    NiInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    kStream.SaveLinkID(m_pkLookAt);
    kStream.SaveFixedString(m_kLookAtName);
    m_kTransformValue.SaveBinary(kStream);
    for (unsigned int i = 0; i < 3; ++i)
        kStream.SaveLinkID(m_aspInterpolators[i]);
}

bool NiLookAtInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiInterpolator::IsEqual(pkObject))
        return false;
    if (m_uFlags != static_cast<NiLookAtInterpolator *>(pkObject)->m_uFlags)
        return false;
    if ((m_pkLookAt && !static_cast<NiLookAtInterpolator *>(pkObject)->m_pkLookAt) || (!m_pkLookAt
        && static_cast<NiLookAtInterpolator *>(pkObject)->m_pkLookAt))
        return false;
    if (m_pkLookAt && static_cast<NiLookAtInterpolator *>(pkObject)->m_pkLookAt
        && !m_pkLookAt->IsEqual(static_cast<NiLookAtInterpolator *>(pkObject)->m_pkLookAt))
        return false;
    if (m_kTransformValue != static_cast<NiLookAtInterpolator *>(pkObject)->m_kTransformValue)
        return false;
    for (unsigned int ui = 0; ui < 3; ++ui) {
        NiInterpolator *pkDestInterp = m_aspInterpolators[ui];
        NiInterpolator *pkInterp = static_cast<NiLookAtInterpolator *>(pkObject)->m_aspInterpolators[ui];
        if ((pkDestInterp && (!pkInterp || !pkDestInterp->IsEqual(pkInterp))) || (!pkDestInterp && pkInterp))
            return false;
    }
    return true;
}
