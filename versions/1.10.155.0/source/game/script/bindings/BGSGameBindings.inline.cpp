// The inline functions and templates of headers that the original's compiler wrote out for BGSGameBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsPlayBinkMenu { struct __declspec(dllexport) InitData; }
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) ImageSpaceEffectHDR;
class __declspec(dllexport) BSAwardsSystemUtility;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bsawardssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/playbinkmenu.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsgamebindings.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_ActorValueInfo)(const ActorValueInfo *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<ActorValueInfo>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
void (*pBSScript_Internal_BindCObject_ActorValueInfo)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const ActorValueInfo *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<ActorValueInfo>;
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::PlayBinkFunctor *);
template unsigned int AddUnique<Actor *, BSScrapArrayAllocator>(BSTArray<Actor *, BSScrapArrayAllocator> &, Actor *const &);
template unsigned int Find<Actor *, ArrayEqualFunctor<Actor *, Actor *>, BSScrapArrayAllocator, Actor *>(BSTArray<Actor *, BSScrapArrayAllocator> const &, Actor *const &, unsigned int, ArrayEqualFunctor<Actor *, Actor *> const &);
template unsigned int Find<Actor *, BSScrapArrayAllocator, Actor *>(BSTArray<Actor *, BSScrapArrayAllocator> const &, Actor *const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[6]>(char const (&)[6], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[66]>(char const (&)[66], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[72]>(char const (&)[72], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStorageDefs::ErrorCode BSStorage::Read<bool>(bool &) const;
template BSScrapArray<TESBoundObject *>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<Actor>>::BSScrapArray();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::BSTArray();
template GameScript::ConcreteDelayFunctorFactory<GameScript::PlayBinkFunctor, 25>::ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::NativeFunction0(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::NativeFunction0(char const *, char const *, float (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, Actor *>::NativeFunction0(char const *, char const *, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESObjectREFR *>::NativeFunction0(char const *, char const *, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, ActorValueInfo const *>::NativeFunction0(char const *, char const *, ActorValueInfo const * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSScript::ArrayWrapper<Actor *>>::NativeFunction0(char const *, char const *, BSScript::ArrayWrapper<Actor *> (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, BSFixedString const &>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, unsigned int, unsigned int>::NativeFunction1(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::NativeFunction1(char const *, char const *, float (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESForm *, int>::NativeFunction1(char const *, char const *, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, void *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, BSFixedString const &>::NativeFunction1(char const *, char const *, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, unsigned int>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, Actor *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, TESForm *, unsigned int, BSFixedString const &>::NativeFunction2(char const *, char const *, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BGSSoundDescriptorForm *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BGSSoundDescriptorForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, ActorValueInfo *, unsigned int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, ActorValueInfo *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot *, TESObjectREFR *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BGSCameraShot *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, bool, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, float, float, float>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, TESObjectREFR *, float, float>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESObjectREFR *, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, bool, bool, bool>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction4<BSScript::StaticFunctionTag, Actor *, float, float, float, float>::NativeFunction4(char const *, char const *, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, void *, float, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, BGSListForm *, float, float, float, float>::NativeFunction5(char const *, char const *, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, void *, BGSListForm *, float, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::NativeFunction5(char const *, char const *, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESForm *, float, float, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *>::NativeFunction5(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, bool, bool, float, float, bool>::NativeFunction5(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool, bool, float, float, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction6<BSScript::StaticFunctionTag, bool, BSFixedString const &, bool, bool, bool, bool, bool>::NativeFunction6(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, bool, bool, bool, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction6<BSScript::StaticFunctionTag, void, BSFixedString const &, bool, bool, bool, bool, bool>::NativeLatentFunction6(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, bool, bool, bool, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template GameScript::ConcreteDelayFunctorFactory<GameScript::PlayBinkFunctor, 25>::~ConcreteDelayFunctorFactory();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, Actor *>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESObjectREFR *>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, ActorValueInfo const *>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSScript::ArrayWrapper<Actor *>>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::~NativeFunction0();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, unsigned int, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESForm *, int>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor *>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::~NativeFunction1();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, TESForm *, unsigned int, BSFixedString const &>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, int>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, float>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BGSSoundDescriptorForm *>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, ActorValueInfo *, unsigned int>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, bool, bool>::~NativeFunction2();
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, float, float, float>::~NativeFunction3();
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, TESObjectREFR *, float, float>::~NativeFunction3();
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, bool, bool, bool>::~NativeFunction3();
template BSScript::NativeFunction4<BSScript::StaticFunctionTag, Actor *, float, float, float, float>::~NativeFunction4();
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, BGSListForm *, float, float, float, float>::~NativeFunction5();
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::~NativeFunction5();
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *>::~NativeFunction5();
template BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, bool, bool, float, float, bool>::~NativeFunction5();
template BSScript::NativeFunction6<BSScript::StaticFunctionTag, bool, BSFixedString const &, bool, bool, bool, bool, bool>::~NativeFunction6();
template BSScript::NativeLatentFunction6<BSScript::StaticFunctionTag, void, BSFixedString const &, bool, bool, bool, bool, bool>::~NativeLatentFunction6();
template bool ArrayEqualFunctor<Actor *, Actor *>::operator()(Actor *const &, Actor *const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::StubHandler<int, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, BSFixedString const &>::StubHandler<int, BSFixedString const &, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, unsigned int, unsigned int>::StubHandler<unsigned int, unsigned int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, unsigned int, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::StubHandler<float, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::DummyStruct>::CallStub(BSScript::Variable &, float (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::StubHandler<float, BSFixedString const &, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, float (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, Actor *>::StubHandler<Actor *, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction4<BSScript::StaticFunctionTag, Actor *, float, float, float, float>::StubHandler<Actor *, float, float, float, float, 1, BSScript::NativeFunction4<BSScript::StaticFunctionTag, Actor *, float, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, void *, float, float, float, float), float, float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESForm *, int>::StubHandler<TESForm *, int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESForm *, int>::DummyStruct>::CallStub(BSScript::Variable &, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, void *, int), int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, TESForm *, unsigned int, BSFixedString const &>::StubHandler<TESForm *, unsigned int, BSFixedString const &, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, TESForm *, unsigned int, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, BSFixedString const &), unsigned int, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESObjectREFR *>::StubHandler<TESObjectREFR *, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, BGSListForm *, float, float, float, float>::StubHandler<TESObjectREFR *, BGSListForm *, float, float, float, float, 1, BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, BGSListForm *, float, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, void *, BGSListForm *, float, float, float, float), BGSListForm *, float, float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::StubHandler<TESObjectREFR *, TESForm *, float, float, float, float, 1, BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESForm *, float, float, float, float), TESForm *, float, float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, ActorValueInfo const *>::StubHandler<ActorValueInfo const *, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, ActorValueInfo const *>::DummyStruct>::CallStub(BSScript::Variable &, ActorValueInfo const * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSScript::ArrayWrapper<Actor *>>::StubHandler<BSScript::ArrayWrapper<Actor *>, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSScript::ArrayWrapper<Actor *>>::DummyStruct>::CallStub(BSScript::Variable &, BSScript::ArrayWrapper<Actor *> (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, BSFixedString const &>::StubHandler<BSFixedString, BSFixedString const &, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, int>::StubHandler<void, BSFixedString const &, int, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, int), BSFixedString const &, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, float>::StubHandler<void, BSFixedString const &, float, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, float), BSFixedString const &, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BGSSoundDescriptorForm *>::StubHandler<void, BSFixedString const &, BGSSoundDescriptorForm *, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BGSSoundDescriptorForm *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BGSSoundDescriptorForm *), BSFixedString const &, BGSSoundDescriptorForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::StubHandler<void, int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, int), int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, unsigned int>::StubHandler<void, unsigned int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::StubHandler<void, unsigned int, bool, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, bool), unsigned int, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::StubHandler<void, float, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, float, float, float>::StubHandler<void, float, float, float, 1, BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, float, float, float), float, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor *>::StubHandler<void, Actor *, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, Actor *), Actor *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, ActorValueInfo *, unsigned int>::StubHandler<void, ActorValueInfo *, unsigned int, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, ActorValueInfo *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, ActorValueInfo *, unsigned int), ActorValueInfo *, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot *, TESObjectREFR *>::StubHandler<void, BGSCameraShot *, TESObjectREFR *, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BGSCameraShot *, TESObjectREFR *), BGSCameraShot *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *, 1, BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *), TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, TESObjectREFR *, float, float>::StubHandler<void, TESObjectREFR *, float, float, 1, BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, TESObjectREFR *, float, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESObjectREFR *, float, float), TESObjectREFR *, float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, bool, bool>::StubHandler<void, bool, bool, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool, bool), bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, bool, bool, float, float, bool>::StubHandler<void, bool, bool, float, float, bool, 1, BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, bool, bool, float, float, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool, bool, float, float, bool), bool, bool, float, float, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, bool, bool, bool>::StubHandler<void, bool, bool, bool, 1, BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, bool, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool, bool, bool), bool, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::StubHandler<bool, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction6<BSScript::StaticFunctionTag, bool, BSFixedString const &, bool, bool, bool, bool, bool>::StubHandler<bool, BSFixedString const &, bool, bool, bool, bool, bool, 1, BSScript::NativeFunction6<BSScript::StaticFunctionTag, bool, BSFixedString const &, bool, bool, bool, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, bool, bool, bool, bool, bool), BSFixedString const &, bool, bool, bool, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::StubHandler<bool, float, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<TESForm *>::CreateVarFromValue(TESForm *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<ActorValueInfo const *>::CreateVarFromValue(ActorValueInfo const *, BSScript::IVirtualMachine &);
template ActorValueInfo * BSScript::TypeTraits<ActorValueInfo *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSCameraShot * BSScript::TypeTraits<BGSCameraShot *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSListForm * BSScript::TypeTraits<BGSListForm *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSSoundDescriptorForm * BSScript::TypeTraits<BGSSoundDescriptorForm *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template ActorValueInfo * BSScript::TypeTraits<ActorValueInfo *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSCameraShot * BSScript::TypeTraits<BGSCameraShot *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSListForm * BSScript::TypeTraits<BGSListForm *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template BGSSoundDescriptorForm * BSScript::TypeTraits<BGSSoundDescriptorForm *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::PlayBinkFunctor, 25>::GetFunctorType() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, Actor *>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, ActorValueInfo const *>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSScript::ArrayWrapper<Actor *>>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, unsigned int, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESForm *, int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor *>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, TESForm *, unsigned int, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, float>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BGSSoundDescriptorForm *>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, ActorValueInfo *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, TESObjectREFR *, float, float>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, bool, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction4<BSScript::StaticFunctionTag, Actor *, float, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, BGSListForm *, float, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, bool, bool, float, float, bool>::HasStub() const;
template bool BSScript::NativeFunction6<BSScript::StaticFunctionTag, bool, BSFixedString const &, bool, bool, bool, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, ActorValueInfo const *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSScript::ArrayWrapper<Actor *>>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, unsigned int, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESForm *, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, TESForm *, unsigned int, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BGSSoundDescriptorForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, ActorValueInfo *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, TESObjectREFR *, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, void, bool, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction4<BSScript::StaticFunctionTag, Actor *, float, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, BGSListForm *, float, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, void, TESObjectREFR *, unsigned int, TESObjectREFR *, TESObjectREFR *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction6<BSScript::StaticFunctionTag, bool, BSFixedString const &, bool, bool, bool, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<ActorValueInfo *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSCameraShot *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSListForm *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSSoundDescriptorForm *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<ActorValueInfo const *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<ActorValueInfo *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSCameraShot *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSListForm *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSSoundDescriptorForm *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
