#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <atomic>


// 1.10.163: 0x140553040
namespace f4m_140553040 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char DAT_142ca2170[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer_140553040(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, timerID, remaining);
    return 1;
}
}   // namespace f4m_140553040

// 1.10.163: 0x140553080
namespace f4m_140553080 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140534550(void*);

void FUN_140553080(Object* apArg1)
{
    FUN_140534550(&apArg1->m8);
}
}   // namespace f4m_140553080

// 1.10.163: 0x140553090
namespace f4m_140553090 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tGame-time timer %u expires in %.2f hours"
extern const char DAT_142ca21a0[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer_140553090(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, timerID, remaining);
    return 1;
}
}   // namespace f4m_140553090

// 1.10.163: 0x1405530d0
namespace f4m_1405530d0 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char DAT_142ca2170[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer_1405530d0(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, timerID, remaining);
    return 1;
}
}   // namespace f4m_1405530d0

// 1.10.163: 0x140553110
namespace f4m_140553110 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char DAT_142ca2170[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer_140553110(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, timerID, remaining);
    return 1;
}
}   // namespace f4m_140553110

// 1.10.163: 0x140553150
namespace f4m_140553150 {
void FUN_140537670(void*, void*);

void FUN_140553150(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_140537670(rcx, rdx);
}
}   // namespace f4m_140553150

// 1.10.163: 0x140553160
namespace f4m_140553160 {
struct Arg2;
struct Arg1;

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_140534d00(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_140553160(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	FUN_140534d00(auiArg0 + 8, apArg1->u0, apArg2->u0);
}
}   // namespace f4m_140553160

// 1.10.163: 0x140553170
namespace f4m_140553170 {
// console log the timer dump prints to
extern void* DAT_1458e0ae0;
// "\tGame-time timer %u expires in %.2f hours"
extern const char DAT_142ca21a0[];
// formatted print to the console log
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer_140553170(const void* context, const uint32_t& timerID, const float& remaining)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, timerID, remaining);
    return 1;
}
}   // namespace f4m_140553170

// 1.10.163: 0x1405531b0
namespace f4m_1405531b0 {
void FUN_1405377c0(void*, void*);

void FUN_1405531b0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_1405377c0(rcx, rdx);
}
}   // namespace f4m_1405531b0

// 1.10.163: 0x1405531d0
namespace f4m_1405531d0 {
void FUN_1405379d0(void*, void*);

void FUN_1405531d0(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_1405379d0(rcx, rdx);
}
}   // namespace f4m_1405531d0

// 1.10.163: 0x140553220
namespace f4m_140553220 {
void FUN_14054bd20(void*, void*);

void FUN_140553220(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    FUN_14054bd20(rcx, rdx);
}
}   // namespace f4m_140553220

// 1.10.163: 0x1405538a0
namespace f4m_1405538a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2448;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2448;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_1405538a0

// 1.10.163: 0x140553940
namespace f4m_140553940 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2388;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3265f8f8f18f753faed2cfea48d6fee5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_3265f8f8_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2388;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_140553940

// 1.10.163: 0x1405539c0
namespace f4m_1405539c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2748;   // the _Func_impl vtable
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

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2748), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(where);
}
}   // namespace f4m_1405539c0

// 1.10.163: 0x140553a30
namespace f4m_140553a30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2788;   // the _Func_impl vtable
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

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2788), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(where);
}
}   // namespace f4m_140553a30

// 1.10.163: 0x140553aa0
namespace f4m_140553aa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2588;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2588;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140553aa0

// 1.10.163: 0x140553b40
namespace f4m_140553b40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* DAT_142ca22c8[];

Object* FUN_140553b40(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142ca22c8;
	return pObject;
}
}   // namespace f4m_140553b40

// 1.10.163: 0x140553ba0
namespace f4m_140553ba0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2648;   // the _Func_impl vtable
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

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2648), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(where);
}
}   // namespace f4m_140553ba0

// 1.10.163: 0x140553c10
namespace f4m_140553c10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca26c8;   // the _Func_impl vtable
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

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca26c8), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(where);
}
}   // namespace f4m_140553c10

// 1.10.163: 0x140553c80
namespace f4m_140553c80 {
// Clone of a std::function implementation object that holds a three-pointer lambda and a thread
// scrap-heap allocator (vtable: src: RTTI). Allocates from the thread's scrap heap when no
// storage is given, then copies the vtable and the captured values.
class HeapManager;
class ScrapHeap;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int* state);
ScrapHeap* FUN_141b0e470(HeapManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, uint32_t size, uint32_t alignment);

extern const void* DAT_142ca2548[];

struct CapturedValues
{
    void* unk00;
    void* unk08;
    void* unk10;
};

