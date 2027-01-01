#include <intrin.h>
#include "gamebryo/corelibs/nianimation/bsrotaccumtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator() : NiTransformInterpolator(0), PrevKeyRot(NiQuaternion::IDENTITY) {
}

BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator() {
}

namespace CreateNS_BSRotAccumTransfInterpolator {

NiObject *Create() {
    return BSRotAccumTransfInterpolator::CreateObject();
}

}  // namespace CreateNS_BSRotAccumTransfInterpolator

void BSRotAccumTransfInterpolator::LoadBinary(NiStream &arStream) {
    NiTransformInterpolator::LoadBinary(arStream);
}

bool BSRotAccumTransfInterpolator::RegisterStreamables(NiStream &arStream) {
    return NiTransformInterpolator::RegisterStreamables(arStream);
}

void BSRotAccumTransfInterpolator::SaveBinary(NiStream &arStream) {
    NiTransformInterpolator::SaveBinary(arStream);
}

bool BSRotAccumTransfInterpolator::IsEqual(NiObject *apObject) {
    return NiTransformInterpolator::IsEqual(apObject);
}

void BSRotAccumTransfInterpolator::CopyMembers(BSRotAccumTransfInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiTransformInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->PrevKeyRot.m_fW = PrevKeyRot.m_fW;
    pkDest->PrevKeyRot.m_fX = PrevKeyRot.m_fX;
    pkDest->PrevKeyRot.m_fY = PrevKeyRot.m_fY;
    pkDest->PrevKeyRot.m_fZ = PrevKeyRot.m_fZ;
}
