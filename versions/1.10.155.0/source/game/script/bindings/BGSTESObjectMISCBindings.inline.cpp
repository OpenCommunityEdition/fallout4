// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectMISCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[34]>(char const (&)[34], unsigned int, BSScript::ErrorLogger::Severity) const;
template bool BSScript::SelfTraits<TESObjectMISC>::IsValid(TESObjectMISC *&);
template TESObjectMISC * BSScript::SelfTraits<TESObjectMISC>::TypeToPointer(TESObjectMISC *&);
