// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSBaseAliasBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESQuest)(const TESQuest *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESQuest>;
void (*pBSScript_Internal_BindCObject_TESQuest)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESQuest *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESQuest>;
template BSScript::NativeFunction0<BGSBaseAlias, TESQuest *>::NativeFunction0(char const *, char const *, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, BGSBaseAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSBaseAlias, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSBaseAlias *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSBaseAlias, TESQuest *>::~NativeFunction0();
template BSScript::NativeFunction0<BGSBaseAlias, void>::~NativeFunction0();
template bool BSScript::NativeFunction0<BGSBaseAlias, TESQuest *>::StubHandler<TESQuest *, 0, BSScript::NativeFunction0<BGSBaseAlias, TESQuest *>::DummyStruct>::CallStub(BSScript::Variable &, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, BGSBaseAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSBaseAlias, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSBaseAlias, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSBaseAlias *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<TESQuest *>::CreateVarFromValue(TESQuest *, BSScript::IVirtualMachine &);
template BGSBaseAlias * BSScript::TypeTraits<BGSBaseAlias *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSBaseAlias, TESQuest *>::HasStub() const;
template bool BSScript::NativeFunction0<BGSBaseAlias, void>::HasStub() const;
template bool BSScript::SelfTraits<BGSBaseAlias>::IsValid(BGSBaseAlias *&);
template bool BSScript::NativeFunction0<BGSBaseAlias, TESQuest *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSBaseAlias, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<TESQuest *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESQuest const *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSBaseAlias *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSBaseAlias * BSScript::SelfTraits<BGSBaseAlias>::TypeToPointer(BGSBaseAlias *&);
