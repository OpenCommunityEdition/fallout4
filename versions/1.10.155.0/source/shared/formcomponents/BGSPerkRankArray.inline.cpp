// The inline functions and templates of headers that the original's compiler wrote out for BGSPerkRankArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) PerkRankData;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/character/bgsperk.h"

template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::Add<int>(int);
template void BSTArray<unsigned int, BSScrapArrayAllocator>::ConstructItems<int>(unsigned int, unsigned int, int);
template bool TESFile::GetChunkDataStructStream<PerkRankData>(PerkRankData &);
