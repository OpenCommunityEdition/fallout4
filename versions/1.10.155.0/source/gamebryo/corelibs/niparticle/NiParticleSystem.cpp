#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiParticleSystem::UpdateWorldData(NiUpdateData *) {
}

namespace CreateNS_NiParticleSystem {

NiObject *Create() {
    return NiParticleSystem::CreateObject();
}

}  // namespace CreateNS_NiParticleSystem

void NiParticleSystem::LoadBinary(NiStream &kStream) {
    NiParticles::LoadBinary(kStream);
    unsigned char bWorldSpace;
    NiBinaryStream *input = &kStream.Istr();
    input->Read(&bWorldSpace, 1);
    m_bWorldSpace = bWorldSpace != 0;
    if (m_bWorldSpace)
        m_kWorld.MakeIdentity();
    kStream.ReadMultipleLinkIDs();
}
