// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSKeywordBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) QuestCallbackMgr; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSScript::NativeFunction5<BGSKeyword, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::NativeFunction5(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSKeyword *, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::NativeFunction5(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSKeyword *, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::NativeLatentFunction5(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSKeyword *, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction5<BGSKeyword, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::~NativeFunction5();
template BSScript::NativeFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::~NativeFunction5();
template BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::~NativeLatentFunction5();
template bool BSScript::NativeFunction5<BGSKeyword, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::StubHandler<void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int, 0, BSScript::NativeFunction5<BGSKeyword, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSKeyword *, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int), BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::StubHandler<bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int, 0, BSScript::NativeFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSKeyword *, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int), BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSLocation * BSScript::TypeTraits<BGSLocation *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSLocation * BSScript::TypeTraits<BGSLocation *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction5<BGSKeyword, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::HasStub() const;
template bool BSScript::SelfTraits<BGSKeyword>::IsValid(BGSKeyword *&);
template bool BSScript::NativeFunction5<BGSKeyword, void, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction5<BGSKeyword, bool, BGSLocation *, TESObjectREFR *, TESObjectREFR *, unsigned int, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<BGSLocation *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSLocation *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSKeyword * BSScript::SelfTraits<BGSKeyword>::TypeToPointer(BGSKeyword *&);
