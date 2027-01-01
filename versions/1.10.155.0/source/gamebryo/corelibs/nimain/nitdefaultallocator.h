#pragma once
#include "bscore/memorymanager.h"

// The default allocator of the lists and maps. The name is short because it is in the name of every list.
template <class T>
class DFALL {
public:
    class AllocNode {
    public:
        T m_element;
    };

    void *Allocate() { return MemoryManager::Instance().Allocate(sizeof(T)); }

    void Deallocate(void *p) { MemoryManager::Instance().Deallocate(p); }
};
