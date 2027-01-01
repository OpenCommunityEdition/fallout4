// @f4 0x14257b3d0
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *>,std::allocator<std::pair<unsigned __int64 const ,BSPlatform::BSAsyncRequestBase *> > > >::_   xtree:841
#include "f4_common.h"
#include "MemoryManager.h"
#include <map>

// src: PC_PDB_2019 0x14257b3e0

namespace BSPlatform
{
class BSAsyncRequestBase;
}

inline void* operator new(size_t size)
{
    void* p = MemoryManager::Instance().Allocate(size, 0, false);
    if (!p)
        std::_Xbad_alloc();
    return p;
}

inline void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

typedef std::_Tree_alloc<
    0,
    std::_Tree_base_types<
        std::pair<const unsigned __int64, BSPlatform::BSAsyncRequestBase*>,
        std::allocator<std::pair<const unsigned __int64, BSPlatform::BSAsyncRequestBase*> > > >
    BSAsyncRequestTreeAlloc;

template BSAsyncRequestTreeAlloc::_Nodeptr BSAsyncRequestTreeAlloc::_Buyheadnode();
