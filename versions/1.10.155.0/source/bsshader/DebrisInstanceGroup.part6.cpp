#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <functional>
#include <new>
#include <xutility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include <vector>
#include <memory>
#include <xmmintrin.h>

// @f4 0x142835490
// NVFlex::DebrisInstanceGroup::RemoveAll   debrisinstancegroup.cpp:138
namespace f4m_1428354a0 {
template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
    T* m_pObject;
};

class BSGeometry;

namespace NVFlex
{
template <class T, class Allocator = BSTArrayHeapAllocator>
class Array : public Allocator, public BSTArrayBase
{
public:
    class Iter
    {
    public:
        Iter(T* ap) : p(ap) {}
        Iter(const Iter& ar) : p(ar.p) {}
        bool operator!=(const Iter& ar) const { return p != ar.p; }
        bool operator==(const Iter& ar) const { return p == ar.p; }
        Iter& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
        T* p;
    };
    Iter begin() { return Iter(size == 0 ? 0 : static_cast<T*>(data)); }
    Iter end() { return Iter(size == 0 ? 0 : static_cast<T*>(data) + size); }
    // Q14: the first iterator is taken by value (it has a copy constructor), which keeps it in memory across
    // the loop as the game's code does; a plain loop over begin()/end() keeps it in a register.
    template <class F> void ForEachFrom(Iter aFirst, F aFunctor)
    {
        for (Iter itEnd = end(); aFirst != itEnd; ++aFirst)
            aFunctor(*aFirst);
    }
    template <class F> void ForEach(F aFunctor) { ForEachFrom(begin(), aFunctor); }
    void Clear()
    {
        if (data)
        {
            T* pItems = static_cast<T*>(data);
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

// Per-instance simulation data; only the flag word is needed here.
struct DebrisInstanceNodeData
{
    unsigned char pad_0000[0x108];
    unsigned __int64 uiFlags;   // 0x108
};

class DebrisInstanceNode : public NiRefObject
{
public:
    unsigned char pad_0010[0x138];
    DebrisInstanceNodeData* pData;   // 0x148
};

class DebrisInstanceData;

class DebrisInstanceDataOwner
{
public:
    unsigned char pad_0000[0x180];
};

class DebrisInstanceGroup : public DebrisInstanceDataOwner
{
public:
    void RemoveAll();

    DebrisInstanceData* m_visibleInstances;                 // 0x180 (a NiPointer in the game)
    BSGeometry* m_geometry;                                 // 0x188 (a NiPointer in the game)
    Array<NiPointer<DebrisInstanceNode> > m_instanceNodes;   // 0x190
};

// src: PC_PDB_2019 0x1428354a0
void DebrisInstanceGroup::RemoveAll()
{
    // Clear bit 35 of every node's flag word before the nodes are released.
    m_instanceNodes.ForEach([](NiPointer<DebrisInstanceNode>& arNode)
    {
        if (arNode)
            arNode->pData->uiFlags &= ~0x800000000ui64;
    });
    m_instanceNodes.Clear();
}
}
}   // namespace f4m_1428354a0

// @f4 0x142835560
// NVFlex::DebrisInstanceGroup::GetRenderPasses   debrisinstancegroup.cpp:153
namespace f4m_142835570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143097748[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
__declspec(noalias) void* NVFlex_DebrisInstanceGroup_GetRenderPasses(void*, void*);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(void);
}

struct Callable
{
    void* self;
    unsigned int* mode;
    void** acc;

    Callable(void* s, unsigned int& m, void** a) : self(s), mode(&m), acc(a) {}
    Callable(const Callable& o) : self(o.self), mode(o.mode), acc(o.acc) {}
};

struct Impl
{
    void* vftable;
    Callable callable;
};

struct FnObj
{
    uint8_t pad0[0x18];
    Impl* impl;
};

static inline Impl* AllocateImpl()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    Impl* p = (Impl*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, 0);
    if (p == nullptr)
        std::_Xbad_alloc();
    return p;
}

void NVFlex_DebrisInstanceGroup_GetRenderPasses_2(void* self, unsigned int auiRenderMode, void* apAccumulator)
{
    Callable c(self, auiRenderMode, &apAccumulator);
    FnObj fn;
    Impl* p = AllocateImpl();
    fn.impl = p;
    p->vftable = DAT_143097748;
    (&p->callable)[0] = c;
    NVFlex_DebrisInstanceGroup_GetRenderPasses(self, &fn);
}
}   // namespace f4m_142835570

