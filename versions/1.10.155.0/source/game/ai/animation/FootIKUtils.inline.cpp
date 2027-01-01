// The inline functions and templates of headers that the original's compiler wrote out for FootIKUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) hkbCharacterSetup;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkbCharacter;

#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/footikutils.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/animationsystemutils_visitor.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BShkbAnimationGraph::GetVariable<NiPoint3A>(BSFixedString const &, NiPoint3A &) const;
template bool BShkbAnimationGraph::GetVariable<hkQuaternionf>(BSFixedString const &, hkQuaternionf &) const;
template void BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>>(AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor> const &) const;
template struct Emit<float (*)(float, float, float), &hkMath::clamp<float, float, float>>;
template AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>::VisithkbGraphFunctor(FootIKUtils::FootIKUtilFunctor &);
template hkRefPtr<hkbCharacterData>::operator hkbCharacterData *() const;
template hkRefPtr<hkbCharacterSetup>::operator hkbCharacterSetup *() const;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template hkbCharacterData * hkRefPtr<hkbCharacterData>::val() const;
template hkbCharacterSetup * hkRefPtr<hkbCharacterSetup>::val() const;
template hkbFootIkDriverInfo * hkRefPtr<hkbFootIkDriverInfo>::val() const;
