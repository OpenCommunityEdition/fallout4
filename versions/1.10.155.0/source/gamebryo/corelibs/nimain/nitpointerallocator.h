#pragma once

// Nodes of lists and maps of pointers all have one size and come from one pool.
class BSPointerAllocator {
public:
    void *Allocate();
    void Deallocate(void *p);

    static void _SDMInit();
    static void _SDMShutdown();
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator {
};
