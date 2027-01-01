// @f4 0x1401d2110
// std::deque<Json::Value *,std::allocator<Json::Value *> >::_Tidy   deque:1857
#include "f4_common.h"
#include "MemoryManager.h"
#include <deque>

// The engine routes the global heap operators through its memory manager.
inline void operator delete(void* memory)
{
	MemoryManager::Instance().Deallocate(memory, false);
}

namespace Json
{
	class Value;
}

// src: PC_PDB_2019 0x1401d2120
template void std::deque<Json::Value*>::_Tidy();
