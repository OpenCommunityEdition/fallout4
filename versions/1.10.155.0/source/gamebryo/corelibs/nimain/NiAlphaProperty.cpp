#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiObject *NiAlphaProperty::CreateClone(NiCloningProcess &kCloning) {
    NiAlphaProperty *pAlphaProperty = new NiAlphaProperty;
    NiProperty::CopyMembers(pAlphaProperty, kCloning);
    pAlphaProperty->m_uFlags = m_uFlags;
    pAlphaProperty->m_ucAlphaTestRef = m_ucAlphaTestRef;
    return pAlphaProperty;
}

void NiAlphaProperty::CopyMembers(NiAlphaProperty *pkDest, NiCloningProcess &kCloning) {
    NiProperty::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_ucAlphaTestRef = m_ucAlphaTestRef;
}

namespace CreateNS_NiAlphaProperty {

NiObject *Create() {
    return NiAlphaProperty::CreateObject();
}

}  // namespace CreateNS_NiAlphaProperty

void NiAlphaProperty::LoadBinary(NiStream &kStream) {
    NiProperty::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadBinary(kStream, m_ucAlphaTestRef);
}

void NiAlphaProperty::LinkObject(NiStream &kStream) {
    NiProperty::LinkObject(kStream);
}

bool NiAlphaProperty::RegisterStreamables(NiStream &kStream) {
    return NiProperty::RegisterStreamables(kStream);
}

void NiAlphaProperty::SaveBinary(NiStream &kStream) {
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_ucAlphaTestRef);
}

void NiAlphaProperty::_SDMInit() {
    NiAlphaProperty *pAlphaProperty = new NiAlphaProperty;
    ms_spDefault = pAlphaProperty;
}

void NiAlphaProperty::_SDMShutdown() {
    ms_spDefault = 0;
}
