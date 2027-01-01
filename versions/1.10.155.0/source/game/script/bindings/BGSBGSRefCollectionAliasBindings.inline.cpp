// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSRefCollectionAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSRefCollectionAlias, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR *>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSRefCollectionAlias, TESObjectREFR *, unsigned int>::NativeFunction1(char const *, char const *, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<BGSRefCollectionAlias, void>::~NativeFunction0();
template BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction1<BGSRefCollectionAlias, TESObjectREFR *, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR *>::~NativeFunction1();
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR *>::StubHandler<int, TESObjectREFR *, 0, BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, TESObjectREFR *, unsigned int>::StubHandler<TESObjectREFR *, unsigned int, 0, BSScript::NativeFunction1<BGSRefCollectionAlias, TESObjectREFR *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSRefCollectionAlias, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSRefCollectionAlias, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, 0, BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefCollectionAlias *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSRefCollectionAlias * BSScript::TypeTraits<BGSRefCollectionAlias *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<BGSRefCollectionAlias, void>::HasStub() const;
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, TESObjectREFR *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR *>::HasStub() const;
template bool BSScript::SelfTraits<BGSRefCollectionAlias>::IsValid(BGSRefCollectionAlias *&);
template bool BSScript::NativeFunction0<BGSRefCollectionAlias, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSRefCollectionAlias, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, int, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, TESObjectREFR *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSRefCollectionAlias, void, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSRefCollectionAlias *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSRefCollectionAlias * BSScript::SelfTraits<BGSRefCollectionAlias>::TypeToPointer(BGSRefCollectionAlias *&);
