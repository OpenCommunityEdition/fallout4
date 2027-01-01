#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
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

#undef BS_FILE
#define BS_FILE "BSRotAccumTransfInterpolator.cpp"

BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator() : NiTransformInterpolator(0), PrevKeyRot(NiQuaternion::IDENTITY) {}

BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator() {
}

NiObject *BSRotAccumTransfInterpolator::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 54);
    return new BSRotAccumTransfInterpolator;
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

NiObject *BSRotAccumTransfInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 120);
    BSRotAccumTransfInterpolator *pkObject = new BSRotAccumTransfInterpolator;
    NiTransformInterpolator::CopyMembers(pkObject, kCloning);
    pkObject->PrevKeyRot = PrevKeyRot;
    return pkObject;
}

void BSRotAccumTransfInterpolator::CopyMembers(BSRotAccumTransfInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiTransformInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->PrevKeyRot = PrevKeyRot;
}
