// The inline functions and templates of headers that the original's compiler wrote out for BGSGameBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsPlayBinkMenu { struct __declspec(dllexport) InitData; }
class __declspec(dllexport) ImageSpaceEffectHDR;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bssystem/bsstorage.h"
#include "game/interface/menus/playbinkmenu.h"
#include "shared/tesforms/objects/tesobject.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[6]>(char const (&)[6], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[66]>(char const (&)[66], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[72]>(char const (&)[72], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStorageDefs::ErrorCode BSStorage::Read<bool>(bool &) const;
template BSScrapArray<TESBoundObject *>::BSScrapArray(unsigned int);
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
