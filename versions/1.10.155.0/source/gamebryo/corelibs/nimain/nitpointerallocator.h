#pragma once

class BSPointerAllocator {
public:
    void * Allocate();
    void Deallocate(void * p);
    static void _SDMInit();
    static void _SDMShutdown();
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator {
};
