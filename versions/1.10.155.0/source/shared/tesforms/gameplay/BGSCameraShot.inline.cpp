// The inline functions and templates of headers that the original's compiler wrote out for BGSCameraShot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) GetRagdollPoseAABBFunctor; }
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) NiTransformData;
class __declspec(dllexport) NiTransformInterpolator;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) hkAabb;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsspring.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "bsmain/bspointerhandle.h"
#include "shared/tesforms/gameplay/bgscamerashot.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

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

template bool BSIsBetween<float>(float, float, float);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPoseAABBFunctor>(RagdollSystemUtils::GetRagdollPoseAABBFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPoseAABBFunctor>(RagdollSystemUtils::GetRagdollPoseAABBFunctor &);
template ConcreteFormFactory<BGSCameraShot, 99>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::ConcreteObjectFormFactory(char const *);
template BSSpring::SpringState<float>::SpringState();
template BSSpring::SpringState<NiPoint3>::SpringState();
template ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::~ConcreteObjectFormFactory();
template struct EmitConversion<NiPointer<NiTransformData>, NiTransformData *>;
template NiTransformData * NiPointer<NiTransformData>::operator->() const;
template TESForm * ConcreteFormFactory<BGSCameraShot, 99>::Create();
template struct Emit<float (*)(float, float, float), &FLerp01>;
template ENUM_FORM_ID ConcreteFormFactory<BGSCameraShot, 99>::GetFormID() const;
template char const * ConcreteFormFactory<BGSCameraShot, 99>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectType() const;
template struct Emit<void (BSSpring::SpringState<float>::*)(), &BSSpring::SpringState<float>::Reset>;
template struct Emit<void (BSSpring::SpringState<NiPoint3>::*)(), &BSSpring::SpringState<NiPoint3>::Reset>;
template void BSSpring::SpringState<float>::Simulate(float, float const &);
template void BSSpring::SpringState<NiPoint3>::Simulate(float, NiPoint3 const &);
template struct Emit<float (*)(float), &exp>;
