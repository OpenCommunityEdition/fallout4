#pragma once

namespace {

struct BSPointerAllocatorPageAllocator {
    static void *Allocate(unsigned __int64 auiSize);
    static void Deallocate(void *apMem);
};

}
