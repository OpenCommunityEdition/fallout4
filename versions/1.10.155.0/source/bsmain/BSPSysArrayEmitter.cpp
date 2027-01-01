#include "bscore/bsrandom.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspsysarrayemitter.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

const BSFixedString PArrayPoint::TagS("PAP");

NiObject *PArrayPoint::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void PArrayPoint::CopyMembers(PArrayPoint *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
}

NiObject *PArrayPoint::CreateObject() {
    PArrayPoint *pap = new PArrayPoint;
    pap->SetName(BSFixedString::QEmptyString());
    return pap;
}

BSPSysArrayEmitter::BSPSysArrayEmitter(const char *apName, NiAVObject *apEmitter, BSPSysArrayEmitter::PARTICLEARRAYTYPE aeType,
    float afSpeed, float afSpeedV, float afDeclination, float afDeclinationV, float afPlanarAngle, float afPlanarAngleV,
    NiColorA aInitialColor, float afInitialRadius, float afLifeSpan, float afLifeSpanV, float afRadiusV) : NiPSysVolumeEmitter(apName,
    apEmitter, afSpeed, afSpeedV, afDeclination, afDeclinationV, afPlanarAngle, afPlanarAngleV, aInitialColor, afInitialRadius,
    afLifeSpan, afLifeSpanV, afRadiusV), eType(aeType), aObjects(0, 1) {
    SetupArray();
}

BSPSysArrayEmitter::BSPSysArrayEmitter() : eType(PAT_NODES) {}

void BSPSysArrayEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform &arTransform, NiPoint3 &arPoint3, NiPoint3 &arPoint32) {
    GetAPoint(arPoint3, arPoint32);
}

NiObject *BSPSysArrayEmitter::CreateClone(NiCloningProcess &arCloneData) {
    BSPSysArrayEmitter *pPSysArrayEmitter = new BSPSysArrayEmitter;
    CopyMembers(pPSysArrayEmitter, arCloneData);
    return pPSysArrayEmitter;
}

void BSPSysArrayEmitter::CopyMembers(BSPSysArrayEmitter *apDest, NiCloningProcess &arCloneData) {
    NiPSysVolumeEmitter::CopyMembers(apDest, arCloneData);
    unsigned int I = aObjects.GetSize();
    if (I) {
        apDest->aObjects.SetSize(I);
        do {
            --I;
            apDest->aObjects.SetAt(I, aObjects.GetAt(I));
        } while (I);
    }
}

namespace CreateNS_BSPSysArrayEmitter {

NiObject *Create() {
    return BSPSysArrayEmitter::CreateObject();
}

}  // namespace CreateNS_BSPSysArrayEmitter

void BSPSysArrayEmitter::LoadBinary(NiStream &arStream) {
    NiPSysVolumeEmitter::LoadBinary(arStream);
}

void BSPSysArrayEmitter::LinkObject(NiStream &arStream) {
    NiPSysVolumeEmitter::LinkObject(arStream);
}

void BSPSysArrayEmitter::PostLinkObject(NiStream &arStream) {
    SetupArray();
    NiObject::PostLinkObject(arStream);
}

bool BSPSysArrayEmitter::RegisterStreamables(NiStream &arStream) {
    return NiPSysVolumeEmitter::RegisterStreamables(arStream);
}

void BSPSysArrayEmitter::SaveBinary(NiStream &arStream) {
    NiPSysVolumeEmitter::SaveBinary(arStream);
}

bool BSPSysArrayEmitter::IsEqual(NiObject *apObject) {
    return NiPSysVolumeEmitter::IsEqual(apObject);
}

void BSPSysArrayEmitter::GetAPoint(NiPoint3 &arPos, NiPoint3 &arVel) {
    unsigned int uitotal = aObjects.GetSize();
    NiAVObject *pobj;
    if (uitotal) {
        float fraction = NiUnitRandom();
        unsigned int uirandIndex = static_cast<unsigned int>(fraction * uitotal);
        if (uirandIndex == uitotal)
            --uirandIndex;
        pobj = aObjects.GetAt(uirandIndex);
    } else {
        pobj = 0;
    }
    if (eType)
        GetPointFromObject(pobj, arPos, arVel);
    else
        arPos = NiPoint3::ZERO;
}

void BSPSysArrayEmitter::GetPointFromGeometry(NiAVObject *pObject, NiPoint3 &arPos, NiPoint3 &arVel) {
    arPos = NiPoint3::ZERO;
}

void BSPSysArrayEmitter::SetEmitterObj(NiAVObject *apEmitter) {
    m_pkEmitterObj = apEmitter;
    SetupArray();
}
