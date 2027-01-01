#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlemeshesdata.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiParticleMeshesData::SetMeshAt(unsigned short usIndex, NiAVObject *pkMesh) {
    m_spParticleMeshes->SetAt(usIndex, pkMesh);
}

void NiParticleMeshesData::LoadBinary(NiStream &kStream) {
    NiParticlesData::LoadBinary(kStream);
    kStream.ReadLinkID();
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
