#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

#undef BS_FILE
#define BS_FILE "NiAlphaAccumulator.cpp"

NiAlphaAccumulator::NiAlphaAccumulator() : m_bObserveNoSortHint(true), m_bSortByClosestPoint(false), m_bInterfaceSort(false) {}

NiAlphaAccumulator::~NiAlphaAccumulator() {}

void NiAlphaAccumulator::RegisterObjectArray(NiVisibleArray &kArray) {}

bool NiAlphaAccumulator::RegisterObject(BSGeometry *apGeometry) {
    return false;
}

NiObject *NiAlphaAccumulator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 47);
    NiAlphaAccumulator *pkObject = new NiAlphaAccumulator;
    NiBackToFrontAccumulator::CopyMembers(pkObject, kCloning);
    pkObject->m_bObserveNoSortHint = m_bObserveNoSortHint;
    pkObject->m_bSortByClosestPoint = m_bSortByClosestPoint;
    return pkObject;
}

void NiAlphaAccumulator::CopyMembers(NiAlphaAccumulator *pkDest, NiCloningProcess &kCloning) {
    NiBackToFrontAccumulator::CopyMembers(pkDest, kCloning);
    pkDest->m_bObserveNoSortHint = m_bObserveNoSortHint;
    pkDest->m_bSortByClosestPoint = m_bSortByClosestPoint;
}

namespace CreateNS_NiAlphaAccumulator {

NiObject *Create() {
    return NiAlphaAccumulator::CreateObject();
}

}  // namespace CreateNS_NiAlphaAccumulator

void NiAlphaAccumulator::LoadBinary(NiStream &kStream) {
    NiBackToFrontAccumulator::LoadBinary(kStream);
}

void NiAlphaAccumulator::LinkObject(NiStream &kStream) {
    NiBackToFrontAccumulator::LinkObject(kStream);
}

bool NiAlphaAccumulator::RegisterStreamables(NiStream &kStream) {
    return NiBackToFrontAccumulator::RegisterStreamables(kStream);
}

void NiAlphaAccumulator::SaveBinary(NiStream &kStream) {
    NiBackToFrontAccumulator::SaveBinary(kStream);
}

bool NiAlphaAccumulator::IsEqual(NiObject *pkObject) {
    bool bResult = NiBackToFrontAccumulator::IsEqual(pkObject);
    return bResult != false;
}