// @f4 0x142835610
// NVFlex::DebrisInstanceGroup::GetRenderPasses_ShadowMapOrMask   debrisinstancegroup.cpp:164
namespace f4m_142835620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143097788[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
__declspec(noalias) void* NVFlex_DebrisInstanceGroup_GetRenderPasses(void*, void*);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(void);
}

struct Callable
{
    void* self;
    unsigned int* mode;
    void** acc;

    Callable(void* s, unsigned int& m, void** a) : self(s), mode(&m), acc(a) {}
    Callable(const Callable& o) : self(o.self), mode(o.mode), acc(o.acc) {}
};

struct Impl
{
    void* vftable;
    Callable callable;
};

struct FnObj
{
    uint8_t pad0[0x18];
    Impl* impl;
};

static inline Impl* AllocateImpl()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    Impl* p = (Impl*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, 0);
    if (p == nullptr)
        std::_Xbad_alloc();
    return p;
}

void NVFlex_DebrisInstanceGroup_GetRenderPasses_ShadowMapOrMask(void* self, unsigned int auiRenderMode, void* apAccumulator)
{
    Callable c(self, auiRenderMode, &apAccumulator);
    FnObj fn;
    Impl* p = AllocateImpl();
    fn.impl = p;
    p->vftable = DAT_143097788;
    (&p->callable)[0] = c;
    NVFlex_DebrisInstanceGroup_GetRenderPasses(self, &fn);
}
}   // namespace f4m_142835620

// @f4 0x142836670
// std::function<BSShaderProperty::RenderPassArray * __cdecl(void)>::function<BSShaderProperty::RenderPassArray * __cdecl(void)><<lambda_8e243b3fe42ff88cc62e562568eaa66a> >   functional:673
namespace f4m_142836680 {
// Globals and helpers referenced by this function, named by their addresses.
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143097748;   // vftable of the stored std::function implementation

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* a, unsigned long long b, unsigned long long c, unsigned long long d);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

void* std_function_ctor_2(void* thisPtr, void* arg2) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* raw = MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, 0);
    if (!raw)
        std::_Xbad_alloc();

    void** obj = (void**)raw;
    obj[0] = (void*)&DAT_143097748;
    obj[1] = ((void**)arg2)[0];
    obj[2] = ((void**)arg2)[1];
    obj[3] = ((void**)arg2)[2];
    ((void**)thisPtr)[3] = raw;
    return thisPtr;
}
}   // namespace f4m_142836680

// @f4 0x142836790
// std::function<BSShaderProperty::RenderPassArray * __cdecl(void)>::function<BSShaderProperty::RenderPassArray * __cdecl(void)><<lambda_cc5f5a556d6959c44540ecb786b50983> >   functional:673
namespace f4m_1428367a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_143097788[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct RenderPassCapture
{
    void* shaderProperty;
    void* renderContext;
    void* renderPasses;
};

struct RenderPassCallable
{
    const void* const* vtable;
    RenderPassCapture capture;
    void* allocatorState;
};

struct RenderPassFunction
{
    uint64_t inlineStorage[3];
    RenderPassCallable* callable;

    RenderPassFunction* std_function_ctor_3(const RenderPassCapture& capture);
};

RenderPassFunction* RenderPassFunction::std_function_ctor_3(const RenderPassCapture& capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    RenderPassCallable* implementation = static_cast<RenderPassCallable*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(RenderPassCallable), 0, false));
    if (!implementation)
        std::_Xbad_alloc();

    implementation->vtable = DAT_143097788;
    implementation->capture = capture;
    callable = implementation;
    return this;
}
}   // namespace f4m_1428367a0