// Stands in for BSTThreadScrapSTLAllocator: allocates from the calling thread's scrap heap.
struct ScrapAllocator
{
    ~ScrapAllocator() {}
    void* Allocate(uint32_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), size, 8);
    }
};

struct ScrapFunctionImpl
{
    const void* const* vtable;
    CapturedValues callee;
    void* allocator;

    ScrapFunctionImpl* FUN_140553c80(void* where) const;
};

ScrapFunctionImpl* ScrapFunctionImpl::FUN_140553c80(void* where) const
{
    where = where ? where : ScrapAllocator().Allocate(sizeof(ScrapFunctionImpl));
    ScrapFunctionImpl* copy = static_cast<ScrapFunctionImpl*>(where);
    if (copy)
    {
        copy->vtable = DAT_142ca2548;
        copy->callee = callee;
    }
    return copy;
}
}   // namespace f4m_140553c80

// 1.10.163: 0x140553d10
namespace f4m_140553d10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9ef11ac1...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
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
    Lambda9ef11ac1FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda9ef11ac1 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda9ef11ac1FuncImpl* Lambda9ef11ac1FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda9ef11ac1FuncImpl(callee);
    return static_cast<Lambda9ef11ac1FuncImpl*>(where);
}
}   // namespace f4m_140553d10

// 1.10.163: 0x140553d80
namespace f4m_140553d80 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a268fc89...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca27c8;   // the _Func_impl vtable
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

struct Lambdaa268fc89
{
};

struct Lambdaa268fc89FuncImpl
{
    template <class Other>
    Lambdaa268fc89FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca27c8), callee(func), allocator(al)
    {
    }
    Lambdaa268fc89FuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa268fc89 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa268fc89FuncImpl* Lambdaa268fc89FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa268fc89FuncImpl(callee);
    return static_cast<Lambdaa268fc89FuncImpl*>(where);
}
}   // namespace f4m_140553d80

// 1.10.163: 0x140553df0
namespace f4m_140553df0 {
struct ScrapHeap;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const unsigned char DAT_142ca25c8[];

void FUN_141b0f450(void* buffer, unsigned* fence);
ScrapHeap* FUN_141b0e470(void* buffer);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

// Stateless scrap-heap allocator used by the std::function implementation.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
    uint32_t allocationCount;

    ThreadScrapAllocator() {}
    ThreadScrapAllocator(const ThreadScrapAllocator&) {}

    void* Allocate(size_t bytes, size_t alignment) const
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), bytes, alignment);
    }
};

// Callable held by the ForEachResult(unsigned, float) std::function.  // src: PDB 1.10.155
struct ForEachCallable
{
    const void* vftable;
    ThreadScrapAllocator allocator;
};

// Base of the callable, the type returned by _Move.  // src: PDB 1.10.155
struct FuncBase
{
    const void* vftable;
};

// _Move of the ForEachResult(unsigned, float) lambda functor: relocate into
// caller storage when provided, otherwise clone into a fresh scrap block.  // src: PDB 1.10.155
FuncBase* FUN_140553df0(ForEachCallable* self, FuncBase* storage)
{
    int initState;
    reinterpret_cast<std::atomic<int>*>(&initState)->store(0, std::memory_order_relaxed);

    if (!storage)
        storage = static_cast<FuncBase*>(self->allocator.Allocate(sizeof(ForEachCallable), __alignof(ForEachCallable)));

    if (storage)
        storage->vftable = DAT_142ca25c8;

    return storage;
}
}   // namespace f4m_140553df0

// 1.10.163: 0x140553e60
namespace f4m_140553e60 {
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
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_ba9be308_Move(const ScriptArrayCallbackImpl6* impl, void* where)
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
}   // namespace f4m_140553e60

// 1.10.163: 0x140553f00
namespace f4m_140553f00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142ca2308;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_140553f00(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_140553f00(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_142ca2308;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_140553f00

// 1.10.163: 0x140553f80
namespace f4m_140553f80 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_beab7441...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2808;   // the _Func_impl vtable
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

struct Lambdabeab7441
{
};

struct Lambdabeab7441FuncImpl
{
    template <class Other>
    Lambdabeab7441FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2808), callee(func), allocator(al)
    {
    }
    Lambdabeab7441FuncImpl* _Move(void* where);

    const void* vftable;
    Lambdabeab7441 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdabeab7441FuncImpl* Lambdabeab7441FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdabeab7441FuncImpl(callee);
    return static_cast<Lambdabeab7441FuncImpl*>(where);
}
}   // namespace f4m_140553f80

// 1.10.163: 0x140553ff0
namespace f4m_140553ff0 {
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
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_d628282d_Move(const ScriptArrayCallbackImpl6* impl, void* where)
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
}   // namespace f4m_140553ff0
