#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/bsblendtreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() {
    fCurrLerp = 0.0f;
}

BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator() {
}

NiObject *BSBlendTreadTransfInterpolator::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    return new BSBlendTreadTransfInterpolator;
}

namespace CreateNS_BSBlendTreadTransfInterpolator {

NiObject *Create() {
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

NiObject *BSBlendTreadTransfInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext6(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    BSBlendTreadTransfInterpolator *pkObject = new BSBlendTreadTransfInterpolator;
    NiBlendInterpolator::CopyMembers(pkObject, kCloning);
    pkObject->fCurrLerp = fCurrLerp;
    return pkObject;
}

void BSBlendTreadTransfInterpolator::CopyMembers(BSBlendTreadTransfInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->fCurrLerp = fCurrLerp;
}

bool BSBlendTreadTransfInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsTransformValueSupported();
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
