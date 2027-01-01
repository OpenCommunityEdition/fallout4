#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiMeshPSysData.cpp"

NiMeshPSysData::NiMeshPSysData(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, unsigned int uiPoolSize,
    unsigned int uiNumGenerations, bool bFillPoolsOnLoad) : NiPSysData(usMaxNumParticles, bHasColors, bHasRotations) {
    if (bHasRotations)
        m_pkRotationAxes = new NiPoint3[usMaxNumParticles];
    m_spParticleMeshes = new NiNode(usMaxNumParticles);
    m_bFillPoolsOnLoad = bFillPoolsOnLoad;
    m_uiDefaultPoolSize = uiPoolSize;
    if (m_uiDefaultPoolSize == 0xFFFFFFFF)
        m_uiDefaultPoolSize = usMaxNumParticles;
    m_kPools.SetSize(uiNumGenerations);
    for (unsigned int uiLoop = 0; uiLoop < uiNumGenerations; ++uiLoop) {
        NiTObjectArray<NiPointer<NiAVObject> > *pkPool = new NiTObjectArray<NiPointer<NiAVObject> >;
        pkPool->SetSize(m_uiDefaultPoolSize);
        m_kPools.SetAt(uiLoop, pkPool);
    }
}

NiMeshPSysData::NiMeshPSysData() : m_bFillPoolsOnLoad(false), m_uiDefaultPoolSize(0) {}

NiMeshPSysData::~NiMeshPSysData() {
    while (static_cast<int>(m_kPools.GetSize()) > 0)
        delete m_kPools.RemoveEnd();
}

void NiMeshPSysData::ResolveAddedParticles() {
    for (unsigned short us = m_usAddedParticlesBase; us < m_usNumAddedParticles + m_usAddedParticlesBase; ++us) {
        NiAVObject *pkMesh = m_spParticleMeshes->GetAt(us);
        if (pkMesh)
            pkMesh->SetAppCulled(false);
    }
    NiPSysData::ResolveAddedParticles();
}

void NiMeshPSysData::SetNumGenerations(unsigned int uiNumGenerations) {
    unsigned int uiLoop = m_kPools.GetSize();
    if (uiNumGenerations < uiLoop) {
        while (m_kPools.GetSize() > uiNumGenerations)
            delete m_kPools.RemoveEnd();
    } else if (uiNumGenerations > uiLoop) {
        m_kPools.SetSize(uiNumGenerations);
        for (unsigned int i = uiLoop; i < uiNumGenerations; ++i) {
            NiTObjectArray<NiPointer<NiAVObject> > *pkPool = new NiTObjectArray<NiPointer<NiAVObject> >;
            pkPool->SetSize(m_uiDefaultPoolSize);
            m_kPools.SetAt(i, pkPool);
        }
    }
}

NiTObjectArray<NiPointer<NiAVObject> > *NiMeshPSysData::GetPool(unsigned int auiPool) {
    if (auiPool < m_kPools.GetSize())
        return m_kPools.GetAt(auiPool);
    return 0;
}

NiObject *NiMeshPSysData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 183);
    NiMeshPSysData *pkObject = new NiMeshPSysData;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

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

void NiMeshPSysData::LoadBinary(NiStream &kStream) {
    NiPSysData::LoadBinary(kStream);
    if (kStream.GetFileVersion() <= 0xA010000) {
        m_uiDefaultPoolSize = m_usVertices;
        SetNumGenerations(1);
    } else {
        NiStreamLoadBinary(kStream, m_uiDefaultPoolSize);
        unsigned char bFill;
        NiStreamLoadBinary(kStream, bFill);
        m_bFillPoolsOnLoad = bFill != 0;
        unsigned int uiNumGenerations;
        NiStreamLoadBinary(kStream, uiNumGenerations);
        m_kPools.SetSize(uiNumGenerations);
        for (unsigned int uiGenerationPoolSize = 0; uiGenerationPoolSize < uiNumGenerations; ++uiGenerationPoolSize) {
            unsigned int uiLoop;
            NiStreamLoadBinary(kStream, uiLoop);
            if (uiLoop > 0) {
                NiTObjectArray<NiPointer<NiAVObject> > *pkPool = new NiTObjectArray<NiPointer<NiAVObject> >;
                pkPool->SetSize(uiLoop);
                m_kPools.SetAt(uiGenerationPoolSize, pkPool);
            }
        }
    }
    kStream.ReadLinkID();
}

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
