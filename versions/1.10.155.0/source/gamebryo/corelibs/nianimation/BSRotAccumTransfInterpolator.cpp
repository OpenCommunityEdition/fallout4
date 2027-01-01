#include "gamebryo/corelibs/nianimation/bsrotaccumtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_BSRotAccumTransfInterpolator {

NiObject * Create() {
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
