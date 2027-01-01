// The inline functions and templates of headers that the original's compiler wrote out for BGSInstanceNamingRules.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESBoundObject;
class __declspec(dllexport) BGSInstanceNamingRules;

#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BGSKeywordForm const * TESForm::GetFormComponentT<BGSKeywordForm>() const;
template bool BGSLoadGameBuffer::LoadFormID<BGSInstanceNamingRules const>(BGSInstanceNamingRules const *&);
template BGSInstanceNamingRules const *&& std::move<BGSInstanceNamingRules const *&>(BGSInstanceNamingRules const *&);
template BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSInstanceNamingRules const *>::BSTArrayConstIterator(BGSInstanceNamingRules const *const *);
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::BSTArrayConstIterator(BGSInstanceNamingRules::RuleData const *);
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::BSTArrayConstIterator(BSTArrayConstIterator<BGSInstanceNamingRules::RuleData> const &);
template BSTArrayIterator<BGSInstanceNamingRules const *>::BSTArrayIterator(BGSInstanceNamingRules const **);
template BSTArrayIterator<BGSInstanceNamingRules::RuleData>::BSTArrayIterator(BGSInstanceNamingRules::RuleData *);
template BSTArrayIterator<BGSInstanceNamingRules::RuleData>::BSTArrayIterator(BSTArrayIterator<BGSInstanceNamingRules::RuleData> const &);
template ConcreteFormFactory<BGSInstanceNamingRules, 147>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSInstanceNamingRules const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSInstanceNamingRules const *>::~BSTArrayIterator();
template BSTArrayIterator<BGSInstanceNamingRules::RuleData>::~BSTArrayIterator();
template ConcreteFormFactory<BGSInstanceNamingRules, 147>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::~ConcreteObjectFormFactory();
template BSTArrayIterator<BGSInstanceNamingRules::RuleData> const & BSTArrayIterator<BGSInstanceNamingRules::RuleData>::operator=(BSTArrayIterator<BGSInstanceNamingRules::RuleData> const &);
template bool BSTArrayConstIterator<BGSInstanceNamingRules const *>::operator!=(BSTArrayConstIterator<BGSInstanceNamingRules const *> const &) const;
template bool BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::operator!=(BSTArrayConstIterator<BGSInstanceNamingRules::RuleData> const &) const;
template BGSInstanceNamingRules const *& BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSInstanceNamingRules::RuleData & BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSInstanceNamingRules::RuleData const & BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::operator*() const;
template BGSInstanceNamingRules const *& BSTArrayIterator<BGSInstanceNamingRules const *>::operator*() const;
template BGSInstanceNamingRules::RuleData & BSTArrayIterator<BGSInstanceNamingRules::RuleData>::operator*() const;
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData> & BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::operator++();
template BSTArrayIterator<BGSInstanceNamingRules const *> & BSTArrayIterator<BGSInstanceNamingRules const *>::operator++();
template BSTArrayIterator<BGSInstanceNamingRules::RuleData> & BSTArrayIterator<BGSInstanceNamingRules::RuleData>::operator++();
template unsigned int BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::Add(BGSInstanceNamingRules const *&&);
template unsigned int BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::Clear(bool);
template struct Emit<void (BGSInstanceNamingRules::RuleData::*)(), &BGSInstanceNamingRules::RuleData::ClearPropertyData>;
template void BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template TESForm * ConcreteFormFactory<BGSInstanceNamingRules, 147>::Create();
template void BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSInstanceNamingRules::RuleData const & BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSInstanceNamingRules, 147>::GetFormID() const;
template char const * ConcreteFormFactory<BGSInstanceNamingRules, 147>::GetFormName() const;
template unsigned int BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSInstanceNamingRules::RuleData>);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::GetObjectType() const;
template bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::IsEmpty() const;
template void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<BGSInstanceNamingRules::RuleData::Operator (BGSInstanceNamingRules::RuleData::*)() const, &BGSInstanceNamingRules::RuleData::QOp>;
template void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BGSInstanceNamingRules::RuleData> BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSInstanceNamingRules::RuleData>);
template BSTArrayIterator<BGSInstanceNamingRules::RuleData> BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSInstanceNamingRules::RuleData>);
template void BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template struct Emit<unsigned int (BGSInstanceNamingRules::RuleData::*)() const, &BGSInstanceNamingRules::RuleData::SavePropertyDataChunkSize>;
template struct Emit<void * (BGSInstanceNamingRules::RuleData::*)(), &BGSInstanceNamingRules::RuleData::SavePropertyDataChunkStart>;
template bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BGSInstanceNamingRules const *> BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSInstanceNamingRules::RuleData> BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData> BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSInstanceNamingRules const *> BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSInstanceNamingRules::RuleData> BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData> BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::end() const;
