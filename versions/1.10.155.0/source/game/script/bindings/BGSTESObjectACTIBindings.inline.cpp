// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectACTIBindings.cpp, because its code used them.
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
#include "shared/tesforms/objects/tesobjectacti.h"

template BSScript::NativeFunction0<TESObjectACTI, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectACTI *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESObjectACTI, bool>::~NativeFunction0();
template bool BSScript::NativeFunction0<TESObjectACTI, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESObjectACTI, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectACTI *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESObjectACTI * BSScript::TypeTraits<TESObjectACTI *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESObjectACTI, bool>::HasStub() const;
template bool BSScript::SelfTraits<TESObjectACTI>::IsValid(TESObjectACTI *&);
template bool BSScript::NativeFunction0<TESObjectACTI, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESObjectACTI *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectACTI * BSScript::SelfTraits<TESObjectACTI>::TypeToPointer(TESObjectACTI *&);
