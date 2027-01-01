#include "f4_common.h"
#include <new>
#include <intrin.h>


// 1.10.163: 0x140552030
namespace f4m_140552030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2608;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda9ef11ac1
{
};

struct Lambda9ef11ac1FuncImpl
{
    template <class Other>
    Lambda9ef11ac1FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2608), callee(func), allocator(al)
    {
    }
    Lambda9ef11ac1FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(where);
}
}   // namespace f4m_140552030

// 1.10.163: 0x1405520a0
namespace f4m_1405520a0 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult,
// unsigned int, float> for this capture-less lambda
extern const void* const DAT_142ca27c8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

struct ForEachResultCallbackImpl {
    const void* vtable;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, BSContainer::ForEachResult, ...>::_Copy):
// copies the stored lambda into the given storage, or into a block from the thread's scrap heap
ForEachResultCallbackImpl* FUN_1405520a0(const ForEachResultCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ForEachResultCallbackImpl* copy = static_cast<ForEachResultCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ForEachResultCallbackImpl*>(allocator.allocate(sizeof(ForEachResultCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca27c8;
    }
    return copy;
}
}   // namespace f4m_1405520a0

// 1.10.163: 0x140552110
namespace f4m_140552110 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b0b33eca...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca25c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab0b33eca
{
};

struct Lambdab0b33ecaFuncImpl
{
    template <class Other>
    Lambdab0b33ecaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca25c8), callee(func), allocator(al)
    {
    }
    Lambdab0b33ecaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdab0b33eca callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdab0b33ecaFuncImpl* Lambdab0b33ecaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdab0b33ecaFuncImpl(callee);
    return static_cast<Lambdab0b33ecaFuncImpl*>(where);
}
}   // namespace f4m_140552110

// 1.10.163: 0x140552180
namespace f4m_140552180 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2488;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba9be308207c335d9f716b9c88a731e2>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2488;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140552180

// 1.10.163: 0x140552310
namespace f4m_140552310 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca24c8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_d628282d615ee146795c281527b66ba1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca24c8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140552310

// 1.10.163: 0x1405523b0
namespace f4m_1405523b0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2348;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2348;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_1405523b0

// 1.10.163: 0x140552440
namespace f4m_140552440 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2508;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2508;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140552440

// 1.10.163: 0x1405524e0
namespace f4m_1405524e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>,
// BSContainer::ForEachResult, unsigned int, float>, virtual slot 0: _Copy (VS2012 <functional>: clone into the
// given storage or a fresh thread scrap heap block).

extern const void* DAT_142ca2688;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct ForEachLambda
{
};

struct ForEachLambdaFuncImpl
{
    template <class Other>
    ForEachLambdaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2688), callee(func), allocator(al)
    {
    }
    ForEachLambdaFuncImpl* _Copy(void* where);

    const void* vftable;
    ForEachLambda callee;
    BSTThreadScrapSTLAllocator allocator;
};

ForEachLambdaFuncImpl* ForEachLambdaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) ForEachLambdaFuncImpl(callee);
    return static_cast<ForEachLambdaFuncImpl*>(where);
}
}   // namespace f4m_1405524e0

// 1.10.163: 0x140552ec0
namespace f4m_140552ec0 {
void FUN_140537530(void*, void*);

void FUN_140552ec0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_140537530(rcx, rdx);
}
}   // namespace f4m_140552ec0

// 1.10.163: 0x140552f20
namespace f4m_140552f20 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char DAT_142ca2170[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer_140552f20(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, timerID, remaining);
    return 1;
}
}   // namespace f4m_140552f20

// 1.10.163: 0x140552fa0
namespace f4m_140552fa0 {
void FUN_140537b20(void*, void*);

void FUN_140552fa0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_140537b20(rcx, rdx);
}
}   // namespace f4m_140552fa0

// 1.10.163: 0x140552fb0
namespace f4m_140552fb0 {
class SubObject
{
public:
    const char* FUN_141b41fe0();
};

struct Node
{
    unsigned char unknown000[0x4c];
    uint8_t enabled;
    unsigned char unknown04D[0x1bb];
    SubObject unknown208;
};

extern char DAT_142c4bb83[];
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* logger, const char* format, const char* name, const char* status);

void FUN_140552fb0(void* context, Node* const& object)
{
    Node* node = object;
    SubObject* sub = &node->unknown208;
    uint8_t enabled = node->enabled;
    const char* name = sub->FUN_141b41fe0();
    FUN_141262e90(DAT_1458e0ae0, "   %s %s", name, enabled ? ": ENABLED" : DAT_142c4bb83);
}
}   // namespace f4m_140552fb0
