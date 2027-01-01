#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void *_NiMalloc(unsigned __int64);
int BSsprintf(char *, unsigned __int64, const char *, ...);
#endif

NiObject *NiFogProperty::CreateClone(NiCloningProcess &kCloning) {
    if (m_spControllers) {
        NiFogProperty *pkObject = new NiFogProperty;
        NiProperty::CopyMembers(pkObject, kCloning);
        pkObject->m_uFlags = m_uFlags;
        pkObject->m_fDepth = m_fDepth;
        pkObject->m_kNearColor = m_kNearColor;
        pkObject->m_kFarColor = m_kFarColor;
        return pkObject;
    }
    NiObject::CopyMembers(this, kCloning);
    return this;
}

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

#ifdef BETAVERSION
char *NiFogProperty::GetViewerString(const char *pcPrefix, NiFogProperty::FogFunction eFunc) {
    unsigned __int64 uiValue = strlen(pcPrefix) + 20;
    void *p_NiMalloc = _NiMalloc(uiValue);
    switch (eFunc) {
    case FOG_VERTEX_ALPHA:
        BSsprintf(static_cast<char *>(p_NiMalloc), uiValue, "%s = FOG_VERTEX_ALPHA", pcPrefix);
        break;
    case FOG_RANGE_SQ:
        BSsprintf(static_cast<char *>(p_NiMalloc), uiValue, "%s = FOG_RANGE_SQ", pcPrefix);
        break;
    case FOG_Z_LINEAR:
        BSsprintf(static_cast<char *>(p_NiMalloc), uiValue, "%s = FOG_Z_LINEAR", pcPrefix);
        break;
    }
    return static_cast<char *>(p_NiMalloc);
}
#endif

void NiFogProperty::_SDMInit() {
    ms_spDefault = new NiFogProperty;
}

void NiFogProperty::_SDMShutdown() {
    ms_spDefault = 0;
}
