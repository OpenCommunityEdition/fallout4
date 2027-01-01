#include "havok/behavior/utilities/payload/particlesystem/hkbparticlesystemeventpayload.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbParticleSystemEventPayloadClass;

const hkClass &hkbParticleSystemEventPayload::staticClass() {
    return hkbParticleSystemEventPayloadClass;
}
