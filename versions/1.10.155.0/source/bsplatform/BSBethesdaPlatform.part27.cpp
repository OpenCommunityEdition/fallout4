// @f4 0x142578a00
// std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTArray<unsigned int,BSTArrayHeapAllocator> const &)>::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,BSTAr   functional:575
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

namespace BSPlatform { enum BNetResult {}; }

template <class T, class Allocator> class BSTArray;

typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> BNetCallback;

// src: PC_PDB_2019 0x142578a10


template BNetCallback::function(BNetCallback& _Right);
