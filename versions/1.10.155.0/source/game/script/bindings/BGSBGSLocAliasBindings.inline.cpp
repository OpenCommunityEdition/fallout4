// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSLocAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/world/bgslocation.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocation)(const BGSLocation *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocation>;
void (*pBSScript_Internal_BindCObject_BGSLocation)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocation *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocation>;
template BSScript::NativeFunction0<BGSLocAlias, BGSLocation *>::NativeFunction0(char const *, char const *, BGSLocation * (*)(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSLocAlias, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *, BGSLocation *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSLocAlias, BGSLocation *>::~NativeFunction0();
template BSScript::NativeFunction0<BGSLocAlias, void>::~NativeFunction0();
template BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation *>::~NativeFunction1();
template bool BSScript::NativeFunction0<BGSLocAlias, BGSLocation *>::StubHandler<BGSLocation *, 0, BSScript::NativeFunction0<BGSLocAlias, BGSLocation *>::DummyStruct>::CallStub(BSScript::Variable &, BGSLocation * (*)(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSLocAlias, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSLocAlias, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation *>::StubHandler<void, BGSLocation *, 0, BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *, BGSLocation *), BGSLocation *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<BGSLocation *>::CreateVarFromValue(BGSLocation *, BSScript::IVirtualMachine &);
template BGSLocAlias * BSScript::TypeTraits<BGSLocAlias *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSLocAlias, BGSLocation *>::HasStub() const;
template bool BSScript::NativeFunction0<BGSLocAlias, void>::HasStub() const;
template bool BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation *>::HasStub() const;
template bool BSScript::SelfTraits<BGSLocAlias>::IsValid(BGSLocAlias *&);
template bool BSScript::NativeFunction0<BGSLocAlias, BGSLocation *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSLocAlias, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSLocAlias *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSLocAlias * BSScript::SelfTraits<BGSLocAlias>::TypeToPointer(BGSLocAlias *&);
