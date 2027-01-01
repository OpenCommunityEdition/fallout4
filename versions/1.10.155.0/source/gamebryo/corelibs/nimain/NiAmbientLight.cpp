#include "gamebryo/corelibs/nimain/niambientlight.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiAmbientLight::NiAmbientLight() {
}

void NiAmbientLight::LoadBinary(NiStream &stream) {
    NiLight::LoadBinary(stream);
}

void NiAmbientLight::LinkObject(NiStream &stream) {
    NiLight::LinkObject(stream);
}

bool NiAmbientLight::RegisterStreamables(NiStream &stream) {
    return NiLight::RegisterStreamables(stream);
}

void NiAmbientLight::SaveBinary(NiStream &stream) {
    NiLight::SaveBinary(stream);
}

bool NiAmbientLight::IsEqual(NiObject *pObject) {
    return NiLight::IsEqual(pObject);
}
