#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14021e1e0
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)><<lambda_054c0f92026acd   functional:673
namespace f4m_14021e1f0 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* heap, int* flag);
extern "C" void* MemoryManager_Allocate(void* heap, size_t sz, uint32_t a3, uint32_t a4);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl DAT_142c17848();
extern "C" void* DAT_142c66808;

struct Lambda_14021e1f0 {
    uint64_t f0;
    uint64_t f8;
};

struct Impl_14021e1f0 {
    void* vftable;
    uint64_t f0;
    uint64_t f8;
};

struct Func_14021e1f0 {
    uint8_t unk00[0x18];
    Impl_14021e1f0* impl;

    Func_14021e1f0(const Lambda_14021e1f0& fn);
};

// src: PC_PDB_2019 0x14021e1f0
Func_14021e1f0::Func_14021e1f0(const Lambda_14021e1f0& fn) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Impl_14021e1f0* p = (Impl_14021e1f0*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, 0);
    if (!p) {
        DAT_142c17848();
    }
    p->vftable = &DAT_142c66808;
    p->f0 = fn.f0;
    p->f8 = fn.f8;
    impl = p;
}
}   // namespace f4m_14021e1f0

// @f4 0x14021e2a0
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)><<lambda_0fbe6c20cb848d   functional:673
namespace f4m_14021e2b0 {
extern "C" {
    extern uint64_t DAT_1438cc980;
    extern int DAT_1438cce00;
    extern const void* const DAT_142c66948[];
    __declspec(dllimport, noreturn) void FUN_142c17848();
    void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
    void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair_14021e2b0
{
    uint64_t first;      
    uint64_t second;     
};

struct FuncImpl_14021e2b0
{
    const void* const* vtable;   
    uint64_t unk08;              
    uint64_t unk10;              
};

struct CallableHolder_14021e2b0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    FuncImpl_14021e2b0* callable;     
};

CallableHolder_14021e2b0* std_function_ctor(CallableHolder_14021e2b0* holder, const SourcePair_14021e2b0* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl_14021e2b0* impl = (FuncImpl_14021e2b0*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (!impl)
        FUN_142c17848();

    impl->vtable = DAT_142c66948;
    impl->unk08 = source->first;
    impl->unk10 = source->second;
    holder->callable = impl;

    return holder;
}
}   // namespace f4m_14021e2b0

// @f4 0x14021e5a0
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridConnection const &)><<lambda_99b9e662d59d01   functional:673
namespace f4m_14021e5b0 {
extern "C" {

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* const DAT_142c66908[];
extern void (*DAT_142c17848)();

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

}

struct FuncImpl_14021e5b0 {
    const void* const* vtable;  
    uint64_t data0;             
    uint64_t data1;             
    uint64_t unk18;             
};

struct Source_14021e5b0 {
    uint64_t data0;  
    uint64_t data1;  
};

struct Container_14021e5b0 {
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    FuncImpl_14021e5b0* func;  
};

Container_14021e5b0* std_function_ctor_2(Container_14021e5b0* target, const Source_14021e5b0* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl_14021e5b0* impl = (FuncImpl_14021e5b0*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (impl == 0) {
        DAT_142c17848();
        __assume(0);
    }

    impl->vtable = DAT_142c66908;
    impl->data0 = source->data0;
    impl->data1 = source->data1;
    target->func = impl;
    return target;
}
}   // namespace f4m_14021e5b0

// @f4 0x14021e6d0
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)><<lambda_ad2bacf630a3b2   functional:673
namespace f4m_14021e6e0 {
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern const void* const DAT_142c66788[];

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}
extern "C" void MemoryManager_UpdateInitState(uint64_t*, int*);
extern "C" void* MemoryManager_Allocate(uint64_t*, size_t, int, int);

struct Source_14021e6e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
};

struct Impl_14021e6e0 {
    const void* const* vtable;          
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
};

struct Holder_14021e6e0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Impl_14021e6e0* impl;               
};

Holder_14021e6e0* std_function_ctor_3(Holder_14021e6e0* holder, const Source_14021e6e0* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Impl_14021e6e0* impl = (Impl_14021e6e0*)MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, 0);
    if (!impl)
        std::_Xbad_alloc();

    impl->vtable = DAT_142c66788;
    impl->unk08 = source->unk00;
    impl->unk10 = source->unk08;
    impl->unk18 = source->unk10;
    impl->unk20 = source->unk18;
    holder->impl = impl;
    return holder;
}
}   // namespace f4m_14021e6e0

// @f4 0x14021e7a0
// std::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)>::function<enum BSContainer::ForEachResult __cdecl(PowerUtils::GridAdjacencyMapNode &)><<lambda_c29ad068b1cc55   functional:673
namespace f4m_14021e7b0 {
// The local static's one-time guard and the object it guards.  src: modding community (game memory manager)
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

// Game allocator: this in rcx, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint64_t bytes, uint32_t align, uint8_t aligned);
// Local-static initializer: object pointer and guard.
extern "C" void MemoryManager_UpdateInitState(void* obj, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// vtable of the std::function implementation stored in the block.  src: RTTI/vtable
extern void* DAT_142c669c8;

struct Lambda {
    void* a;
    void* b;
};

struct Holder {
    unsigned char pad[0x18];
    void* callback;
};

Holder* std_function_ctor_4(Holder* self, Lambda* lambda)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* raw = MemoryManager_Allocate(&DAT_1438cc980, 32, 0, 0);
    void* block = raw;
    if (!raw)
        std::_Xbad_alloc();

    *(void**)block = (void*)&DAT_142c669c8;
    ((void**)block)[1] = lambda->a;
    ((void**)block)[2] = lambda->b;
    self->callback = block;
    return self;
}
}   // namespace f4m_14021e7b0

// @f4 0x14021efd0
// AddUnique<PowerUtils::GridSaveLoadData,<lambda_e577d06be133bb62af0a48d0144361c8>,BSTObjectArenaScrapAlloc,32>   bstarrayalg.h:395
namespace f4m_14021efe0 {
uint64_t Find_2(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTObjectArena_Reserve_2(uint64_t);

uint64_t AddUnique_4(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = Find_2(arg1, arg2, arg3, arg4);
    if (!(static_cast<uint32_t>(callResult1) != 0xffffffffu)) {
        const uint64_t callResult2 = BSTObjectArena_Reserve_2(arg1);
        if (!(callResult2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2);
            *reinterpret_cast<uint32_t*>(callResult2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x4) = value5;
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x8) = value7;
            const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
            return static_cast<uint64_t>((value9 - 1));
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return static_cast<uint64_t>((value3 - 1));
    }
    return callResult1;
}
}   // namespace f4m_14021efe0
