// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { struct __declspec(dllexport) SuspendedScript; }
class __declspec(dllexport) BGSBribeNPCEvent;
class __declspec(dllexport) BGSCraftItemEvent;
class __declspec(dllexport) BGSFavorEvent;
class __declspec(dllexport) BGSFlatterNPCEvent;
class __declspec(dllexport) BGSIntimidateNPCEvent;
class __declspec(dllexport) BGSPlayerGetsFavorEvent;

#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/tesforms/character/bgsbasealias.h"

template void BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::ConstructItems<GameScript::SuspendedScript const &>(unsigned int, unsigned int, GameScript::SuspendedScript const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[49]>(char const (&)[49], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[50]>(char const (&)[50], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[68]>(char const (&)[68], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStaticStringT<520>::BSStaticStringT();
template BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArrayConstIterator<GameScript::SuspendedScript>::BSTArrayConstIterator(GameScript::SuspendedScript const *);
template FixedLengthMemoryManagementPol<char, 520>::FixedLengthMemoryManagementPol();
template BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArrayConstIterator<GameScript::SuspendedScript>::~BSTArrayConstIterator();
template FixedLengthMemoryManagementPol<char, 520>::~FixedLengthMemoryManagementPol();
template bool BSTArrayConstIterator<GameScript::SuspendedScript>::operator!=(BSTArrayConstIterator<GameScript::SuspendedScript> const &) const;
template GameScript::SuspendedScript const & BSTArrayConstIterator<GameScript::SuspendedScript>::operator*() const;
template BSTArrayConstIterator<GameScript::SuspendedScript> & BSTArrayConstIterator<GameScript::SuspendedScript>::operator++();
template unsigned int BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::Add(GameScript::SuspendedScript const &);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 520>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 520>::Deallocate(char *&);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayConstIterator<GameScript::SuspendedScript> BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<GameScript::SuspendedScript> BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::end() const;
