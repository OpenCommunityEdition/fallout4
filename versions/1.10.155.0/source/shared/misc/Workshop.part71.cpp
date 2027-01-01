#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include <memory>
#include <xutility>

// @f4 0x14022cba0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_054c0f92026acdc3af737f9060c8d16c>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:22
namespace f4m_14022cbb0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    extern void MemoryManager_UpdateInitState(void* allocator, void* state);
    extern void* MemoryManager_Allocate(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern char DAT_1438cc980;
    extern int DAT_1438cce00;
}

// src: reasoned name; allocates a block of 32-byte records from the engine global allocator.
void* AllocateRecordBlock(size_t count)
{
    void* block = nullptr;
    if (count != 0) {
        if (count <= 0x7ffffffffffffffull) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            block = MemoryManager_Allocate(&DAT_1438cc980, count * 32, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace f4m_14022cbb0

// @f4 0x14022cc10
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_0fbe6c20cb848d3946f7eb3dad25598a>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:22
namespace f4m_14022cc20 {
// std_Allocate: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cc20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cc20(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cc20* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cc20) < a_count ||
               (block = HeapAllocate_14022cc20(a_count * sizeof(Item_14022cc20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cc20*>(block);
}
}   // namespace f4m_14022cc20

// @f4 0x14022cc80
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_1e2e2f3207944ac8aaf62ff35af4ee45>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:22
namespace f4m_14022cc90 {
// std_Allocate_2: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cc90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cc90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cc90* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cc90) < a_count ||
               (block = HeapAllocate_14022cc90(a_count * sizeof(Item_14022cc90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cc90*>(block);
}
}   // namespace f4m_14022cc90

// @f4 0x14022ccf0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_8ecb0e8b234fd35dc5ae505953507ccb>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:22
namespace f4m_14022cd00 {
extern unsigned char DAT_1438cc980[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;         // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Stored callable of a std::function over grid adjacency map nodes (24 bytes).
struct GridAdjacencyFunctionImpl {  // std::_Func_impl<...>  // src: PDB 1.10.155
    void* vtable;
    void* callable;
    void* allocator;
};

// std::_Allocate<std::_Func_impl<...>>  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

GridAdjacencyFunctionImpl* std_Allocate_3(unsigned __int64 count, GridAdjacencyFunctionImpl*)
{
    void* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1 / sizeof(GridAdjacencyFunctionImpl)
            || (block = GameAllocate(count * sizeof(GridAdjacencyFunctionImpl))) == 0)
            std::_Xbad_alloc();
    }
    return (GridAdjacencyFunctionImpl*)block;
}
}   // namespace f4m_14022cd00

// @f4 0x14022cd60
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_929d9fe29ecc0b2964e28461ef73ac26>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:22
namespace f4m_14022cd70 {
// std_Allocate_4: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cd70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cd70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cd70* std_Allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cd70) < a_count ||
               (block = HeapAllocate_14022cd70(a_count * sizeof(Item_14022cd70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cd70*>(block);
}
}   // namespace f4m_14022cd70

// @f4 0x14022cdd0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_9656ec2329d67b8d2c13d09269547511>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:22
namespace f4m_14022cde0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayElement
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates raw storage for count elements; throws bad_alloc when the size overflows or allocation fails.
ArrayElement* std_Allocate_5(size_t count)
{
    ArrayElement* storage = 0;
    if (count != 0)
    {
        if (count > static_cast<size_t>(-1) / sizeof(ArrayElement)
            || !(storage = static_cast<ArrayElement*>(AllocateMemory(count * sizeof(ArrayElement)))))
        {
            std::_Xbad_alloc();
        }
    }
    return storage;
}
}   // namespace f4m_14022cde0

// @f4 0x14022ce40
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_99b9e662d59d0132ee41231142149a68>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridConnection const &,std::_   xmemory0:22
namespace f4m_14022ce50 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t entrySize = 32;

inline void* AllocateEntries(size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, count * entrySize, 0, false);
}

void* std_Allocate_6(size_t count)
{
    void* entries = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / entrySize || !(entries = AllocateEntries(count)))
            std::_Xbad_alloc();
    }
    return entries;
}
}   // namespace f4m_14022ce50

// @f4 0x14022cf20
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:22
namespace f4m_14022cf30 {
// std_Allocate_7: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cf30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cf30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cf30* std_Allocate_7(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cf30) < a_count ||
               (block = HeapAllocate_14022cf30(a_count * sizeof(Item_14022cf30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cf30*>(block);
}
}   // namespace f4m_14022cf30

// @f4 0x14022cf90
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_c29ad068b1cc55bbae20d4bf0f356e1f>,0>,std::allocator<std::_Func_class<enum BSContainer::ForEachResult,PowerUtils::GridAdjacencyMapNode &,std::_   xmemory0:22
namespace f4m_14022cfa0 {
// std_Allocate_8: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14022cfa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14022cfa0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_14022cfa0* std_Allocate_8(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14022cfa0) < a_count ||
               (block = HeapAllocate_14022cfa0(a_count * sizeof(Item_14022cfa0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14022cfa0*>(block);
}
}   // namespace f4m_14022cfa0
