// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSInstanceNamingRulesBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) StackFrame; }

#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[60]>(char const (&)[60], unsigned int, BSScript::ErrorLogger::Severity) const;
template bool BSScript::SelfTraits<BGSInstanceNamingRules>::IsValid(BGSInstanceNamingRules *&);
template BGSInstanceNamingRules * BSScript::SelfTraits<BGSInstanceNamingRules>::TypeToPointer(BGSInstanceNamingRules *&);
