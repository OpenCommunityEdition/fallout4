#include <intrin.h>
#include <math.h>
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiParticles::NiParticles(NiParticlesData *pModelData) {
    m_spModelData = 0;
    sFarFadeBegin = 0;
    sFarFadeEnd = 0;
    sNearFadeBegin = 0;
    sNearFadeEnd = 0;
    m_spModelData = pModelData;
    m_uFlags.SetBit(true, 0x400000000);
    ucType = 1;
    SetVertexDesc(0x840200002000031);
}

NiParticles::NiParticles() {
    m_spModelData = 0;
    sFarFadeBegin = 0;
    sFarFadeEnd = 0;
    sNearFadeBegin = 0;
    sNearFadeEnd = 0;
    m_uFlags.SetBit(true, 0x400000000);
    ucType = 1;
    SetVertexDesc(0x840200002000031);
}

NiParticles::~NiParticles() {
    if (QRendererData()) {
        IRendererResourceManager::pInstance->DecRefParticleShape(QRendererData());
        SetRendererData(0);
    }
}

void NiParticles::CopyMembers(NiParticles *pDest, NiCloningProcess &kCloning) {
    BSGeometry::CopyMembers(pDest, kCloning);
    pDest->sFarFadeBegin = sFarFadeBegin;
    pDest->sFarFadeEnd = sFarFadeEnd;
    pDest->sNearFadeBegin = sNearFadeBegin;
    pDest->sNearFadeEnd = sNearFadeEnd;
    if (pDest->QRendererData())
        IRendererResourceManager::pInstance->DecRefParticleShape(pDest->QRendererData());
    if (QRendererData()) {
        IRendererResourceManager::pInstance->IncRefParticleShape(QRendererData());
        pDest->SetRendererData(QRendererData());
    }
}

namespace CreateNS_NiParticles {

NiObject *Create() {
    return NiParticles::CreateObject();
}

}  // namespace CreateNS_NiParticles

void NiParticles::LoadBinary(NiStream &stream) {
    if (stream.m_BSStreamHeader.uiVersion < 100) {
        NiGeometry geom;
        geom.LoadBinary(stream);
        CopyTransforms(&geom);
        SetName(geom.GetName());
        NiCollisionObject *ptmp = geom.GetCollisionObject();
        NiCollisionObject *previous = GetCollisionObject();
        m_spCollisionObject = ptmp;
        NiCollisionObject *current = GetCollisionObject();
        if (current && current->GetSceneGraphObject() != this)
            current->SetSceneGraphObject(this);
        SetFlags(geom.QFlags());
    } else {
        BSGeometry::LoadBinary(stream);
    }
    if (stream.m_BSStreamHeader.uiVersion >= 73) {
        NiBinaryStream *pBinaryStream = &stream.Istr();
        NiStreamLoadBinary(stream, sFarFadeBegin);
        pBinaryStream = &stream.Istr();
        NiStreamLoadBinary(stream, sFarFadeEnd);
        pBinaryStream = &stream.Istr();
        NiStreamLoadBinary(stream, sNearFadeBegin);
        pBinaryStream = &stream.Istr();
        NiStreamLoadBinary(stream, sNearFadeEnd);
    }
    if (stream.m_BSStreamHeader.uiVersion >= 101)
        stream.ReadLinkID();
}

bool NiParticles::RegisterStreamables(NiStream &stream) {
    m_spModelData->RegisterStreamables(stream);
    return BSGeometry::RegisterStreamables(stream);
}

void NiParticles::SaveBinary(NiStream &stream) {
    BSGeometry::SaveBinary(stream);
    NiStreamSaveBinary(stream, sFarFadeBegin);
    NiStreamSaveBinary(stream, sFarFadeEnd);
    NiStreamSaveBinary(stream, sNearFadeBegin);
    NiStreamSaveBinary(stream, sNearFadeEnd);
    stream.SaveLinkID(m_spModelData);
}

bool NiParticles::IsEqual(NiObject *pObject) {
    return BSGeometry::IsEqual(pObject);
}

void NiParticles::RecordParticleUpdate(unsigned int auiUpdateCount) {
    if (auiUpdateCount) {
        unsigned int uiPrevCount;
        do {
            uiPrevCount = uiParticlesUpdatedThisFrameS;
        } while (BSAtomicCompareExchange(reinterpret_cast<int *>(&uiParticlesUpdatedThisFrameS), uiPrevCount,
            uiPrevCount + auiUpdateCount) != uiPrevCount);
    }
}

void NiParticles::UpdateGlobalEmissionScale(unsigned int uiMaxDesiredParticles) {
    long accumulatedCount = BSAtomicAssign(uiParticlesUpdatedThisFrameS, 0);
    if (accumulatedCount > uiMaxDesiredParticles) {
        float ratio = static_cast<float>(uiMaxDesiredParticles) / static_cast<unsigned int>(accumulatedCount);
        fGlobalEmissionScaleS = ratio * ratio;
    } else {
        fGlobalEmissionScaleS = 1.0f;
    }
}

NiParticles *NiParticles::IsParticlesGeom() {
    return this;
}

float NiParticles::ComputeParticleDistanceFadeSettings(const NiPoint3 &aCameraPos, const NiPoint3 &aParticlePos) const {
    float fDX = aCameraPos.x - aParticlePos.x;
    float fDY = aCameraPos.y - aParticlePos.y;
    float fDZ = aCameraPos.z - aParticlePos.z;
    float fDistanceSq = fDX * fDX;
    fDistanceSq += fDY * fDY;
    fDistanceSq += fDZ * fDZ;
    float fDistance = sqrtf(fDistanceSq);
    float fFarFadeBegin = sFarFadeBegin;
    float fFarFadeEnd = sFarFadeEnd;
    float fNearFadeBegin = sNearFadeBegin;
    float fNearFadeEnd = sNearFadeEnd;
    float fFade = 1.0f;
    if ((fDistance >= fFarFadeBegin && fFarFadeEnd > 0.0f) || !(fDistance > fNearFadeEnd)) {
        fFade = 0.0f;
    } else if (fDistance >= fFarFadeEnd && fFarFadeEnd > 0.0f) {
        fFade -= (fDistance - fFarFadeEnd) / (fFarFadeBegin - fFarFadeEnd);
    } else if (!(fDistance > fNearFadeBegin))
        fFade = (fDistance - fNearFadeEnd) / (fNearFadeBegin - fNearFadeEnd);
    return fFade;
}
