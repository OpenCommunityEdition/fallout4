#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

void NiDirectionalLight::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);
}

void NiDirectionalLight::CopyMembers(NiDirectionalLight *pDest, NiCloningProcess &kCloning) {
    NiLight::CopyMembers(pDest, kCloning);
    pDest->m_kWorldDir = m_kWorldDir;
}

namespace CreateNS_NiDirectionalLight {

NiObject *Create() {
    return NiDirectionalLight::CreateObject();
}

}  // namespace CreateNS_NiDirectionalLight

void NiDirectionalLight::LoadBinary(NiStream &stream) {
    NiLight::LoadBinary(stream);
}

void NiDirectionalLight::LinkObject(NiStream &stream) {
    NiLight::LinkObject(stream);
}

bool NiDirectionalLight::RegisterStreamables(NiStream &stream) {
    return NiLight::RegisterStreamables(stream);
}

void NiDirectionalLight::SaveBinary(NiStream &stream) {
    NiLight::SaveBinary(stream);
}

bool NiDirectionalLight::IsEqual(NiObject *pObject) {
    return NiLight::IsEqual(pObject);
}
