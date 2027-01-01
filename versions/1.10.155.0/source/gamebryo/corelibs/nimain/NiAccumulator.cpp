#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiAccumulator::NiAccumulator() {
    m_pkCamera = 0;
}

void NiAccumulator::StartAccumulating(const NiCamera *pkCamera) {
    m_pkCamera = pkCamera;
}

void NiAccumulator::FinishAccumulating() {
    m_pkCamera = 0;
}

bool NiAccumulator::IsAccumulating() const {
    return m_pkCamera ? true : false;
}

void NiAccumulator::CopyMembers(NiAccumulator *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
}

void NiAccumulator::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
}

void NiAccumulator::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiAccumulator::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void NiAccumulator::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
}

bool NiAccumulator::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}
