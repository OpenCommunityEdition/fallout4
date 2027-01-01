// The inline functions and templates of headers that the original's compiler wrote out for BSPerfBudgetManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#endif

#ifdef BETAVERSION
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScatterTable<BSFixedString, float>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, float, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
#endif
