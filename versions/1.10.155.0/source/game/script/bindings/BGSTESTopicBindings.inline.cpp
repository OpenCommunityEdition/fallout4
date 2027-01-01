// The inline functions and templates of headers that the original's compiler wrote out for BGSTESTopicBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/testopic.h"

template BSScript::NativeFunction0<TESTopic, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESTopic *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESTopic, void>::~NativeFunction0();
template bool BSScript::NativeFunction0<TESTopic, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESTopic, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESTopic *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESTopic, void>::HasStub() const;
template bool BSScript::SelfTraits<TESTopic>::IsValid(TESTopic *&);
template bool BSScript::NativeFunction0<TESTopic, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template TESTopic * BSScript::SelfTraits<TESTopic>::TypeToPointer(TESTopic *&);