// @f4 0x142836cd0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_N   xmemory0:22
namespace f4m_142836ce0 {
// std_Allocate_5: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836ce0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836ce0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836ce0* std_Allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836ce0) < a_count ||
               (block = HeapAllocate_142836ce0(a_count * sizeof(Item_142836ce0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836ce0*>(block);
}
}   // namespace f4m_142836ce0

// @f4 0x142836db0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_N   xmemory0:22
namespace f4m_142836dc0 {
// std_Allocate_7: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836dc0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836dc0* std_Allocate_7(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836dc0) < a_count ||
               (block = HeapAllocate_142836dc0(a_count * sizeof(Item_142836dc0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836dc0*>(block);
}
}   // namespace f4m_142836dc0

// @f4 0x1428370c0
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e56   functional:514
namespace f4m_1428370d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143097748;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Do_alloc_3(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143097748;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_1428370d0

// @f4 0x142837180
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ec   functional:514
namespace f4m_142837190 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143097788;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Do_alloc_4(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143097788;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_142837190

// @f4 0x142837390
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_8e243b3fe42ff88cc62e562568eaa66a> >   functional:514
namespace f4m_1428373a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143097748;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_3(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143097748;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_1428373a0

// @f4 0x142837450
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_cc5f5a556d6959c44540ecb786b50983> >   functional:514
namespace f4m_142837460 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143097788;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_4(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143097788;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_142837460

// @f4 0x142837660
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,std::allocator<std::   functional:514
namespace f4m_142837670 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143097748;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_alloc_3(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143097748;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_142837670

// @f4 0x142837720
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_cc5f5a556d6959c44540ecb786b50983>,std::allocator<std::   functional:514
namespace f4m_142837730 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_143097788;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_alloc_4(Callback* callback, Closure& closure)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &DAT_143097788;
    object->closure = closure;
    callback->implementation = object;
}
}   // namespace f4m_142837730

// @f4 0x142838940
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st
namespace f4m_142838950 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430975c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_1430975c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838950

// @f4 0x1428389e0
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st
namespace f4m_1428389f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_1430975c8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct RenderPassFactoryBase
{
    const void* const* dispatch;

    RenderPassFactoryBase* std_Func_impl_scalar_deleting_destructor_7(uint32_t destructionFlags);
};

RenderPassFactoryBase* RenderPassFactoryBase::std_Func_impl_scalar_deleting_destructor_7(uint32_t destructionFlags)
{
    dispatch = DAT_1430975c8;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1428389f0

// @f4 0x1428390e0
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1428390f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097748[];

Object* std_Func_impl_Copy_4(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097748;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1428390f0

// @f4 0x1428391d0
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1428391e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097788[];

Object* std_Func_impl_Copy_6(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097788;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1428391e0

// @f4 0x1428394f0
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839500 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_cc5f5a55...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambdacc5f5a55FuncImpl
{
    virtual Lambdacc5f5a55FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacc5f5a55FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacc5f5a55FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdacc5f5a55FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839500

// @f4 0x142839550
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839560 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Stored callable of a std::function kept on the game heap; the destructor is virtual slot 5.
class StoredCallable
{
public:
    virtual void Copy();
    virtual void Move();
    virtual void Call(uint32_t value);
    virtual void Target();
    virtual void DeleteThis(bool deallocate);
    virtual ~StoredCallable();

    void std_Func_impl_Delete_this(bool deallocate);
};

// Destroys the callable and, when asked to, returns its memory to the heap.
void StoredCallable::std_Func_impl_Delete_this(bool deallocate)
{
    this->~StoredCallable();
    if (deallocate)
        GameHeapFree(this);
}
}   // namespace f4m_142839560

// @f4 0x142839600
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839610 {
class RenderPassArray;

// The renderer this callback asks for passes.
class PassSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual RenderPassArray* GetPasses(void* geometry, uint32_t technique, void* material);
};

struct PassOwner;

inline PassSource* GetSource(PassOwner* owner) {
    return *reinterpret_cast<PassSource**>(reinterpret_cast<char*>(owner) + 0x138);
}

inline void* GetGeometry(PassOwner* owner) {
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(owner) + 0x188);
}

// The captures of the callback: the owner, the technique and the material.
struct PassCallback {
    void* vtable;
    PassOwner* owner;
    uint32_t* technique;
    void** material;
};

// Runs the callback: asks the owner's renderer for the passes of its geometry.
RenderPassArray* std_Func_impl_Do_call_4(PassCallback* callback) {
    return GetSource(callback->owner)->GetPasses(GetGeometry(callback->owner), *callback->technique, *callback->material);
}
}   // namespace f4m_142839610

// @f4 0x142839640
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839650 {
class PassGeometry;
class PassAccumulator;
class BSShaderProperty {
public:
    class RenderPassArray;
    struct Dispatch {
        void* earlierSlots[44];
        RenderPassArray* (*buildPasses)(BSShaderProperty*, PassGeometry*, unsigned int, PassAccumulator*);
    };
    const Dispatch* dispatch;
};

struct DebrisPassState {
    char prefix[0x138];
    BSShaderProperty* property;
    char beforeGeometry[0x48];
    PassGeometry* geometry;
    template<class Callback>
    void Bind(Callback& callback, unsigned int& flags, PassAccumulator*& accumulator);
};

// src: PC_PDB_2019 0x142839650
template<class Callback>
void DebrisPassState::Bind(Callback& callback, unsigned int& flags, PassAccumulator*& accumulator)
{
    callback = [this, &flags, &accumulator]() -> BSShaderProperty::RenderPassArray* {
        auto currentProperty = property;
        auto currentGeometry = geometry;
        return currentProperty->dispatch->buildPasses(currentProperty, currentGeometry, flags, accumulator);
    };
}

typedef std::function<BSShaderProperty::RenderPassArray*()> RenderPassCallback;
template void DebrisPassState::Bind(RenderPassCallback&, unsigned int&, PassAccumulator*&);
}   // namespace f4m_142839650

// @f4 0x142839680
// std::_Callable_base<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>::_Get   xrefwrap:326
namespace f4m_142839690 {
void* std_Callable_base_Get(void* self) {
    return self;
}
}   // namespace f4m_142839690

// @f4 0x142839690
// std::_Callable_base<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>::_Get   xrefwrap:321
namespace f4m_1428396a0 {
void* std_Callable_base_Get_2(void* self) {
    return self;
}
}   // namespace f4m_1428396a0

// @f4 0x1428396a0
// std::_Callable_base<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>::_Get   xrefwrap:326
namespace f4m_1428396b0 {
void* std_Callable_base_Get_3(void* self) {
    return self;
}
}   // namespace f4m_1428396b0

// @f4 0x1428396b0
// std::_Callable_base<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>::_Get   xrefwrap:321
namespace f4m_1428396c0 {
void* std_Callable_base_Get_4(void* self) {
    return self;
}
}   // namespace f4m_1428396c0

// @f4 0x1428396c0
// std::_Callable_base<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>::_Get   xrefwrap:326
namespace f4m_1428396d0 {
void* std_Callable_base_Get_5(void* self) {
    return self;
}
}   // namespace f4m_1428396d0

// @f4 0x1428396d0
// std::_Callable_base<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>::_Get   xrefwrap:321
namespace f4m_1428396e0 {
void* std_Callable_base_Get_6(void* self) {
    return self;
}
}   // namespace f4m_1428396e0

// @f4 0x1428396e0
// std::_Callable_base<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>::_Get   xrefwrap:326
namespace f4m_1428396f0 {
void* std_Callable_base_Get_7(void* self) {
    return self;
}
}   // namespace f4m_1428396f0

// @f4 0x1428396f0
// std::_Callable_base<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>::_Get   xrefwrap:321
namespace f4m_142839700 {
void* std_Callable_base_Get_8(void* self) {
    return self;
}
}   // namespace f4m_142839700

// @f4 0x142839700
// std::_Callable_base<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>::_Get   xrefwrap:326
namespace f4m_142839710 {
void* std_Callable_base_Get_9(void* self) {
    return self;
}
}   // namespace f4m_142839710

// @f4 0x142839710
// std::_Callable_base<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>::_Get   xrefwrap:321
namespace f4m_142839720 {
void* std_Callable_base_Get_10(void* self) {
    return self;
}
}   // namespace f4m_142839720

// @f4 0x142839720
// std::_Callable_base<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>::_Get   xrefwrap:326
namespace f4m_142839730 {
void* std_Callable_base_Get_11(void* self) {
    return self;
}
}   // namespace f4m_142839730

// @f4 0x142839730
// std::_Callable_base<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>::_Get   xrefwrap:321
namespace f4m_142839740 {
void* std_Callable_base_Get_12(void* self) {
    return self;
}
}   // namespace f4m_142839740

// @f4 0x142839740
// std::_Callable_base<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>::_Get   xrefwrap:326
namespace f4m_142839750 {
void* std_Callable_base_Get_13(void* self) {
    return self;
}
}   // namespace f4m_142839750

// @f4 0x142839750
// std::_Callable_base<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>::_Get   xrefwrap:321
namespace f4m_142839760 {
void* std_Callable_base_Get_14(void* self) {
    return self;
}
}   // namespace f4m_142839760

// @f4 0x142839760
// std::_Callable_base<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>::_Get   xrefwrap:326
namespace f4m_142839770 {
void* std_Callable_base_Get_15(void* self) {
    return self;
}
}   // namespace f4m_142839770

// @f4 0x142839770
// std::_Callable_base<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>::_Get   xrefwrap:321
namespace f4m_142839780 {
void* std_Callable_base_Get_16(void* self) {
    return self;
}
}   // namespace f4m_142839780

// @f4 0x1428397e0
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1428397f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397f0

// @f4 0x1428397f0
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142839800

// @f4 0x142839a30
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839a40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097748[];

Object* std_Func_impl_Move_5(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097748;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_142839a40

// @f4 0x142839b20
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839b30 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_143097788[];

Object* std_Func_impl_Move_7(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097788;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_142839b30

// @f4 0x142839cb0
// std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839cc0 {
// src: reasoned name

extern unsigned char DAT_1438c8490[];

void* std_Func_impl_Target_type_7()
{
    return DAT_1438c8490;
}
}   // namespace f4m_142839cc0

// @f4 0x142839cc0
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839cd0 {
// src: reasoned name

extern unsigned char DAT_1438c8550[];

void* std_Func_impl_Target_type_8()
{
    return DAT_1438c8550;
}
}   // namespace f4m_142839cd0

// @f4 0x142839f80
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_N   xmemory0:590
namespace f4m_142839f90 {
// std_allocator_allocate_3: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142839f90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142839f90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142839f90 {
    Item_142839f90* std_allocator_allocate_3(size_t a_count);
};

Item_142839f90* Allocator_142839f90::std_allocator_allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142839f90) < a_count ||
               (block = HeapAllocate_142839f90(a_count * sizeof(Item_142839f90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142839f90*>(block);
}
}   // namespace f4m_142839f90

// @f4 0x14283a060
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_N   xmemory0:590
namespace f4m_14283a070 {
// std_allocator_allocate_5: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14283a070 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14283a070(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14283a070 {
    Item_14283a070* std_allocator_allocate_5(size_t a_count);
};

Item_14283a070* Allocator_14283a070::std_allocator_allocate_5(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14283a070) < a_count ||
               (block = HeapAllocate_14283a070(a_count * sizeof(Item_14283a070))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14283a070*>(block);
}
}   // namespace f4m_14283a070

// @f4 0x14283a2e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_cc5f5a556d6959c44540ecb786b50983>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_N   xmemory0:585
namespace f4m_14283a2f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a2f0

// @f4 0x14283a320
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   xmemory0:585
namespace f4m_14283a330 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a330
