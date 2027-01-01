// The inline functions and templates of headers that the original's compiler wrote out for TESModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) FileID; }
namespace BSResource { struct __declspec(dllexport) ID; }
class __declspec(dllexport) NiFilename;
class __declspec(dllexport) BGSAddonNode;
class __declspec(dllexport) TESModel;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nisystem/nifilename.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/bgsaddonnode.h"

template void BSTArray<BSResource::ID, BSScrapArrayAllocator>::ConstructItems<BSResource::ID const &>(unsigned int, unsigned int, BSResource::ID const &);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::ConstructItems<BSResource::ID const &>(unsigned int, unsigned int, BSResource::ID const &);
template BSScrapArray<BSResource::ID>::BSScrapArray<BSResource::ID>();
template BSTArray<BSResource::ID, BSScrapArrayAllocator>::BSTArray<BSResource::ID, BSScrapArrayAllocator>();
template BSTArray<BSResource::ID, BSScrapArrayAllocator>::~BSTArray<BSResource::ID, BSScrapArrayAllocator>();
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
