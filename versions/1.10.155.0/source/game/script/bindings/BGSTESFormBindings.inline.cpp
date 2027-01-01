// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"

template unsigned int BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Add<BGSKeyword *>(BGSKeyword *);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[32]>(char const (&)[32], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BGSKeyword const **, BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BGSKeyword const *& BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Add(BGSKeyword const *&&);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSScript::SelfTraits<TESForm>::IsValid(TESForm *&);
template char const * BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSKeyword const *const * BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template TESForm * BSScript::SelfTraits<TESForm>::TypeToPointer(TESForm *&);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
