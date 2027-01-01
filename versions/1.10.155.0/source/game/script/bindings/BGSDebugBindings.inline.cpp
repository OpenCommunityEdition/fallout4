// The inline functions and templates of headers that the original's compiler wrote out for BGSDebugBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLocAlias;
class __declspec(dllexport) GameVM;
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }
class __declspec(dllexport) UI;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/ui.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/processlists.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsdebugbindings.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSContainer::ForEachResult BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ForEach<GameScript::AliasDumpFunctor>(GameScript::AliasDumpFunctor &);
template void TESQuest::ForEachAlias<GameScript::AliasDumpFunctor>(GameScript::AliasDumpFunctor &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[52]>(char const (&)[52], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[59]>(char const (&)[59], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char[128]>(char const (&)[128], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSTSingletonImplicit<GameScript::LatentPlayerMover>::BSTSingletonImplicit();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::NativeFunction0(char const *, char const *, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSScript::Object *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESQuest *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, BSFixedString const &>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, unsigned int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSScript::Object *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSScript::Object *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, unsigned int>::NativeFunction3(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::NativeLatentFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSingletonImplicit<GameScript::LatentPlayerMover>::~BSTSingletonImplicit();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::~NativeFunction0();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object *>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest *>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, unsigned int>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSScript::Object *>::~NativeFunction2();
template BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, unsigned int>::~NativeFunction3();
template BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, float, BSFixedString const &>::~NativeLatentFunction1();
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::StubHandler<BSFixedString, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::DummyStruct>::CallStub(BSScript::Variable &, BSFixedString (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, unsigned int>::StubHandler<void, BSFixedString const &, unsigned int, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, unsigned int), BSFixedString const &, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSScript::Object *>::StubHandler<void, BSFixedString const &, BSScript::Object *, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSScript::Object *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSScript::Object *), BSFixedString const &, BSScript::Object *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object *>::StubHandler<void, BSScript::Object *, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSScript::Object *), BSScript::Object *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest *>::StubHandler<void, TESQuest *, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, TESQuest *), TESQuest *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::StubHandler<void, bool, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, BSFixedString const &>::StubHandler<bool, BSFixedString const &, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, unsigned int>::StubHandler<bool, BSFixedString const &, BSFixedString const &, unsigned int, 1, BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, void *, BSFixedString const &, BSFixedString const &, unsigned int), BSFixedString const &, BSFixedString const &, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template struct Emit<BSScript::Object * (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSScript::Object *>::ExtractFromVariable>;
template TESQuest * BSScript::TypeTraits<TESQuest *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template struct Emit<BSScript::Object * (*)(const BSScript::StackFrame &, unsigned int, unsigned int, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSScript::Object *>::GetFromStackFrame>;
template TESQuest * BSScript::TypeTraits<TESQuest *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object *>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest *>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSScript::Object *>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BSFixedString const &, BSScript::Object *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::StaticFunctionTag, bool, BSFixedString const &, BSFixedString const &, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template struct Emit<BSScript::TypeInfo (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSScript::Object *>::QTypeInfo>;
template bool BSScript::TypeTraits<TESQuest *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
