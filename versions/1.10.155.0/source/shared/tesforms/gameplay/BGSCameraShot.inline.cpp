// The inline functions and templates of headers that the original's compiler wrote out for BGSCameraShot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBound;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSCameraShot;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) NiPoint3A;

#include "bsanimation/bsanimationgraphmanager.h"
#include "game/ai/camera/playercamera.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPoseAABBFunctor>(RagdollSystemUtils::GetRagdollPoseAABBFunctor &);
template ConcreteFormFactory<BGSCameraShot, 99>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory<BGSCameraShot, 99>();
template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::~ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>();
template NiPointer<NiTransformData>::operator NiTransformData *() const;
template NiTransformData * NiPointer<NiTransformData>::operator->() const;
template TESForm * ConcreteFormFactory<BGSCameraShot, 99>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSCameraShot, 99>::GetFormID() const;
template char const * ConcreteFormFactory<BGSCameraShot, 99>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::GetObjectType() const;
