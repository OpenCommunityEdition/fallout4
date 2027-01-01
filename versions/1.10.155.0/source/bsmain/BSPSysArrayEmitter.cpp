#include "bscore/memorymanager.h"
#include "bsmain/bspsysarrayemitter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

NiObject *PArrayPoint::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void PArrayPoint::CopyMembers(PArrayPoint *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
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

void BSPSysArrayEmitter::GetPointFromGeometry(NiAVObject *pObject, NiPoint3 &arPos, NiPoint3 &arVel) {
    arPos = NiPoint3::ZERO;
}

void BSPSysArrayEmitter::SetEmitterObj(NiAVObject *apEmitter) {
    m_pkEmitterObj = apEmitter;
    SetupArray();
}
