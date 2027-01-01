// The inline functions and templates of headers that the original's compiler wrote out for BGSConstructibleObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESCondition;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template unsigned int BSCRC32::CRC<BGSConstructibleObject const *>(BGSConstructibleObject const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSConstructibleObject const *>(BGSConstructibleObject const *const &, unsigned int, BSIntToType<8>);
template bool TESFile::GetChunkDataStruct<BGSConstructibleObject::ConstructibleObjectData>(BGSConstructibleObject::ConstructibleObjectData &);
template BSScrapArray<CALCED_OBJECT>::BSScrapArray<CALCED_OBJECT>();
template BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>();
template BSTArrayConstIterator<CALCED_OBJECT>::BSTArrayConstIterator(CALCED_OBJECT const *);
template BSTArrayIterator<CALCED_OBJECT>::BSTArrayIterator(CALCED_OBJECT *);
template BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>();
template ConcreteFormFactory<BGSConstructibleObject, 143>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::ConcreteObjectFormFactory(char const *);
template TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int>::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int>();
template BSTArrayConstIterator<CALCED_OBJECT>::~BSTArrayConstIterator<CALCED_OBJECT>();
template BSTArrayIterator<CALCED_OBJECT>::~BSTArrayIterator<CALCED_OBJECT>();
template BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::~BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>();
template ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory<BGSConstructibleObject, 143>();
template ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::~ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>();
template bool BSTArrayConstIterator<CALCED_OBJECT>::operator!=(BSTArrayConstIterator<CALCED_OBJECT> const &) const;
template BSTTuple<TESBoundObject *, unsigned int> const & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template CALCED_OBJECT & BSTArrayIterator<CALCED_OBJECT>::operator*() const;
template BSTArrayIterator<CALCED_OBJECT> & BSTArrayIterator<CALCED_OBJECT>::operator++();
template bool TupleUtils::FirstObjectComparisonFunctor<TESBoundObject *, unsigned int>::operator()(BSTTuple<TESBoundObject *, unsigned int> const &, TESBoundObject *const &) const;
template TESForm * ConcreteFormFactory<BGSConstructibleObject, 143>::Create();
template BSTTuple<TESBoundObject *, unsigned int> const & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSConstructibleObject, 143>::GetFormID() const;
template char const * ConcreteFormFactory<BGSConstructibleObject, 143>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::GetObjectType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSConstructibleObject const *>::Hash(BGSConstructibleObject const *const &) const;
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::SetAt(unsigned int, BSTTuple<TESBoundObject *, unsigned int> const &);
template BSTArrayIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<CALCED_OBJECT> BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::end();
