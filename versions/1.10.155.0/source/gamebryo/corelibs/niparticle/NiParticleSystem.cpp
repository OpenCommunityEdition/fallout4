#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

void NiParticleSystem::UpdateWorldData(NiUpdateData *__formal) {
}

namespace CreateNS_NiParticleSystem {

NiObject * Create() {
    return NiParticleSystem::CreateObject();
}

}  // namespace CreateNS_NiParticleSystem
