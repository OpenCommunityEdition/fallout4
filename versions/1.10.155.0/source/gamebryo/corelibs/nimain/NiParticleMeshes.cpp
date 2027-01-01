#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlemeshes.h"
#include "gamebryo/corelibs/nimain/niparticlemeshesdata.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiParticleMeshes.cpp"

NiParticleMeshes::NiParticleMeshes(NiParticleMeshesData *pModelData) : NiParticles(pModelData) {
    m_bUpdateControllers = true;
    m_fTime = 0.0f;
}

NiParticleMeshes::NiParticleMeshes() {
    m_bUpdateControllers = true;
    m_fTime = 0.0f;
}

void NiParticleMeshes::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    m_fTime = UpdateData.fTime;
    m_bUpdateControllers = (UpdateData.QFlags() & 1) != 0;
    BSGeometry::UpdateDownwardPass(UpdateData, uFlags);
}

void NiParticleMeshes::UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    m_fTime = UpdateData.fTime;
    BSGeometry::UpdateSelectedDownwardPass(UpdateData, uFlags);
}

void NiParticleMeshes::UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    m_fTime = UpdateData.fTime;
    BSGeometry::UpdateRigidDownwardPass(UpdateData, uFlags);
}

void NiParticleMeshes::OnVisible(NiCullingProcess &kCuller) {
    static_cast<NiParticleMeshesData *>(m_spModelData.getPtr())->GetContainerNode()->OnVisible(kCuller);
}

NiObject *NiParticleMeshes::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 128);
    NiParticleMeshes *pkObject = new NiParticleMeshes;
    NiParticles::CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiParticleMeshes::CopyMembers(NiParticleMeshes *pkDest, NiCloningProcess &kCloning) {
    NiParticles::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiParticleMeshes {

NiObject *Create() {
    return NiParticleMeshes::CreateObject();
}

}  // namespace CreateNS_NiParticleMeshes

void NiParticleMeshes::LoadBinary(NiStream &kStream) {
    NiParticles::LoadBinary(kStream);
}

void NiParticleMeshes::LinkObject(NiStream &kStream) {
    NiParticles::LinkObject(kStream);
}

bool NiParticleMeshes::RegisterStreamables(NiStream &kStream) {
    return NiParticles::RegisterStreamables(kStream);
}

void NiParticleMeshes::SaveBinary(NiStream &kStream) {
    NiParticles::SaveBinary(kStream);
}

bool NiParticleMeshes::IsEqual(NiObject *pkObject) {
    return NiParticles::IsEqual(pkObject);
}
