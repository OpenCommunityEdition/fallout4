#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiFogProperty::CopyMembers(NiFogProperty *pkDest, NiCloningProcess &kCloning) {
    NiProperty::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_fDepth = m_fDepth;
    pkDest->m_kNearColor = m_kNearColor;
    pkDest->m_kFarColor = m_kFarColor;
}

namespace CreateNS_NiFogProperty {

NiObject *Create() {
    return NiFogProperty::CreateObject();
}

}  // namespace CreateNS_NiFogProperty

NiObject *NiFogProperty::CreateObject() {
    AutoMemContext tempMemContext6(MC_GB_SYSTEM, false, __FILE__, __LINE__);
    return new NiFogProperty;
}

void NiFogProperty::LoadBinary(NiStream &kStream) {
    NiProperty::LoadBinary(kStream);
    NiBinaryStream *stream = &kStream.Istr();
    stream->Read(&m_uFlags, 2);
    stream = &kStream.Istr();
    stream->Read(&m_fDepth, 4);
    m_kNearColor.LoadBinary(kStream);
}

void NiFogProperty::LinkObject(NiStream &kStream) {
    NiProperty::LinkObject(kStream);
}

bool NiFogProperty::RegisterStreamables(NiStream &kStream) {
    return NiProperty::RegisterStreamables(kStream);
}

void NiFogProperty::SaveBinary(NiStream &kStream) {
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_fDepth);
    m_kNearColor.SaveBinary(kStream);
}

void NiFogProperty::_SDMInit() {
    ms_spDefault = new NiFogProperty;
}

void NiFogProperty::_SDMShutdown() {
    ms_spDefault = 0;
}
