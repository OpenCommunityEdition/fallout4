#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
