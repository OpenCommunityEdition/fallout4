#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlemeshesdata.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiParticleMeshesData::~NiParticleMeshesData() {
    m_spParticleMeshes = 0;
}

void NiParticleMeshesData::SetMeshAt(unsigned short usIndex, NiAVObject *pkMesh) {
    m_spParticleMeshes->SetAt(usIndex, pkMesh);
}

void NiParticleMeshesData::SetActiveVertexCount(unsigned short usActive) {
    for (unsigned short i = usActive; i < m_usActive; ++i)
        m_spParticleMeshes->DetachChildAt(i);
    m_usActive = usActive <= m_usVertices ? usActive : m_usVertices;
}

void NiParticleMeshesData::LoadBinary(NiStream &kStream) {
    NiParticlesData::LoadBinary(kStream);
    kStream.ReadLinkID();
}

void NiParticleMeshesData::LinkObject(NiStream &kStream) {
    NiParticlesData::LinkObject(kStream);
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spParticleMeshes = static_cast<NiNode *>(pObjectFromLinkID);
}

bool NiParticleMeshesData::RegisterStreamables(NiStream &kStream) {
    if (!NiParticlesData::RegisterStreamables(kStream))
        return false;
    m_spParticleMeshes->RegisterStreamables(kStream);
    return true;
}

void NiParticleMeshesData::SaveBinary(NiStream &kStream) {
    NiParticlesData::SaveBinary(kStream);
    kStream.SaveLinkID(m_spParticleMeshes);
}

bool NiParticleMeshesData::IsEqual(NiObject *pkObject) {
    if (!NiParticlesData::IsEqual(pkObject))
        return false;
    return m_spParticleMeshes->IsEqual(static_cast<NiParticleMeshesData *>(pkObject)->m_spParticleMeshes) != false;
}
