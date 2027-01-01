#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/nitabstractpoolallocator.h"

BSSpinLock NiTAbstractPoolAllocator<unsigned int>::ms_kSpinLock;
