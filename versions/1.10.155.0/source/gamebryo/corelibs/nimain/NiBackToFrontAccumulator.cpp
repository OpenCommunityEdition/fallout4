#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"

NiBackToFrontAccumulator::NiBackToFrontAccumulator() : m_iNumItems(0), m_iMaxItems(0), m_ppkItems(0), m_pfDepths(0), m_iCurrItem(0) {
}

void NiBackToFrontAccumulator::FinishAccumulating() {
}

void NiBackToFrontAccumulator::CopyMembers(NiBackToFrontAccumulator *pkDest, NiCloningProcess &kCloning) {
    NiAccumulator::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiBackToFrontAccumulator {

NiObject *Create() {
    return NiBackToFrontAccumulator::CreateObject();
}

}  // namespace CreateNS_NiBackToFrontAccumulator

void NiBackToFrontAccumulator::LoadBinary(NiStream &kStream) {
    NiAccumulator::LoadBinary(kStream);
}

void NiBackToFrontAccumulator::LinkObject(NiStream &kStream) {
    NiAccumulator::LinkObject(kStream);
}

bool NiBackToFrontAccumulator::RegisterStreamables(NiStream &kStream) {
    return NiAccumulator::RegisterStreamables(kStream);
}

void NiBackToFrontAccumulator::SaveBinary(NiStream &kStream) {
    NiAccumulator::SaveBinary(kStream);
}

bool NiBackToFrontAccumulator::IsEqual(NiObject *pkObject) {
    bool bResult = NiAccumulator::IsEqual(pkObject);
    return bResult != false;
}
