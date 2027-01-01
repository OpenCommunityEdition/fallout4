#pragma once

class BSPointerAllocatorSingleThread {
public:
    void * Allocate();
    void Deallocate(void * p);
    static void _SDMShutdown();
};
