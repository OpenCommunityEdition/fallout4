// The inline functions and templates of headers that the original's compiler wrote out for BGSCameraShot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) NiTransformData;
class __declspec(dllexport) NiTransformInterpolator;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) NiPoint3A;

#include "bsmain/bsspring.h"
#include "game/ai/camera/playercamera.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template ConcreteFormFactory<BGSCameraShot, 99>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::ConcreteObjectFormFactory(char const *);
template BSSpring::SpringState<float>::SpringState();
template BSSpring::SpringState<NiPoint3>::SpringState();
template ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::~ConcreteObjectFormFactory();
template NiPointer<NiTransformData>::operator NiTransformData *() const;
template TESForm * ConcreteFormFactory<BGSCameraShot, 99>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSCameraShot, 99>::GetFormID() const;
template char const * ConcreteFormFactory<BGSCameraShot, 99>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectType() const;
template struct Emit<void (BSSpring::SpringState<float>::*)(), &BSSpring::SpringState<float>::Reset>;
template struct Emit<void (BSSpring::SpringState<NiPoint3>::*)(), &BSSpring::SpringState<NiPoint3>::Reset>;
template void BSSpring::SpringState<float>::Simulate(float, float const &);
template void BSSpring::SpringState<NiPoint3>::Simulate(float, NiPoint3 const &);
