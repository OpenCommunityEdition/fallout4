#include "bsshader/shaders/bsparticleshaderemitter.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

NiAVObject *BSParticleShaderEmitter::GetBoundsObject() const {
    return 0;
}

NiAVObject *BSParticleShaderObjectEmitter::GetBoundsObject() const {
    return spBoundsObject;
}

void BSParticleShaderRayEmitter::CollectObjects(NiAVObject *apObject, unsigned short ausDepthLimit, unsigned short ausCurrentDepth,
                                                bool (*apFilterFn)(const BSFixedString &)) {}

bool BSParticleShaderCubeEmitter::Generate(bool abWorldSpace, NiPoint3 &arOutPosition, NiPoint3 &arOutNormal) {
    return false;
}
