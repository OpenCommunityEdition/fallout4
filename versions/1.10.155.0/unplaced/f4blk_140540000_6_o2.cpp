#include "f4_common.h"
#include "MemoryManager.h"
#include <xutility>
#include <new>


// 1.10.163: 0x140546af0
namespace f4m_140546af0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142ca2588[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* heap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_546af0 {
    ThreadScrapSTLAllocator_546af0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_546af0 {
};

struct ConsoleLambda {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* capture28;
    ConsoleLambda(const ConsoleLambda& other)
        : capture00(other.capture00), capture08(other.capture08), capture10(other.capture10),
          capture18(other.capture18), capture20(other.capture20), capture28(other.capture28) {}
};

struct ConsoleFunctionImpl {
    explicit ConsoleFunctionImpl(const ConsoleLambda& source)
        : vtable(DAT_142ca2588), callable(source) {}
    const void* vtable;
    ConsoleLambda callable;
    ThreadScrapAllocatorCopy_546af0 allocator;
};

struct ConsoleFunction {
    void* storage[3];
    void* impl;
};

// src: PC_PDB_2019 0x140546af0
void FUN_140546af0(ConsoleFunction* function, const ConsoleLambda& value)
{
    ThreadScrapSTLAllocator_546af0 allocator;
    void* block = allocator.allocate(sizeof(ConsoleFunctionImpl));
    function->impl = block ? new (block) ConsoleFunctionImpl(value) : 0;
}
}   // namespace f4m_140546af0

// 1.10.163: 0x140546c10
namespace f4m_140546c10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2548;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_8698aa50 {
    explicit ScriptArrayCallbackImpl_8698aa50(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142ca2548), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_8698aa507c43b9faeedde86dfe883944>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_8698aa50_ResetAlloc_140546c10(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_8698aa50));
    function->impl = new (block) ScriptArrayCallbackImpl_8698aa50(*lambda);
}
}   // namespace f4m_140546c10

// 1.10.163: 0x140546dd0
namespace f4m_140546dd0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_142ca2308;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_140546dd0(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_142ca2308;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_140546dd0

// 1.10.163: 0x140546e70
namespace f4m_140546e70 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142ca24c8[];

extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void* FUN_141b0e470(void* pool);
extern "C" void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_546e70 {
    ThreadScrapSTLAllocator_546e70() : unused(0) {}
    ThreadScrapSTLAllocator_546e70(const ThreadScrapSTLAllocator_546e70&) : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_546e70 {
};

struct ForEachLambda {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* capture28;
};

struct ForEachImpl {
    explicit ForEachImpl(const ForEachLambda& lambda)
        : vtable(DAT_142ca24c8), callable(lambda) {}
    const void* vtable;
    ForEachLambda callable;
    ThreadScrapAllocatorCopy_546e70 allocator;
};

struct ForEachFunc {
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* impl;
};

// src: PC_PDB_2019 0x140546e70
void FUN_140546e70(ForEachFunc* function, ForEachLambda& value, ThreadScrapSTLAllocator_546e70 allocator)
{
    ThreadScrapSTLAllocator_546e70 rebound(allocator);
    void* block = rebound.allocate(sizeof(ForEachImpl));
    function->impl = block ? new (block) ForEachImpl(value) : 0;
}
}   // namespace f4m_140546e70
