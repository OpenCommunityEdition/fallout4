// The inline functions and templates of headers that the original's compiler wrote out for BGSDebugBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }

#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobjecttypeinfo.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[52]>(char const (&)[52], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[59]>(char const (&)[59], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char[128]>(char const (&)[128], unsigned int, BSScript::ErrorLogger::Severity) const;
