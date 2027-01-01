// The inline functions and templates of headers that the original's compiler wrote out for FootIKUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) hkbCharacterSetup;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkbCharacter;

#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/footikutils.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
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

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkSimdFloat32 BSAbs<hkSimdFloat32>(hkSimdFloat32);
template bool BShkbAnimationGraph::GetVariable<NiPoint3A>(BSFixedString const &, NiPoint3A &) const;
template bool BShkbAnimationGraph::GetVariable<hkQuaternionf>(BSFixedString const &, hkQuaternionf &) const;
template void BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>>(AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor> const &) const;
template struct Emit<float (*)(float, float, float), &hkMath::clamp<float, float, float>>;
template AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>::VisithkbGraphFunctor(FootIKUtils::FootIKUtilFunctor &);
template struct EmitConversion<hkRefPtr<hkbCharacterData>, hkbCharacterData *>;
template struct EmitConversion<hkRefPtr<hkbCharacterSetup>, hkbCharacterSetup *>;
template struct EmitConversion<hkRefPtr<hkbFootIkDriverInfo>, hkbFootIkDriverInfo *>;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<FootIKUtils::FootIKUtilFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template hkbCharacterData * hkRefPtr<hkbCharacterData>::val() const;
template hkbCharacterSetup * hkRefPtr<hkbCharacterSetup>::val() const;
template hkbFootIkDriverInfo * hkRefPtr<hkbFootIkDriverInfo>::val() const;
