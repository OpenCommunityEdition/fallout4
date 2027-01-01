// The inline functions and templates of headers that the original's compiler wrote out for ConsoleLog.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
