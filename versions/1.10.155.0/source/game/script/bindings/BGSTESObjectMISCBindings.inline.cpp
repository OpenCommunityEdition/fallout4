// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectMISCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[34]>(char const (&)[34], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::NativeFunction1(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectMISC *, BGSComponent *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::~NativeFunction1();
template bool BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::StubHandler<unsigned int, BGSComponent *, 0, BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectMISC *, BGSComponent *), BGSComponent *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSComponent * BSScript::TypeTraits<BGSComponent *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectMISC * BSScript::TypeTraits<TESObjectMISC *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSComponent * BSScript::TypeTraits<BGSComponent *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::HasStub() const;
template bool BSScript::SelfTraits<TESObjectMISC>::IsValid(TESObjectMISC *&);
template bool BSScript::NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<BGSComponent *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSComponent *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESObjectMISC *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectMISC * BSScript::SelfTraits<TESObjectMISC>::TypeToPointer(TESObjectMISC *&);
