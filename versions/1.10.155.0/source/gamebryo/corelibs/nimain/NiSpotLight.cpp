#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nispotlight.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiSpotLight.cpp"

NiSpotLight::NiSpotLight() : m_kWorldDir(NiPoint3::UNIT_X), m_fOuterSpotAngle(0.0f), m_fInnerSpotAngle(0.0f), m_fSpotExponent(1.0f) {}

void NiSpotLight::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);
}

NiObject *NiSpotLight::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 42);
    NiSpotLight *pkObject = new NiSpotLight;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiSpotLight::CopyMembers(NiSpotLight *pDest, NiCloningProcess &kCloning) {
    NiPointLight::CopyMembers(pDest, kCloning);
    pDest->m_kWorldDir = m_kWorldDir;
    pDest->m_fOuterSpotAngle = m_fOuterSpotAngle;
    pDest->m_fInnerSpotAngle = m_fInnerSpotAngle;
    pDest->m_fSpotExponent = m_fSpotExponent;
}

namespace CreateNS_NiSpotLight {

NiObject *Create() {
    return NiSpotLight::CreateObject();
}

}  // namespace CreateNS_NiSpotLight

NiObject *NiSpotLight::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_SYSTEM, false, __FILE__, __LINE__);
    return new NiSpotLight;
}

void NiSpotLight::LoadBinary(NiStream &stream) {
    NiPointLight::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fOuterSpotAngle);
    NiStreamLoadBinary(stream, m_fInnerSpotAngle);
    NiStreamLoadBinary(stream, m_fSpotExponent);
}

void NiSpotLight::LinkObject(NiStream &stream) {
    NiPointLight::LinkObject(stream);
}

bool NiSpotLight::RegisterStreamables(NiStream &stream) {
    return NiPointLight::RegisterStreamables(stream);
}

void NiSpotLight::SaveBinary(NiStream &stream) {
    NiPointLight::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fOuterSpotAngle);
    NiStreamSaveBinary(stream, m_fInnerSpotAngle);
    NiStreamSaveBinary(stream, m_fSpotExponent);
}

bool NiSpotLight::IsEqual(NiObject *pObject) {
    if (!NiPointLight::IsEqual(pObject))
        return false;
    if (m_fOuterSpotAngle != static_cast<NiSpotLight *>(pObject)->m_fOuterSpotAngle
        || m_fSpotExponent != static_cast<NiSpotLight *>(pObject)->m_fSpotExponent
        || m_fInnerSpotAngle != static_cast<NiSpotLight *>(pObject)->m_fInnerSpotAngle)
        return false;
    return true;
}
