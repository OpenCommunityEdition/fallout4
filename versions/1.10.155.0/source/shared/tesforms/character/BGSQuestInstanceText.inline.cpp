// The inline functions and templates of headers that the original's compiler wrote out for BGSQuestInstanceText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) BGSQuestInstanceText;
class __declspec(dllexport) BGSBaseAlias;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestinstancetext.local.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template void BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::ConstructItems<BGSQuestInstanceText::GlobalValueData const &>(unsigned int, unsigned int, BGSQuestInstanceText::GlobalValueData const &);
template void BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::ConstructItems<BGSQuestInstanceText::StringData const &>(unsigned int, unsigned int, BGSQuestInstanceText::StringData const &);
template BSContainer::ForEachResult BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ForEach<QuestInstanceDataCollectFunc>(QuestInstanceDataCollectFunc &) const;
template BSContainer::ForEachResult BSTArray<TESGlobal *, BSTArrayHeapAllocator>::ForEach<QuestInstanceDataCollectFunc>(QuestInstanceDataCollectFunc &);
template void TESQuest::ForEachAlias<QuestInstanceDataCollectFunc>(QuestInstanceDataCollectFunc &) const;
template void TESQuest::ForEachTextGlobal<QuestInstanceDataCollectFunc>(QuestInstanceDataCollectFunc &) const;
template bool BGSLoadGameBuffer::LoadFormID<TESGlobal const>(TESGlobal const *&);
template void ReplaceTagsWithText<InstanceDataParserFunc>(BSStringT<char, -1, ::DynamicMemoryManagementPol> &, InstanceDataParserFunc &);
template BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSBaseAlias *>::BSTArrayConstIterator(BGSBaseAlias *const *);
template BSTArrayConstIterator<TESGlobal *>::BSTArrayConstIterator(TESGlobal *const *);
template BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData>::BSTArrayConstIterator(BGSQuestInstanceText::GlobalValueData const *);
template BSTArrayConstIterator<BGSQuestInstanceText::StringData>::BSTArrayConstIterator(BGSQuestInstanceText::StringData const *);
template BSTArrayIterator<TESGlobal *>::BSTArrayIterator(TESGlobal **);
template BSTArrayIterator<BGSQuestInstanceText::GlobalValueData>::BSTArrayIterator(BGSQuestInstanceText::GlobalValueData *);
template BSTArrayIterator<BGSQuestInstanceText::StringData>::BSTArrayIterator(BGSQuestInstanceText::StringData *);
template BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSBaseAlias *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<TESGlobal *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSQuestInstanceText::StringData>::~BSTArrayConstIterator();
template BSTArrayIterator<TESGlobal *>::~BSTArrayIterator();
template BSTArrayIterator<BGSQuestInstanceText::GlobalValueData>::~BSTArrayIterator();
template BSTArrayIterator<BGSQuestInstanceText::StringData>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BGSBaseAlias *>::operator!=(BSTArrayConstIterator<BGSBaseAlias *> const &) const;
template bool BSTArrayConstIterator<TESGlobal *>::operator!=(BSTArrayConstIterator<TESGlobal *> const &) const;
template bool BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData>::operator!=(BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData> const &) const;
template bool BSTArrayConstIterator<BGSQuestInstanceText::StringData>::operator!=(BSTArrayConstIterator<BGSQuestInstanceText::StringData> const &) const;
template BGSQuestInstanceText::GlobalValueData & BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSQuestInstanceText::GlobalValueData const & BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSQuestInstanceText::StringData & BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSQuestInstanceText::StringData const & BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSBaseAlias *const & BSTArrayConstIterator<BGSBaseAlias *>::operator*() const;
template BGSQuestInstanceText::GlobalValueData const & BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData>::operator*() const;
template BGSQuestInstanceText::StringData const & BSTArrayConstIterator<BGSQuestInstanceText::StringData>::operator*() const;
template TESGlobal *& BSTArrayIterator<TESGlobal *>::operator*() const;
template BGSQuestInstanceText::GlobalValueData & BSTArrayIterator<BGSQuestInstanceText::GlobalValueData>::operator*() const;
template BGSQuestInstanceText::StringData & BSTArrayIterator<BGSQuestInstanceText::StringData>::operator*() const;
template BSTArrayConstIterator<BGSBaseAlias *> & BSTArrayConstIterator<BGSBaseAlias *>::operator++();
template BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData> & BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData>::operator++();
template BSTArrayConstIterator<BGSQuestInstanceText::StringData> & BSTArrayConstIterator<BGSQuestInstanceText::StringData>::operator++();
template BSTArrayIterator<TESGlobal *> & BSTArrayIterator<TESGlobal *>::operator++();
template BSTArrayIterator<BGSQuestInstanceText::GlobalValueData> & BSTArrayIterator<BGSQuestInstanceText::GlobalValueData>::operator++();
template BSTArrayIterator<BGSQuestInstanceText::StringData> & BSTArrayIterator<BGSQuestInstanceText::StringData>::operator++();
template unsigned int BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::Add(BGSQuestInstanceText::GlobalValueData const &);
template unsigned int BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::Add(BGSQuestInstanceText::StringData const &);
template unsigned int BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BGSBaseAlias *> BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<TESGlobal *> BSTArray<TESGlobal *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSQuestInstanceText::GlobalValueData> BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData> BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSQuestInstanceText::StringData> BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSQuestInstanceText::StringData> BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSBaseAlias *> BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<TESGlobal *> BSTArray<TESGlobal *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSQuestInstanceText::GlobalValueData> BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSQuestInstanceText::GlobalValueData> BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BGSQuestInstanceText::StringData> BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSQuestInstanceText::StringData> BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSQuestInstanceText::GlobalValueData(); }
void EmitCall2(void *p) { ::new (p) BGSQuestInstanceText::StringData(); }
#pragma inline_depth()
