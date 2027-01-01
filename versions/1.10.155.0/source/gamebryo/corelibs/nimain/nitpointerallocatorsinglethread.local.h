#pragma once

namespace {

struct BSPointerAllocatorPageAllocatorSingleThread {
    static void *Allocate(unsigned __int64 auiSize);
    static void Deallocate(void *apMem);
};

}
