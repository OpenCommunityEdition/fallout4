// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptStore.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) IStore; }
namespace GameScript { class __declspec(dllexport) Store; }

#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptistore.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "game/script/bgsgamescriptstore.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[65]>(char const (&)[65], BSScript::ErrorLogger::Severity) const;
