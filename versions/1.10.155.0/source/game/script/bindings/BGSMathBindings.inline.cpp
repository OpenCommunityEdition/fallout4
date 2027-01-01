// The inline functions and templates of headers that the original's compiler wrote out for BGSMathBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

template BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::NativeFunction1(char const *, char const *, float (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, float, float, float>::NativeFunction2(char const *, char const *, float (*)(BSScript::IVirtualMachine *, unsigned int, void *, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::~NativeFunction1();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, float, float, float>::~NativeFunction2();
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::StubHandler<int, float, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::StubHandler<float, float, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::DummyStruct>::CallStub(BSScript::Variable &, float (*)(BSScript::IVirtualMachine *, unsigned int, void *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, float, float, float>::StubHandler<float, float, float, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, float, float, float>::DummyStruct>::CallStub(BSScript::Variable &, float (*)(BSScript::IVirtualMachine *, unsigned int, void *, float, float), float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, float, float, float>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, float, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
