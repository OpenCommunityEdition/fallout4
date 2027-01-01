#include <float.h>
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiParticleSystem::NiParticleSystem() : fLODEmitScale(1.0f), fLODLastEmitScale(1.0f), fLODSizeScale(1.0f), fEmitScale(1.0f),
                                   m_fLastTime(-FLT_MAX), m_bResetSystem(false), m_bDynamicBounds(false), m_bWorldSpace(true) {}

NiParticleSystem::NiParticleSystem(NiPSysData *pkData, bool bWorldSpace) : NiParticles(pkData), fLODEmitScale(1.0f),
                                   fLODLastEmitScale(1.0f), fLODSizeScale(1.0f), fEmitScale(1.0f), m_fLastTime(-FLT_MAX),
                                   m_bResetSystem(false), m_bDynamicBounds(false), m_bWorldSpace(bWorldSpace) {}

void NiParticleSystem::UpdateSystem(float fTime) {
    Do_UpdateSystem(fTime);
}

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
