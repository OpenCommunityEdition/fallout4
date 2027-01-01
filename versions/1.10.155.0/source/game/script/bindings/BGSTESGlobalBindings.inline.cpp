// The inline functions and templates of headers that the original's compiler wrote out for BGSTESGlobalBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template BSScript::NativeFunction0<TESGlobal, float>::NativeFunction0(char const *, char const *, float (*)(BSScript::IVirtualMachine *, unsigned int, TESGlobal *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESGlobal, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESGlobal *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESGlobal, float>::~NativeFunction0();
template BSScript::NativeFunction1<TESGlobal, void, float>::~NativeFunction1();
template bool BSScript::NativeFunction0<TESGlobal, float>::StubHandler<float, 0, BSScript::NativeFunction0<TESGlobal, float>::DummyStruct>::CallStub(BSScript::Variable &, float (*)(BSScript::IVirtualMachine *, unsigned int, TESGlobal *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESGlobal, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<TESGlobal, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESGlobal *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESGlobal * BSScript::TypeTraits<TESGlobal *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESGlobal, float>::HasStub() const;
template bool BSScript::NativeFunction1<TESGlobal, void, float>::HasStub() const;
template bool BSScript::SelfTraits<TESGlobal>::IsValid(TESGlobal *&);
template bool BSScript::NativeFunction0<TESGlobal, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESGlobal, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESGlobal *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESGlobal * BSScript::SelfTraits<TESGlobal>::TypeToPointer(TESGlobal *&);
