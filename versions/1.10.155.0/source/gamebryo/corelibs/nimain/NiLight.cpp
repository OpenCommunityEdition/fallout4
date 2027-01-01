#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiLight::~NiLight() {
}

void NiLight::CopyMembers(NiLight *pDest, NiCloningProcess &kCloning) {
    NiAVObject::CopyMembers(pDest, kCloning);
    pDest->m_fDimmer = m_fDimmer;
    pDest->m_kAmb = m_kAmb;
    pDest->m_kDiff = m_kDiff;
    pDest->m_kSpec = m_kSpec;
    float fRadius = ModelBound.m_fRadius;
    pDest->ModelBound.m_kCenter = ModelBound.m_kCenter;
    pDest->ModelBound.m_fRadius = fRadius;
}

void NiLight::LoadBinary(NiStream &stream) {
    NiAVObject::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fDimmer);
    m_kAmb.LoadBinary(stream);
    m_kDiff.LoadBinary(stream);
    m_kSpec.LoadBinary(stream);
}

void NiLight::LinkObject(NiStream &stream) {
    NiAVObject::LinkObject(stream);
}

bool NiLight::RegisterStreamables(NiStream &stream) {
    return NiAVObject::RegisterStreamables(stream);
}

void NiLight::SaveBinary(NiStream &stream) {
    NiAVObject::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fDimmer);
    m_kAmb.SaveBinary(stream);
    m_kDiff.SaveBinary(stream);
    m_kSpec.SaveBinary(stream);
}

NiLight *NiLight::IsLight() {
    return this;
}
