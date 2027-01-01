// @f4 0x140d0c150
// MemoryManager::SpecifyMemoryLayout   appmemory_win32.cpp:32
#include <stddef.h>
#include <string.h>

struct MemoryHeap;
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager*, unsigned*);
void* MemoryManager_Allocate(HeapManager*, size_t, unsigned, bool);
MemoryHeap* MemoryHeap_ctor(void*, size_t, size_t, const char*, bool, bool);
MemoryHeap* ZeroOverheadHeap_ctor(void*, size_t, const char*, bool);

struct HeapManager {
    unsigned short flags;
    unsigned short heapCount;
    unsigned short physicalHeapCount;
    MemoryHeap** heaps;
    MemoryHeap** physicalHeaps;
    MemoryHeap* contexts[127];
};

static inline void* allocateHeapMemory(HeapManager& heap, size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&heap, &DAT_1438cce00);
    return MemoryManager_Allocate(&heap, size, 0, false);
}

inline void* operator new[](size_t size, HeapManager& heap)
{
    return allocateHeapMemory(heap, size);
}

void MemoryManager_SpecifyMemoryLayout(HeapManager* manager)
{
    memset(manager->contexts, 0, sizeof(manager->contexts));
    manager->heapCount = 3;
    manager->heaps = new (DAT_1438cc980) MemoryHeap*[manager->heapCount];

    void* memory = allocateHeapMemory(DAT_1438cc980, 0x2b0);
    manager->heaps[0] = memory ? MemoryHeap_ctor(memory, 0x80000000, 0x5500000, "Default Heap", false, true) : 0;
    manager->contexts[2] = manager->heaps[0];

    memory = allocateHeapMemory(DAT_1438cc980, 0x38);
    manager->heaps[1] = memory ? ZeroOverheadHeap_ctor(memory, 0x200000, "Static Heap", false) : 0;
    manager->contexts[1] = manager->heaps[1];
    manager->contexts[99] = manager->heaps[1];
    manager->contexts[3] = manager->heaps[1];

    memory = allocateHeapMemory(DAT_1438cc980, 0x2b0);
    manager->heaps[2] = memory ? MemoryHeap_ctor(memory, 0x20000000, 0x200000, "File Heap", false, true) : 0;
    manager->contexts[9] = manager->heaps[2];
    manager->contexts[79] = manager->heaps[2];
    manager->contexts[80] = manager->heaps[2];
    manager->contexts[78] = manager->heaps[2];
    manager->contexts[77] = manager->heaps[2];
    manager->contexts[9] = manager->heaps[2];
    manager->contexts[14] = manager->heaps[2];
    manager->contexts[10] = manager->heaps[2];
    manager->contexts[16] = manager->heaps[2];
    manager->contexts[103] = manager->heaps[2];
    manager->contexts[98] = manager->heaps[2];
    manager->contexts[95] = manager->heaps[2];
    manager->contexts[97] = manager->heaps[2];
    manager->contexts[108] = manager->heaps[2];
    manager->contexts[100] = manager->heaps[2];
    manager->contexts[88] = manager->heaps[2];
    manager->contexts[105] = manager->heaps[2];
    manager->contexts[104] = manager->heaps[2];
    manager->contexts[115] = manager->heaps[2];
    manager->contexts[82] = manager->heaps[2];
    manager->contexts[81] = manager->heaps[2];
    manager->contexts[67] = manager->heaps[2];
    manager->contexts[70] = manager->heaps[2];
    manager->contexts[68] = manager->heaps[2];
    manager->contexts[71] = manager->heaps[2];
    manager->contexts[72] = manager->heaps[2];
    manager->contexts[73] = manager->heaps[2];
    manager->contexts[75] = manager->heaps[2];
    manager->physicalHeapCount = 0;
}
