// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadGame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SaveGameFormInfo;
class __declspec(dllexport) BGSSaveLoadReferencesMap;
class __declspec(dllexport) BGSChangeFlags;
class __declspec(dllexport) BGSLoadFormData;
class __declspec(dllexport) BGSSaveLoadGlobalData;
class __declspec(dllexport) IOManager;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSSaveLoadFile;
class __declspec(dllexport) TESDataHandler;
class __declspec(dllexport) BGSLoadFormBuffer;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanager.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadglobaldata.h"
#include "game/savegame/bgssaveloadreferencesmap.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"

template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::ConstructItems<BGSLoadFormData *const &>(unsigned int, unsigned int, BGSLoadFormData *const &);
template BGSLoadFormData *&& std::move<BGSLoadFormData *&>(BGSLoadFormData *&);
template BSScrapArray<BSTTuple<unsigned int, unsigned int>>::BSScrapArray(unsigned int);
template BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BGSLoadFormData *>::BSTArrayConstIterator(BGSLoadFormData *const *);
template BGSSaveLoadUtilities::ScrapBuffer<4096>::ScrapBuffer(unsigned int);
template BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::~BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BGSLoadFormData *>::~BSTArrayConstIterator<BGSLoadFormData *>();
template BGSSaveLoadUtilities::ScrapBuffer<4096>::~ScrapBuffer<4096>();
template bool BSTArrayConstIterator<BGSLoadFormData *>::operator!=(BSTArrayConstIterator<BGSLoadFormData *> const &) const;
template BSTTuple<unsigned int, unsigned int> & BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSLoadFormData *const & BSTArrayConstIterator<BGSLoadFormData *>::operator*() const;
template BSTArrayConstIterator<BGSLoadFormData *> & BSTArrayConstIterator<BGSLoadFormData *>::operator++();
template unsigned int BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::Add(BGSLoadFormData *&&);
template unsigned int BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::Add(BGSLoadFormData *const &);
template unsigned int BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BGSLoadFormData *const & BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::SetAt(unsigned int, BGSLoadFormData *const &);
template BSTArrayConstIterator<BGSLoadFormData *> BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSLoadFormData *> BSTArray<BGSLoadFormData *, BSTArrayHeapAllocator>::end() const;
