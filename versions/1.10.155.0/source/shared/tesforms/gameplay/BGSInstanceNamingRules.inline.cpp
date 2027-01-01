// The inline functions and templates of headers that the original's compiler wrote out for BGSInstanceNamingRules.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsinstancenamingrules.h"

template BGSKeywordForm const * TESForm::GetFormComponentT<BGSKeywordForm>() const;
template bool BGSLoadGameBuffer::LoadFormID<BGSInstanceNamingRules const>(BGSInstanceNamingRules const *&);
template BGSInstanceNamingRules const *&& std::move<BGSInstanceNamingRules const *&>(BGSInstanceNamingRules const *&);
template BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>();
template BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSInstanceNamingRules const *>::BSTArrayConstIterator(BGSInstanceNamingRules const *const *);
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::BSTArrayConstIterator(BGSInstanceNamingRules::RuleData const *);
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::BSTArrayConstIterator(BSTArrayConstIterator<BGSInstanceNamingRules::RuleData> const &);
template BSTArrayIterator<BGSInstanceNamingRules const *>::BSTArrayIterator(BGSInstanceNamingRules const **);
template BSTArrayIterator<BGSInstanceNamingRules::RuleData>::BSTArrayIterator(BGSInstanceNamingRules::RuleData *);
template BSTArrayIterator<BGSInstanceNamingRules::RuleData>::BSTArrayIterator(BSTArrayIterator<BGSInstanceNamingRules::RuleData> const &);
template ConcreteFormFactory<BGSInstanceNamingRules, 147>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSInstanceNamingRules, 147, 114, 4>::ConcreteObjectFormFactory(char const *);
template BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>::~BSTArray<BGSInstanceNamingRules const *, BSTArrayHeapAllocator>();
template BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::~BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSInstanceNamingRules const *>::~BSTArrayConstIterator<BGSInstanceNamingRules const *>();
template BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>::~BSTArrayConstIterator<BGSInstanceNamingRules::RuleData>();
template BSTArrayIterator<BGSInstanceNamingRules const *>::~BSTArrayIterator<BGSInstanceNamingRules const *>();
