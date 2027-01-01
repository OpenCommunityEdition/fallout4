#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysboundupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysBoundUpdateModifier::~NiPSysBoundUpdateModifier() {
    NiBound *member = m_pkSkipBounds;
    MemoryManager::Instance().Deallocate(member);
}

NiPSysBoundUpdateModifier::NiPSysBoundUpdateModifier() : m_sUpdateSkip(0), m_usUpdateCount(0), m_pkSkipBounds(0) {
}

void NiPSysBoundUpdateModifier::SetSystemPointer(NiParticleSystem *pkTarget) {
    if (m_pkTarget)
        m_pkTarget->SetDynamicBounds(false);
    if (pkTarget)
        pkTarget->SetDynamicBounds(true);
    NiPSysModifier::SetSystemPointer(pkTarget);
}

void NiPSysBoundUpdateModifier::CopyMembers(NiPSysBoundUpdateModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->SetUpdateSkip(m_sUpdateSkip);
}

namespace CreateNS_NiPSysBoundUpdateModifier {

NiObject *Create() {
    return NiPSysBoundUpdateModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysBoundUpdateModifier

NiObject *NiPSysBoundUpdateModifier::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    return new NiPSysBoundUpdateModifier;
}

void NiPSysBoundUpdateModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysBoundUpdateModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysBoundUpdateModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiBinaryStream *pBinaryStream = &kStream.Ostr();
    pBinaryStream->Write(&m_sUpdateSkip, 2);
}
