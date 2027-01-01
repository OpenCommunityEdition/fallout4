#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiLight::~NiLight() {
}

void NiLight::LinkObject(NiStream &stream) {
    NiAVObject::LinkObject(stream);
}

bool NiLight::RegisterStreamables(NiStream &stream) {
    return NiAVObject::RegisterStreamables(stream);
}

NiLight * NiLight::IsLight() {
    return this;
}
