// The inline functions and templates of headers that the original's compiler wrote out for TESModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) FileID; }
namespace BSResource { struct __declspec(dllexport) ID; }
class __declspec(dllexport) NiFilename;
class __declspec(dllexport) BGSAddonNode;
class __declspec(dllexport) TESModel;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/bgsaddonnode.h"

template void AllocateSufficient<unsigned int, BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, unsigned int);
template void AllocateSufficient<BSResource::ID, BSScrapArrayAllocator>(BSTArray<BSResource::ID, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<BSResource::ID, BSTArrayHeapAllocator>(BSTArray<BSResource::ID, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<BSResource::ID, BSScrapArrayAllocator>::ConstructItems<BSResource::ID const &>(unsigned int, unsigned int, BSResource::ID const &);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::ConstructItems<BSResource::ID const &>(unsigned int, unsigned int, BSResource::ID const &);
template BSScrapArray<BSResource::ID>::BSScrapArray();
template BSTArray<BSResource::ID, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSResource::ID, BSScrapArrayAllocator>::~BSTArray();
template BSResource::ID & BSTArray<BSResource::ID, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSResource::ID, BSScrapArrayAllocator>::Add(BSResource::ID const &);
template unsigned int BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add(BSResource::ID const &);
template unsigned int BSTArray<BSResource::ID, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSResource::ID, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSResource::ID, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSResource::ID, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<unsigned int, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<unsigned int, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSResource::ID, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSResource::ID, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSResource::ID, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSResource::ID, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
