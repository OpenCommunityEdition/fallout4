// The inline functions and templates of headers that the original's compiler wrote out for BGSActiveEffectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/magic/activeeffect.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[57]>(char const (&)[57], unsigned int, BSScript::ErrorLogger::Severity) const;
template bool BSScript::SelfTraits<ActiveEffect>::IsValid(ActiveEffect *&);
template ActiveEffect * BSScript::SelfTraits<ActiveEffect>::TypeToPointer(ActiveEffect *&);
