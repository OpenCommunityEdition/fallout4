#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysturbulencefieldmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude,
                                                             float fAttenuation, bool bUseMaxDistance, float fMaxDistance,
                                                             float fFrequency) : NiPSysFieldModifier(pcName, pkFieldObj, fMagnitude,
                                                             fAttenuation, bUseMaxDistance, fMaxDistance), m_fFrequency(fFrequency),
                                                             m_fLastUpdateTime(-FLT_MAX) {
    if (fFrequency < 0.0001f)
        m_fFrequencyUpdateTime = 10000.0f;
    else
        m_fFrequencyUpdateTime = 1.0f / fFrequency;
}

NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier() : m_fFrequency(0.0f), m_fLastUpdateTime(-FLT_MAX) {
    m_fFrequencyUpdateTime = 10000.0f;
}

NiObject *NiPSysTurbulenceFieldModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysTurbulenceFieldModifier *pPSysTurbulenceFieldModifier = new NiPSysTurbulenceFieldModifier;
    NiPSysFieldModifier::CopyMembers(pPSysTurbulenceFieldModifier, kCloning);
    float fFrequency = m_fFrequency;
    pPSysTurbulenceFieldModifier->m_fFrequency = fFrequency;
    if (fFrequency < 0.0001f)
        pPSysTurbulenceFieldModifier->m_fFrequencyUpdateTime = 10000.0f;
    else
        pPSysTurbulenceFieldModifier->m_fFrequencyUpdateTime = 1.0f / fFrequency;
    return pPSysTurbulenceFieldModifier;
}

void NiPSysTurbulenceFieldModifier::CopyMembers(NiPSysTurbulenceFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
    float fFrequency = m_fFrequency;
    pkDest->m_fFrequency = fFrequency;
    if (fFrequency < 0.0001f)
        pkDest->m_fFrequencyUpdateTime = 10000.0f;
    else
        pkDest->m_fFrequencyUpdateTime = 1.0f / fFrequency;
}

namespace CreateNS_NiPSysTurbulenceFieldModifier {

NiObject *Create() {
    return NiPSysTurbulenceFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysTurbulenceFieldModifier

NiObject *NiPSysTurbulenceFieldModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysTurbulenceFieldModifier;
}

void NiPSysTurbulenceFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fFrequency, 4);
    float frequency = m_fFrequency;
    if (!(frequency >= 0.0001f))
        m_fFrequencyUpdateTime = 10000.0f;
    else
        m_fFrequencyUpdateTime = 1.0f / frequency;
}

void NiPSysTurbulenceFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysTurbulenceFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

void NiPSysTurbulenceFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fFrequency);
}

bool NiPSysTurbulenceFieldModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysFieldModifier::IsEqual(pkObject))
        return false;
    if (static_cast<NiPSysTurbulenceFieldModifier *>(pkObject)->m_fFrequency != m_fFrequency)
        return false;
    return true;
}
