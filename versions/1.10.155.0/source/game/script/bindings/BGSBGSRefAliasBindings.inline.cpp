// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSRefAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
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
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template BSScript::NativeFunction0<BGSRefAlias, TESObjectREFR *>::NativeFunction0(char const *, char const *, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSRefAlias, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSRefAlias, TESObjectREFR *>::~NativeFunction0();
template BSScript::NativeFunction0<BGSRefAlias, void>::~NativeFunction0();
template BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR *>::~NativeFunction1();
template bool BSScript::NativeFunction0<BGSRefAlias, TESObjectREFR *>::StubHandler<TESObjectREFR *, 0, BSScript::NativeFunction0<BGSRefAlias, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, TESObjectREFR * (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSRefAlias, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSRefAlias, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, 0, BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSRefAlias *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSRefAlias * BSScript::TypeTraits<BGSRefAlias *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSRefAlias, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction0<BGSRefAlias, void>::HasStub() const;
template bool BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR *>::HasStub() const;
template bool BSScript::SelfTraits<BGSRefAlias>::IsValid(BGSRefAlias *&);
template bool BSScript::NativeFunction0<BGSRefAlias, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSRefAlias, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSRefAlias *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSRefAlias * BSScript::SelfTraits<BGSRefAlias>::TypeToPointer(BGSRefAlias *&);
