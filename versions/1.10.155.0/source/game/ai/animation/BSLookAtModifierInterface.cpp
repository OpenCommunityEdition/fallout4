#include "game/ai/animation/bslookatmodifierinterface.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#ifdef BETAVERSION
#include "game/ai/animation/bslookatmodifierinterface.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#endif

namespace BGSAnimationSystemUtils { void TransformTargetLocationToCharacterWorldSpaceHelper(const hkbContext &, hkVector4f &); }

namespace {

#ifdef BETAVERSION
GetCharacterTransformFunctor::GetCharacterTransformFunctor(NiTransform &arCharacterRootTransform) :
                                                           rCharacterRootTransform(arCharacterRootTransform) {}
#endif

}  // namespace

BSLookAtModifierInterface::~BSLookAtModifierInterface() {}

#ifdef BETAVERSION
void BSLookAtModifierInterface::SetShowDebugGeometry(bool aShowDebugGeometry) {
    ShowDebugGeometry = aShowDebugGeometry;
    if (!aShowDebugGeometry) {
        bool bResult = spDebugGeometry && spDebugGeometry->GetParent();
        if (bResult)
            spDebugGeometry->GetParent()->DetachChild(spDebugGeometry);
        spDebugGeometry = 0;
    }
}
#endif

void BSLookAtModifierInterface::TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &arContext, hkVector4f &arLocation) {
    BGSAnimationSystemUtils::TransformTargetLocationToCharacterWorldSpaceHelper(arContext, arLocation);
}
