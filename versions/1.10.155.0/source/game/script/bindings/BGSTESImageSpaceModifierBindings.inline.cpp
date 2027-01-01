// The inline functions and templates of headers that the original's compiler wrote out for BGSTESImageSpaceModifierBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

template BSScript::NativeFunction0<TESImageSpaceModifier, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier *, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, TESImageSpaceModifier *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESImageSpaceModifier, void>::~NativeFunction0();
template BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::~NativeFunction1();
template BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier *, float>::~NativeFunction2();
template bool BSScript::NativeFunction0<TESImageSpaceModifier, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESImageSpaceModifier, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier *, float>::StubHandler<void, TESImageSpaceModifier *, float, 0, BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier *, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESImageSpaceModifier *, TESImageSpaceModifier *, float), TESImageSpaceModifier *, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESImageSpaceModifier * BSScript::TypeTraits<TESImageSpaceModifier *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESImageSpaceModifier * BSScript::TypeTraits<TESImageSpaceModifier *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESImageSpaceModifier, void>::HasStub() const;
template bool BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::HasStub() const;
template bool BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier *, float>::HasStub() const;
template bool BSScript::SelfTraits<TESImageSpaceModifier>::IsValid(TESImageSpaceModifier *&);
template bool BSScript::NativeFunction0<TESImageSpaceModifier, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESImageSpaceModifier, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESImageSpaceModifier, void, TESImageSpaceModifier *, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<TESImageSpaceModifier *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESImageSpaceModifier *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESImageSpaceModifier * BSScript::SelfTraits<TESImageSpaceModifier>::TypeToPointer(TESImageSpaceModifier *&);
