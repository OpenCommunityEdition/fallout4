#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nispotlight.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

void NiSpotLight::UpdateWorldData(NiUpdateData *apData) {
    NiAVObject::UpdateWorldData(apData);
    m_kWorld.m_Rotate.GetCol(0, m_kWorldDir);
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

void NiSpotLight::LinkObject(NiStream &stream) {
    NiPointLight::LinkObject(stream);
}

bool NiSpotLight::RegisterStreamables(NiStream &stream) {
    return NiPointLight::RegisterStreamables(stream);
}
