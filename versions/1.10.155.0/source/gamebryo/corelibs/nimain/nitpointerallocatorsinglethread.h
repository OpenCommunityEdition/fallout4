#pragma once

class BSPointerAllocatorSingleThread {
public:
    void *Allocate();
    void Deallocate(void *p);

    static void _SDMShutdown();
};

template <class T>
class NiTPointerAllocatorSingleThread : public BSPointerAllocatorSingleThread {
};
