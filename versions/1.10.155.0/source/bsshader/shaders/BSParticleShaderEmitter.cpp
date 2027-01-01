#include <float.h>
#include "bsshader/shaders/bsparticleshaderemitter.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void BSParticleShaderEmitter::KillParticle(unsigned int aiIndex) {
    InstanceDataA[aiIndex].fXPos = FLT_MAX;
    InstanceDataA[aiIndex].fYPos = FLT_MAX;
    InstanceDataA[aiIndex].fZPos = FLT_MAX;
    InstanceDataA[aiIndex].fAge = -10000.0f;
    InstanceDataA[aiIndex].fXVel = 0.0f;
    InstanceDataA[aiIndex].fYVel = 0.0f;
    InstanceDataA[aiIndex].fZVel = 0.0f;
}

NiAVObject *BSParticleShaderEmitter::GetBoundsObject() const {
    return 0;
}

NiAVObject *BSParticleShaderObjectEmitter::GetBoundsObject() const {
    return spBoundsObject;
}

unsigned int BSParticleShaderGeometryEmitter::GetObjectCount() const { return Objects.QSize(); }

NiAVObject *BSParticleShaderGeometryEmitter::GetObjectAt(unsigned int auiIndex) const { return Objects[auiIndex].geom; }

unsigned int BSParticleShaderCollisionEmitter::GetObjectCount() const { return Objects.GetSize(); }

NiAVObject *BSParticleShaderCollisionEmitter::GetObjectAt(unsigned int auiIndex) const { return Objects.GetAt(auiIndex); }

void BSParticleShaderRayEmitter::CollectObjects(NiAVObject *apObject, unsigned short ausDepthLimit, unsigned short ausCurrentDepth,
                                                bool (*apFilterFn)(const BSFixedString &)) {}

unsigned int BSParticleShaderRayEmitter::GetObjectCount() const { return spObject != nullptr ? 1 : 0; }

NiAVObject *BSParticleShaderRayEmitter::GetObjectAt(unsigned int auiIndex) const { return spObject; }

bool BSParticleShaderCubeEmitter::Generate(bool abWorldSpace, NiPoint3 &arOutPosition, NiPoint3 &arOutNormal) {
    return false;
}
