// The inline functions and templates of headers that the original's compiler wrote out for TESAmmo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESAmmo;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkutilfunctions.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<AMMO_SAVE_DATA>(AMMO_SAVE_DATA &);
template BSScrapArray<bhkUtilFunctions::SystemIndexData>::BSScrapArray(unsigned int);
template BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<bhkUtilFunctions::SystemIndexData>::BSTArrayConstIterator(bhkUtilFunctions::SystemIndexData const *);
template BSTArrayIterator<bhkUtilFunctions::SystemIndexData>::BSTArrayIterator(bhkUtilFunctions::SystemIndexData *);
template ConcreteFormFactory<TESAmmo, 44>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::ConcreteObjectFormFactory(char const *);
template BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::~BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>();
template BSTArrayConstIterator<bhkUtilFunctions::SystemIndexData>::~BSTArrayConstIterator<bhkUtilFunctions::SystemIndexData>();
template BSTArrayIterator<bhkUtilFunctions::SystemIndexData>::~BSTArrayIterator<bhkUtilFunctions::SystemIndexData>();
template ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory<TESAmmo, 44>();
template ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::~ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>();
template bool BSTArrayConstIterator<bhkUtilFunctions::SystemIndexData>::operator!=(BSTArrayConstIterator<bhkUtilFunctions::SystemIndexData> const &) const;
template bhkUtilFunctions::SystemIndexData & BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::operator[](unsigned int);
template bhkUtilFunctions::SystemIndexData & BSTArrayIterator<bhkUtilFunctions::SystemIndexData>::operator*() const;
template BSTArrayIterator<bhkUtilFunctions::SystemIndexData> & BSTArrayIterator<bhkUtilFunctions::SystemIndexData>::operator++();
template unsigned int BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<TESAmmo, 44>::Create();
template void BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESAmmo, 44>::GetFormID() const;
template char const * ConcreteFormFactory<TESAmmo, 44>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::GetObjectType() const;
template bool BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template BSTArrayIterator<bhkUtilFunctions::SystemIndexData> BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<bhkUtilFunctions::SystemIndexData> BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::end();
