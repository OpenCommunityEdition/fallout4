#include "gamebryo/corelibs/nianimation/bsblendtreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() {
    fCurrLerp = 0.0f;
}

BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator() {
}

namespace CreateNS_BSBlendTreadTransfInterpolator {

NiObject * Create() {
    return BSBlendTreadTransfInterpolator::CreateObject();
}

}  // namespace CreateNS_BSBlendTreadTransfInterpolator

void BSBlendTreadTransfInterpolator::LoadBinary(NiStream &arStream) {
    NiBlendInterpolator::LoadBinary(arStream);
}

void BSBlendTreadTransfInterpolator::LinkObject(NiStream &arStream) {
    NiBlendInterpolator::LinkObject(arStream);
}

bool BSBlendTreadTransfInterpolator::RegisterStreamables(NiStream &arStream) {
    return NiBlendInterpolator::RegisterStreamables(arStream);
}

void BSBlendTreadTransfInterpolator::SaveBinary(NiStream &arStream) {
    NiBlendInterpolator::SaveBinary(arStream);
}

bool BSBlendTreadTransfInterpolator::IsEqual(NiObject *apObject) {
    return NiBlendInterpolator::IsEqual(apObject);
}

bool BSBlendTreadTransfInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
    bool bReturnValue = false;
    if (m_ucInterpCount == 1) {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    } else if (m_ucInterpCount > 0) {
        ComputeNormalizedWeights();
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    m_fLastTime = fTime;
    return bReturnValue;
}
