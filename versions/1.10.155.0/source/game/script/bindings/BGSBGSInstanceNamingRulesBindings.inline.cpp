// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSInstanceNamingRulesBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) StackFrame; }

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
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[60]>(char const (&)[60], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSScript::NativeFunction1<BGSInstanceNamingRules, void, BGSInstanceNamingRules const *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSInstanceNamingRules *, BGSInstanceNamingRules const *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSInstanceNamingRules, void, BGSInstanceNamingRules const *>::~NativeFunction1();
template bool BSScript::NativeFunction1<BGSInstanceNamingRules, void, BGSInstanceNamingRules const *>::StubHandler<void, BGSInstanceNamingRules const *, 0, BSScript::NativeFunction1<BGSInstanceNamingRules, void, BGSInstanceNamingRules const *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSInstanceNamingRules *, BGSInstanceNamingRules const *), BGSInstanceNamingRules const *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template struct Emit<BSScript::Variable (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<void>::CreateVarFromValue>;
template BGSInstanceNamingRules * BSScript::TypeTraits<BGSInstanceNamingRules *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSInstanceNamingRules const * BSScript::TypeTraits<BGSInstanceNamingRules const *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSInstanceNamingRules const * BSScript::TypeTraits<BGSInstanceNamingRules const *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction1<BGSInstanceNamingRules, void, BGSInstanceNamingRules const *>::HasStub() const;
template bool BSScript::SelfTraits<BGSInstanceNamingRules>::IsValid(BGSInstanceNamingRules *&);
template bool BSScript::NativeFunction1<BGSInstanceNamingRules, void, BGSInstanceNamingRules const *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<BGSInstanceNamingRules const *>::QTypeInfo(BSScript::IVirtualMachine &);
template struct Emit<BSScript::TypeInfo (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<void>::QTypeInfo>;
template bool BSScript::TypeTraits<BGSInstanceNamingRules *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<BGSInstanceNamingRules const *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSInstanceNamingRules * BSScript::SelfTraits<BGSInstanceNamingRules>::TypeToPointer(BGSInstanceNamingRules *&);
