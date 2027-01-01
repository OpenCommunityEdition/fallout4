// The inline functions and templates of headers that the original's compiler wrote out for BSScriptArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) Array; }

#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptvariable.h"

template BSScript::Variable && std::move<BSScript::Variable &>(BSScript::Variable &);
template BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayIterator<BSScript::Variable>::BSTArrayIterator(BSScript::Variable *);
template BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayIterator<BSScript::Variable>::~BSTArrayIterator();
template BSScript::Variable const & BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSScript::Variable & BSTArrayIterator<BSScript::Variable>::operator*() const;
template BSTArrayIterator<BSScript::Variable> & BSTArrayIterator<BSScript::Variable>::operator++();
template unsigned int BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Add(BSScript::Variable &&);
template unsigned int BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template BSTArrayIterator<BSScript::Variable> BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSScript::Variable> BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSScript::Variable> BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSScript::Variable> BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::end() const;
