#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

NiMeshPSysData::NiMeshPSysData() : m_bFillPoolsOnLoad(false), m_uiDefaultPoolSize(0) {}

void NiMeshPSysData::CopyMembers(NiMeshPSysData *pkDest, NiCloningProcess &kCloning) {
    NiPSysData::CopyMembers(pkDest, kCloning);
    NiObject *pCreateClone = m_spParticleMeshes->CreateClone(kCloning);
    pkDest->m_spParticleMeshes = static_cast<NiNode *>(pCreateClone);
    pkDest->m_bFillPoolsOnLoad = m_bFillPoolsOnLoad;
}

void NiMeshPSysData::ProcessClone(NiCloningProcess &kCloning) {
    NiObject::ProcessClone(kCloning);
    m_spParticleMeshes->ProcessClone(kCloning);
}

namespace CreateNS_NiMeshPSysData {

NiObject *Create() {
    return NiMeshPSysData::CreateObject();
}

}  // namespace CreateNS_NiMeshPSysData

void NiMeshPSysData::LinkObject(NiStream &kStream) {
    NiPSysData::LinkObject(kStream);
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spParticleMeshes = static_cast<NiNode *>(pObjectFromLinkID);
}

bool NiMeshPSysData::RegisterStreamables(NiStream &kStream) {
    if (!NiPSysData::RegisterStreamables(kStream))
        return false;
    m_spParticleMeshes->RegisterStreamables(kStream);
    return true;
}

bool NiMeshPSysData::IsEqual(NiObject *pkObject) {
    if (!NiPSysData::IsEqual(pkObject))
        return false;
    return m_spParticleMeshes->IsEqual(static_cast<NiMeshPSysData *>(pkObject)->m_spParticleMeshes) != false;
}
