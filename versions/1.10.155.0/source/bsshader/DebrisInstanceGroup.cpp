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

// @f4 0x142835290
// NVFlex::DebrisInstanceGroup::~DebrisInstanceGroup   debrisinstancegroup.cpp:86
namespace f4m_1428352a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x178];
    Object3* m180; // +0x180
    Object2* m188; // +0x188
    unsigned char m190; // +0x190
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143097338[];
void NVFlex_DebrisInstanceGroup_RemoveAll(Object*);
void BSTArray_dtor(void*);
void NVFlex_DebrisInstanceDataOwner_dtor(void*);

void NVFlex_DebrisInstanceGroup_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_143097338;
    NVFlex_DebrisInstanceGroup_RemoveAll(apArg1);
    BSTArray_dtor(&apArg1->m190);
    Object2* hoist0 = apArg1->m188;
    if (hoist0 != 0)
    {
        Object2* value3 = hoist0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m188->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m180 != 0)
    {
        Object3* value5 = apArg1->m180;
        if (_InterlockedDecrement((long*)&apArg1->m180->m8) == 0)
        {
            value5->vf1();
        }
    }
    NVFlex_DebrisInstanceDataOwner_dtor(apArg1);
}
}   // namespace f4m_1428352a0

// @f4 0x142835300
// NVFlex::DebrisInstanceGroup::CullInstances   debrisinstancegroup.cpp:94
namespace f4m_142835310 {
extern const void* DAT_1430976c8[];

struct DebrisPredicateStorage
{
    const void* vtable;
    void* capture;
    void* reserved;
    DebrisPredicateStorage* implementation;
};

extern void NVFlex_DebrisInstanceGroup_CullInstances(void* collection, DebrisPredicateStorage* predicate);

// src: reasoned name; constructs a captured debris predicate and visits the collection.
void VisitDebrisWithCapturedPredicate(void* collection, void* capture)
{
    DebrisPredicateStorage predicate;
    predicate.vtable = DAT_1430976c8;
    predicate.capture = capture;
    predicate.implementation = &predicate;
    NVFlex_DebrisInstanceGroup_CullInstances(collection, &predicate);
}
}   // namespace f4m_142835310

// @f4 0x142835340
// NVFlex::DebrisInstanceGroup::CullInstances   debrisinstancegroup.cpp:105
namespace f4m_142835350 {
extern const void* DAT_143097708[];

struct DebrisPredicateStorage
{
    const void* vtable;
    void* capture;
    void* reserved;
    DebrisPredicateStorage* implementation;
};

extern void NVFlex_DebrisInstanceGroup_CullInstances(void* collection, DebrisPredicateStorage* predicate);

// src: reasoned name; constructs a captured debris predicate and visits the collection.
void VisitDebrisWithCapturedFilter(void* collection, void* capture)
{
    DebrisPredicateStorage predicate;
    predicate.vtable = DAT_143097708;
    predicate.capture = capture;
    predicate.implementation = &predicate;
    NVFlex_DebrisInstanceGroup_CullInstances(collection, &predicate);
}
}   // namespace f4m_142835350

// @f4 0x142835380
// NVFlex::DebrisInstanceGroup::Add   debrisinstancegroup.cpp:116
namespace f4m_142835390 {
extern void* DAT_142c4a948;
extern uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_142835390 {
    void* m_o0;
    void* m_o8;
};

struct SubObj_142835390 {
    uint8_t m_o0[0x108];
    uint64_t m_o108;
};

struct ElemObj_142835390 {
    uint8_t m_o0[8];
    long m_o8;
    uint8_t m_oC[0x148 - 0xC];
    SubObj_142835390* m_o148;
};

struct Array_142835390 {
    ElemObj_142835390** m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint8_t m_o10[1];
};

struct This_142835390 {
    uint8_t m_o0[0x190];
    Array_142835390 m_o190;
};

void NVFlex_DebrisInstanceGroup_Add(This_142835390* self, ElemObj_142835390* a2) {
    Array_142835390* arr = &self->m_o190;
    Functor_142835390 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = arr;
    uint32_t idx = BSTArrayBase_AddUninitialized(&arr->m_o10, &functor, arr->m_o8, 8);
    if (idx != 0xFFFFFFFFu) {
        ElemObj_142835390** elem = &arr->m_o0[idx];
        if (elem) {
            *elem = a2;
            if (a2) {
                _InterlockedIncrement(&a2->m_o8);
            }
        }
    }
    a2->m_o148->m_o108 |= 0x800000000ULL;
}
}   // namespace f4m_142835390

// @f4 0x142835410
// NVFlex::DebrisInstanceGroup::Remove   debrisinstancegroup.cpp:125
namespace f4m_142835420 {
// src: PC_PDB_2019 0x142835420
template <class T> class NiPointer
{
public:
    T* get() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase
{
public:
    template <class U> unsigned int Find(U* const& arItem) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if (((T*)this->data)[i].get() == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);
};

namespace NVFlex {

class DebrisInstanceNode;

struct DebrisRenderData_x
{
    char pad[0x108];
    unsigned __int64 uiFlags; // 0x108
};

class DebrisInstanceNode
{
public:
    char pad[0x148];
    DebrisRenderData_x* pRenderData; // 0x148
};

class DebrisInstanceGroup
{
public:
    void Remove(DebrisInstanceNode* instance);
    char pad[0x190];
    BSTArray<NiPointer<DebrisInstanceNode>, BSTArrayHeapAllocator> kInstances; // 0x190
};

void DebrisInstanceGroup::Remove(DebrisInstanceNode* instance)
{
    unsigned int uiIndex = kInstances.Find(instance);
    if (uiIndex != (unsigned int)-1)
    {
        kInstances.RemoveFast(uiIndex, 1);
        instance->pRenderData->uiFlags &= ~((unsigned __int64)1 << 35);
    }
}

}
}   // namespace f4m_142835420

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

// @f4 0x142835af0
// NVFlex::DebrisInstanceGroupPass::~DebrisInstanceGroupPass   debrisinstancegroup.cpp:279
namespace f4m_142835b00 {
extern "C" void* DAT_143097550;
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct Ref_142835b00 {
    void* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Cls_142835b00 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Ref_142835b00* ref18;
};

extern "C" void NVFlex_DebrisInstanceGroupPass_dtor(Cls_142835b00* self)
{
    self->vtable = &DAT_143097550;
    Ref_142835b00* ref = self->ref18;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vt[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_142835b00

// @f4 0x142835b40
// NVFlex::DebrisInstanceGroupPass::Render   debrisinstancegroup.cpp:286
namespace f4m_142835b50 {
struct Object;
struct Type1_10;
struct Localm28;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x4c];
	unsigned char u4c;
};

struct Localm28
{
	void** pVtable;
	void* p8;
	char pad10[0x8];
	void* p18;
};

extern void* DAT_143097808[];
void NVFlex_DebrisInstanceGroupPass_Render(Object*, void*);

void NVFlex_DebrisInstanceGroupPass_Render_2(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm28 kLocalm28;
	if (apThis->p10->u4c == (unsigned int)auiArg2)
	{
	kLocalm28.pVtable = DAT_143097808;
	kLocalm28.p8 = &auiArg1;
	kLocalm28.p18 = &kLocalm28;
	NVFlex_DebrisInstanceGroupPass_Render(apThis, &kLocalm28);
	}
}
}   // namespace f4m_142835b50

// @f4 0x142835b90
// NVFlex::DebrisInstanceGroupPass::Render   debrisinstancegroup.cpp:310
namespace f4m_142835ba0 {
uint64_t NVFlex_DebrisInstanceGroupPass_Render(uint64_t, uint64_t);

extern unsigned char DAT_143097848[];

uint64_t NVFlex_DebrisInstanceGroupPass_Render_3(uint64_t arg1)
{
    struct LocalRecord1 {
        uint64_t value0;
        uint8_t unusedData8[16];
        uint64_t value18;
    };
    LocalRecord1 localRecord1;
    localRecord1.value0 = reinterpret_cast<uintptr_t>(DAT_143097848);
    localRecord1.value18 = reinterpret_cast<uintptr_t>(&localRecord1);
    const uint64_t callResult311 = NVFlex_DebrisInstanceGroupPass_Render(arg1, reinterpret_cast<uintptr_t>(&localRecord1));
    return callResult311;
}
}   // namespace f4m_142835ba0

// @f4 0x142835f90
// <lambda_0f372fe2caf63a32ad7be51a11219d8b>::operator()   debrisinstancegroup.cpp:325
namespace f4m_142835fa0 {
struct Element142835fa0 {
    uint8_t data[0x90];
};

struct ElementArray142835fa0 {
    Element142835fa0* entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Target142835fa0 {
    uint8_t unk00[0x10];
    void* sink;
};

struct Uploader142835fa0 {
    std::function<void(uint32_t)>* callback;
    Target142835fa0* target;
};

extern uint8_t BSGraphics_gRenderer[];

void BSGraphics_Renderer_SetInstanceTransformConstants(void* buffer, const void* source, uint32_t size);
void BSBatchRenderer_RenderPassInstanceGroup(void* sink, uint32_t count);

// Sends the elements in batches of up to 455 through the shared buffer, reporting each batch.
void lambda_0f372fe2_op_call(Uploader142835fa0* uploader, ElementArray142835fa0* elements)
{
    uint32_t done = 0;
    uint32_t left = elements->size;
    while (left) {
        uint32_t count = 0x1c7;
        if (left < count)
            count = left;
        BSGraphics_Renderer_SetInstanceTransformConstants(BSGraphics_gRenderer, &elements->entries[done], count * sizeof(Element142835fa0));
        (*uploader->callback)(count);
        BSBatchRenderer_RenderPassInstanceGroup(uploader->target->sink, count);
        done += count;
        left = elements->size - done;
    }
}
}   // namespace f4m_142835fa0

// @f4 0x142836050
// <lambda_1f72d51fa531c1d14b89b0a15ffe45c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142836060 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1f72d51f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142836060

// @f4 0x1428360e0
// <lambda_12257d4a13765fd279247a4b8a4fb2f3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428360f0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_12257d4a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428360f0

// @f4 0x142836100
// <lambda_12257d4a13765fd279247a4b8a4fb2f3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142836110 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_12257d4a(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142836110

// @f4 0x1428364a0
// std::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &)>::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloc   functional:673
namespace f4m_1428364b0 {
// src: PC_PDB_2019 0x1428364b0
// std::function<void (const BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>&)> built
// from a lambda of BSShader/DebrisInstanceGroup.cpp: the VS2012 <functional> constructor allocates the
// _Func_impl<_Callable_obj<lambda>, std::allocator<...>> with the game's operator new, constructs it from the
// lambda and stores it as the function's implementation.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// std::allocator::allocate with the game's operator new inlined
template <class T>
struct GameAllocator
{
    T* allocate(size_t count)
    {
        void* ptr = 0;
        if (count != 0
            && (((size_t)(-1) / sizeof(T) < count)
                || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(T), 0, false)) == 0))
            std::_Xbad_alloc();
        return (T*)ptr;
    }
};

// the _Func_impl vtable
extern const void* const DAT_143097888[];

// the lambda's captures
struct DebrisDataLambda0f372fe2
{
    void* capture00;
    void* capture08;
};

struct DebrisDataLambda0f372fe2FuncImpl
{
    DebrisDataLambda0f372fe2FuncImpl(const DebrisDataLambda0f372fe2& func) : vftable(DAT_143097888), callee(func) {}

    const void* const* vftable;
    DebrisDataLambda0f372fe2 callee;
    char allocator;   // the empty std::allocator
};

// std::function<void (const BSTArray<NVFlex::DebrisData, ...>&)>
struct DebrisDataArrayFunction
{
    DebrisDataArrayFunction(DebrisDataLambda0f372fe2&& func);

    void* space[3];                            // small-object storage
    DebrisDataLambda0f372fe2FuncImpl* impl;    // 18
};

DebrisDataArrayFunction::DebrisDataArrayFunction(DebrisDataLambda0f372fe2&& func)
{
    GameAllocator<DebrisDataLambda0f372fe2FuncImpl> al;
    DebrisDataLambda0f372fe2FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) DebrisDataLambda0f372fe2FuncImpl(func);
}
}   // namespace f4m_1428364b0

// @f4 0x1428365b0
// std::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &)>::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>    functional:673
namespace f4m_1428365c0 {
class MemoryManager;
int64_t std_function_ctor(int64_t a1,uint64_t *a2);
class MemoryManager {
    friend int64_t std_function_ctor(int64_t a1,uint64_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1430977c8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

int64_t std_function_ctor(int64_t a1,uint64_t *a2)
{
    uint64_t *v1;

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v1 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false))));
    if (v1 == (uint64_t *)0x0) {

        std::_Xbad_alloc();
    }
    *v1 = (uint64_t)(&DAT_1430977c8);
    v1[1] = *a2;
    v1[2] = a2[1];
    *(uint64_t **)(a1 + 0x18) = v1;
    return a1;
}
}   // namespace f4m_1428365c0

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

// @f4 0x1428368f0
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::Add<NVFlex::DebrisInstanceNode *>   bstarray.inl:629
namespace f4m_142836900 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_142836900

// @f4 0x142836960
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<NVFlex::DebrisData const &>   bstarray.inl:1352
namespace f4m_142836970 {
namespace NVFlex {
struct DebrisData {
    unsigned char storage[144];
};
}

template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        unsigned capacity;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x142836970
void BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const NVFlex::DebrisData&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::DebrisData& aP0)
{
    NVFlex::DebrisData* next = static_cast<NVFlex::DebrisData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::DebrisData(aP0);
}
}   // namespace f4m_142836970

// @f4 0x142836a70
// Find<NiPointer<NVFlex::DebrisInstanceNode>,ArrayEqualFunctor<NiPointer<NVFlex::DebrisInstanceNode>,NVFlex::DebrisInstanceNode *>,BSTArrayHeapAllocator,NVFlex::DebrisInstanceNode *>   bstarrayalg.h:197
namespace f4m_142836a80 {
struct Item;

// BSTArray<Item*> on the game heap.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Item** items() const { return static_cast<Item**>(data); }

    int32_t Find_f(Item* const& item, uint32_t start) const;
};

// Returns the index of the first occurrence of item at or after start, or -1.
int32_t ItemArray::Find_f(Item* const& item, uint32_t start) const
{
    int32_t found = -1;
    for (uint32_t i = start; i < size && found == -1; ++i)
    {
        if (items()[i] == item)
            found = i;
    }
    return found;
}
}   // namespace f4m_142836a80

// @f4 0x142836ac0
// Find<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator,NVFlex::DebrisInstanceNode *>   bstarrayalg.h:220
namespace f4m_142836ad0 {
struct Entry;
struct EntryArray
{
    Entry** entries;
    size_t capacity;
    uint32_t size;
};

int32_t Find_2(const EntryArray* array, Entry* const& entry)
{
    int32_t result = -1;
    uint32_t index = 0;
    if (array->size)
    {
        size_t byteOffset = 0;
        do
        {
            if (result != -1)
                break;
            Entry* const* current = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(array->entries) + byteOffset);
            if (*current == entry)
                result = index;
            ++index;
            byteOffset += sizeof(*current);
        } while (index < array->size);
    }
    return result;
}
}   // namespace f4m_142836ad0

// @f4 0x142836b10
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   xmemory0:22
namespace f4m_142836b20 {
// std_Allocate: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836b20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836b20(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836b20* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836b20) < a_count ||
               (block = HeapAllocate_142836b20(a_count * sizeof(Item_142836b20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836b20*>(block);
}
}   // namespace f4m_142836b20

// @f4 0x142836b80
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloca   xmemory0:22
namespace f4m_142836b90 {
// std_Allocate_2: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836b90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836b90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836b90* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836b90) < a_count ||
               (block = HeapAllocate_142836b90(a_count * sizeof(Item_142836b90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836b90*>(block);
}
}   // namespace f4m_142836b90

// @f4 0x142836bf0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   xmemory0:22
namespace f4m_142836c00 {
// std_Allocate_3: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836c00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836c00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836c00* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836c00) < a_count ||
               (block = HeapAllocate_142836c00(a_count * sizeof(Item_142836c00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836c00*>(block);
}
}   // namespace f4m_142836c00

// @f4 0x142836c60
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloca   xmemory0:22
namespace f4m_142836c70 {
// std_Allocate_4: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836c70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836c70(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836c70* std_Allocate_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836c70) < a_count ||
               (block = HeapAllocate_142836c70(a_count * sizeof(Item_142836c70))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836c70*>(block);
}
}   // namespace f4m_142836c70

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

// @f4 0x142836d40
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   xmemory0:22
namespace f4m_142836d50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayStorage
{
    void* first;
    void* end;
    void* limit;
};

inline ArrayStorage* AllocateStorage(size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<ArrayStorage*>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(ArrayStorage), 0, false));
}

ArrayStorage* std_Allocate_6(size_t count)
{
    ArrayStorage* storage = 0;
    if (count != 0)
    {
        if (count > size_t(-1) / sizeof(ArrayStorage) || !(storage = AllocateStorage(count)))
            std::_Xbad_alloc();
    }
    return storage;
}
}   // namespace f4m_142836d50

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

// @f4 0x142836e20
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   xmemory0:22
namespace f4m_142836e30 {
// std_Allocate_8: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142836e30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142836e30(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142836e30* std_Allocate_8(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142836e30) < a_count ||
               (block = HeapAllocate_142836e30(a_count * sizeof(Item_142836e30))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142836e30*>(block);
}
}   // namespace f4m_142836e30

// @f4 0x142836f90
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Cal   functional:515
namespace f4m_142836fa0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143097888;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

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
void std_Func_class_Do_alloc(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143097888;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_142836fa0

// @f4 0x142837040
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_alloc<std::_Func_impl<std::_Callable_   functional:515
namespace f4m_142837050 {

// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430977c8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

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
void std_Func_class_Do_alloc_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430977c8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_142837050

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

// @f4 0x142837260
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_0f372fe2caf63a32ad7b   functional:515
namespace f4m_142837270 {

// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143097888;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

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
void std_Func_class_Reset(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143097888;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_142837270

// @f4 0x142837310
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset<<lambda_2f6d6b02ef19c948c746f8b099   functional:515
namespace f4m_142837320 {

// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430977c8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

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
void std_Func_class_Reset_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430977c8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_142837320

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

// @f4 0x142837530
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_0f372fe2caf63a   functional:515
namespace f4m_142837540 {

// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143097888;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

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
void std_Func_class_Reset_alloc(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143097888;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_142837540

// @f4 0x1428375e0
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_2f6d6b02ef19c948c746   functional:515
namespace f4m_1428375f0 {

// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430977c8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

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
void std_Func_class_Reset_alloc_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430977c8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1428375f0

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

// @f4 0x142837b00
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142837b10 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142837b10

// @f4 0x142838010
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142838020 {
struct RefBase_142838020 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_142838020 { RefBase_142838020* obj; };

struct ScrapArr_142838020 {
    Elem_142838020* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_142838020::BSTArray_dtor() {
    Elem_142838020* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_142838020

// @f4 0x142838110
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_   functional:514
namespace f4m_142838120 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142838120

// @f4 0x142838140
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,BSTArray<NVFlex::Debris   functional:515
namespace f4m_142838150 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142838150

// @f4 0x142838170
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,BSTArray<NVFlex::   functional:515
namespace f4m_142838180 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142838180

// @f4 0x1428381a0
// std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>   functional:515
namespace f4m_1428381b0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1428381b0

// @f4 0x1428381d0
// std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:515
namespace f4m_1428381e0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1428381e0

// @f4 0x142838280
// std::function<BSShaderProperty::RenderPassArray * __cdecl(void)>::~function<BSShaderProperty::RenderPassArray * __cdecl(void)>   functional:637
namespace f4m_142838290 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142838290

// @f4 0x1428382d0
// std::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &)>::~function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>   functional:637
namespace f4m_1428382e0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1428382e0

// @f4 0x142838320
// std::function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &)>::~function<void __cdecl(BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allo   functional:637
namespace f4m_142838330 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_3();
};

void ObjectStub::std_function_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142838330

// @f4 0x142838370
// std::function<void __cdecl(unsigned int)>::~function<void __cdecl(unsigned int)>   functional:637
namespace f4m_142838380 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_4();
};

void ObjectStub::std_function_dtor_4()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_142838380

// @f4 0x1428383c0
// std::function<bool __cdecl(NVFlex::DebrisInstanceNode &)>::~function<bool __cdecl(NVFlex::DebrisInstanceNode &)>   functional:637
namespace f4m_1428383d0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_5();
};

void ObjectStub::std_function_dtor_5()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1428383d0

// @f4 0x142838410
// NiPointer<NVFlex::DebrisInstanceData>::operator=   nismartpointer.h:143
namespace f4m_142838420 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_142838420

// @f4 0x142838450
// NiPointer<NVFlex::DebrisInstanceData>::operator=   nismartpointer.h:155
namespace f4m_142838460 {
struct FUN_142838460_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_142838460_Pointer {
    FUN_142838460_RefObject* object;
};

// Smart pointer assignment: takes a reference on the new object, then releases the previous one.
FUN_142838460_Pointer* NiPointer_op_assign_2(FUN_142838460_Pointer* pointer, FUN_142838460_RefObject* object)
{
    FUN_142838460_RefObject* previous = pointer->object;
    if (previous != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        pointer->object = object;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->Destroy();
        }
    }
    return pointer;
}
}   // namespace f4m_142838460

// @f4 0x142838490
// NiPointer<NVFlex::DebrisInstanceGroupPass>::operator=   nismartpointer.h:155
namespace f4m_1428384a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1428384a0

// @f4 0x142838590
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:514
namespace f4m_1428385a0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1428385a0

// @f4 0x1428385b0
// std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_1428385c0 {
// src: reasoned name. An object whose std::function callback (taking an int by reference) sits at its start.
struct CallbackHolder_1428385c0 {
    std::function<void(int&)> callback;
};

// Calls the holder's callback with value; an empty callback throws std::bad_function_call.
void std_Func_class_op_call_2(CallbackHolder_1428385c0* holder, int value)
{
    holder->callback(value);
}
}   // namespace f4m_1428385c0

// @f4 0x1428385e0
// std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:515
namespace f4m_1428385f0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call_3(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1428385f0

// @f4 0x142838600
// NiPointer<NVFlex::DebrisInstanceNode>::`scalar deleting destructor'
namespace f4m_142838610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838610

// @f4 0x142838670
// std::_Func_base<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142838680 {
// The event sink's virtual table.
extern const void* const DAT_1430975c8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* std_Func_base_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_1430975c8;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142838680

// @f4 0x1428386c0
// std::_Func_base<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1428386d0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143097648[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1428386d0 {
    const void* const* vftable;

    EventSink1428386d0* std_Func_base_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1428386d0* EventSink1428386d0::std_Func_base_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_143097648;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1428386d0

// @f4 0x142838710
// std::_Func_base<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142838720 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097688[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_143097688;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838720

// @f4 0x142838760
// std::_Func_base<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_142838770 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097608[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_143097608;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838770

// @f4 0x1428387b0
// std::_Func_base<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_1428387c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097588[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_143097588;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428387c0

// @f4 0x142838800
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:
namespace f4m_142838810 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097588[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143097588;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838810

// @f4 0x142838850
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st
namespace f4m_142838860 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097688[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143097688;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838860

// @f4 0x1428388a0
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un
namespace f4m_1428388b0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143097608[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1428388b0 {
    const void* const* vftable;

    EventSink1428388b0* std_Func_impl_scalar_deleting_destructor_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1428388b0* EventSink1428388b0::std_Func_impl_scalar_deleting_destructor_3(uint32_t flags)
{
    vftable = DAT_143097608;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1428388b0

// @f4 0x1428388f0
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni
namespace f4m_142838900 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097648[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_143097648;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838900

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

// @f4 0x142838990
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:
namespace f4m_1428389a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097588[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_143097588;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428389a0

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

// @f4 0x142838a30
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un
namespace f4m_142838a40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143097608[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    *self = DAT_143097608;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142838a40

// @f4 0x142838a80
// NVFlex::DebrisInstanceGroup::`scalar deleting destructor'
namespace f4m_142838a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NVFlex_DebrisInstanceGroup_dtor(void*, int);

void* NVFlex_DebrisInstanceGroup_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NVFlex_DebrisInstanceGroup_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_142838a90

// @f4 0x142838ae0
// NVFlex::DebrisInstanceGroupPass::`scalar deleting destructor'
namespace f4m_142838af0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_143097550[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NVFlex_DebrisInstanceGroupPass_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143097550;
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142838af0

// @f4 0x142838b90
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_142838ba0 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const DAT_142c6b140[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSize90(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x90);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_142838ba0

// @f4 0x142838c00
// BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142838c10 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize90(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x90);
}
}   // namespace f4m_142838c10

// @f4 0x142838c40
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142838c50 {
struct NiPointerNVFlex_DebrisInstanceNode;  // NiPointer<NVFlex::DebrisInstanceNode>

// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>
struct NiPointerNVFlex_DebrisInstanceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNVFlex_DebrisInstanceNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NVFlex::DebrisInstanceNode>) */);
}
}   // namespace f4m_142838c50

// @f4 0x142838c80
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142838c90 {
struct RefBase_142838c90 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_142838c90 {
    RefBase_142838c90* obj;
};
struct Elem16_142838c90 {
    RefBase_142838c90* obj;
    uint64_t unk08;
};

struct ScrapArr_142838c90 {
    Elem8_142838c90* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_142838c90::BSTArray_Clear(bool freeMem) {
    Elem8_142838c90* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142838c90

// @f4 0x142838d00
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142838d10 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_142838d10

// @f4 0x142838d50
// NVFlex::DebrisInstanceGroup::GetRTTI   debrisinstancegroup.h:38
namespace f4m_142838d60 {
extern char NVFlex_DebrisInstanceGroup_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NVFlex_DebrisInstanceGroup_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NVFlex_DebrisInstanceGroup_GetRTTI() const
{
    return &NVFlex_DebrisInstanceGroup_ms_RTTI;
}
}   // namespace f4m_142838d60

// @f4 0x142838d60
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142838d70 {
struct NiPointerNVFlex_DebrisInstanceNode;  // NiPointer<NVFlex::DebrisInstanceNode>

// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>, BSTArrayHeapAllocator>
struct NiPointerNVFlex_DebrisInstanceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerNVFlex_DebrisInstanceNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<NVFlex::DebrisInstanceNode>) */);
}
}   // namespace f4m_142838d70

// @f4 0x142838e00
// BSTArray<NiPointer<NVFlex::DebrisInstanceNode>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_142838e10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_142838e10 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_142838e10::BSTArray_RemoveFast(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_142838e10

// @f4 0x142838f00
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142838f10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430976c8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430976c8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142838f10

// @f4 0x142838f70
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st   functional:239
namespace f4m_142838f80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143097888;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_2(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143097888;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_142838f80

// @f4 0x142838ff0
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839000 {
// The one-time setup guard and the engine's scrap-heap manager.  src: modding community
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Game allocator: manager pointer, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint32_t bytes, uint32_t align, uint32_t aligned);
// Local-static initializer: manager pointer and guard word.
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

// vtable of the std::function implementation that holds the callable.  src: RTTI/vtable
extern void* DAT_143097808;

// Clone the stored callable into dest, or into a fresh block when dest is null.
// src: RTTI (virtual slot 0 of std::_Func_impl for lambda_2e9353996ef31dba39c8029ef29317a4)
void* CloneStoredCallable(void* self, void* dest)
{
    if (!dest) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        dest = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    void** out = (void**)dest;
    out[0] = &DAT_143097808;
    out[1] = ((void**)self)[1];
    return dest;
}
}   // namespace f4m_142839000

// @f4 0x142839060
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni   functional:239
namespace f4m_142839070 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430977c8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_3(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_3(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430977c8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_142839070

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

// @f4 0x142839160
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839170 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143097708;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_5(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143097708;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142839170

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

// @f4 0x142839250
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839260 {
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
	char pad08[0x8];
};
extern void* DAT_143097848[];

Object* std_Func_impl_Copy_7(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097848;
	return pObject;
}
}   // namespace f4m_142839260

// @f4 0x1428392b0
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1428392c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0130c5f5...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda0130c5f5FuncImpl
{
    virtual Lambda0130c5f5FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0130c5f5FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0130c5f5FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0130c5f5FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1428392c0

// @f4 0x142839310
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st   functional:239
namespace f4m_142839320 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0f372fe2...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda0f372fe2FuncImpl
{
    virtual Lambda0f372fe2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0f372fe2FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0f372fe2FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0f372fe2FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839320

// @f4 0x142839370
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839380 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2e935399...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda2e935399FuncImpl
{
    virtual Lambda2e935399FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2e935399FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2e935399FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda2e935399FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839380

// @f4 0x1428393d0
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni   functional:239
namespace f4m_1428393e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f6d6b02...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda2f6d6b02FuncImpl
{
    virtual Lambda2f6d6b02FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f6d6b02FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f6d6b02FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda2f6d6b02FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1428393e0

// @f4 0x142839430
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839440 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8e243b3f...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambda8e243b3fFuncImpl
{
    virtual Lambda8e243b3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda8e243b3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda8e243b3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda8e243b3fFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142839440

// @f4 0x142839490
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1428394a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_caa16e10...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdacaa16e10FuncImpl
{
    virtual Lambdacaa16e10FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacaa16e10FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacaa16e10FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdacaa16e10FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1428394a0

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

// @f4 0x1428395b0
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1428395c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0130c5f5...>, std::allocator<...>,
// bool (NVFlex::DebrisInstanceNode&)>, virtual slot 2: _Do_call (VS2012 <functional>:
// invoke the stored lambda with the forwarded argument).

namespace NVFlex
{
    struct DebrisInstanceData
    {
        char   pad00[0xb0];
        char   key[1];          // B0
    };

    struct DebrisInstanceNode
    {
        char                pad000[0x148];
        DebrisInstanceData* data;   // 148
    };
}

// The object the lambda captured.
class DebrisVisitor
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B();
    virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual bool Visit(void* key);  // F8
};

struct Lambda0130c5f5
{
    DebrisVisitor* visitor;

    bool operator()(NVFlex::DebrisInstanceNode& node) const
    {
        return visitor->Visit(node.data->key);
    }
};

struct Lambda0130c5f5FuncImpl
{
    virtual Lambda0130c5f5FuncImpl* _Copy(void* where) const;
    virtual Lambda0130c5f5FuncImpl* _Move(void* where);
    virtual bool _Do_call(NVFlex::DebrisInstanceNode& node);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool deallocate);

    Lambda0130c5f5 callee;
};

bool Lambda0130c5f5FuncImpl::_Do_call(NVFlex::DebrisInstanceNode& node)
{
    return callee(node);
}
}   // namespace f4m_1428395c0

// @f4 0x1428395d0
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st   functional:239
namespace f4m_1428395e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_0f372fe2_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_0f372fe2_op_call(&apArg1->m8);
}
}   // namespace f4m_1428395e0

// @f4 0x1428395e0
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_1428395f0 {
// Does nothing (an empty override or callback).
void std_Func_impl_Do_call_2()
{
}
}   // namespace f4m_1428395f0

// @f4 0x1428395f0
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni   functional:239
namespace f4m_142839600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_2f6d6b02_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_2f6d6b02_op_call(&apArg1->m8);
}
}   // namespace f4m_142839600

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

// @f4 0x142839630
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839640 {
struct Source_142839640 {
    char pad00[0x148];
    void* value;  // 148
};
struct Object_142839640 {
    char pad00[8];
    void* target;  // 08
};
void BSCuller_TestSingle(void* target, void* value);

// Calls BSCuller_TestSingle with the target at +8 and the source's value at +0x148.
void std_Func_impl_Do_call_5(Object_142839640* object, Source_142839640* source)
{
    BSCuller_TestSingle(object->target, source->value);
}
}   // namespace f4m_142839640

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

// @f4 0x142839670
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839680 {
// Does nothing (an empty override or callback).
void std_Func_impl_Do_call_6()
{
}
}   // namespace f4m_142839680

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

// @f4 0x142839780
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142839790

// @f4 0x142839790
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st   functional:239
namespace f4m_1428397a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397a0

// @f4 0x1428397a0
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_1428397b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397b0

// @f4 0x1428397b0
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni   functional:239
namespace f4m_1428397c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397c0

// @f4 0x1428397c0
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1428397d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397d0

// @f4 0x1428397d0
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_1428397e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428397e0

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

// @f4 0x142839800
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:514
namespace f4m_142839810 {
class NiPointer {
public:
    bool std_Func_class_Local();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local()
{
    return pointer == this;
}
}   // namespace f4m_142839810

// @f4 0x142839810
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_142839820 {
class NiPointer {
public:
    bool std_Func_class_Local_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_2()
{
    return pointer == this;
}
}   // namespace f4m_142839820

// @f4 0x142839820
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_142839830 {
class NiPointer {
public:
    bool std_Func_class_Local_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_3()
{
    return pointer == this;
}
}   // namespace f4m_142839830

// @f4 0x142839830
// std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_142839840 {
class NiPointer {
public:
    bool std_Func_class_Local_4();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_4()
{
    return pointer == this;
}
}   // namespace f4m_142839840

// @f4 0x142839840
// std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Local   functional:515
namespace f4m_142839850 {
class NiPointer {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::IsNull()
{
    return pointer == this;
}
}   // namespace f4m_142839850

// @f4 0x142839850
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839860 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430976c8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430976c8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142839860

// @f4 0x1428398c0
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st   functional:239
namespace f4m_1428398d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143097888;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_2(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_2(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143097888;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1428398d0

// @f4 0x142839940
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839950 {
// std_Func_impl_Move_3: virtual slot 1 of std::_Func_impl for the stateless lambda
// <lambda_2e9353996ef31dba39c8029ef29317a4>.  It produces a heap clone of the
// functor, or initialises a caller supplied block when one is given.
// src: RTTI (vtable and owner symbol of the function)
extern char DAT_1438cc980[];
extern int  DAT_1438cce00;
extern char DAT_143097808[];   // vtable of this _Func_impl

void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, uint32_t bytes, uint32_t count, uint32_t flags);

namespace std {
    __declspec(noreturn) void __declspec(dllimport) _Xbad_alloc();
}

struct FuncImplClone {
    void* vptr;
    void* callable;
};

FuncImplClone* std_Func_impl_Move_3(FuncImplClone* self, FuncImplClone* block)
{
    if (!block) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        block = static_cast<FuncImplClone*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0));
        if (!block)
            std::_Xbad_alloc();
    }
    block->vptr = &DAT_143097808;
    block->callable = self->callable;
    return block;
}
}   // namespace f4m_142839950

// @f4 0x1428399b0
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni   functional:239
namespace f4m_1428399c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430977c8;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_4(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_4(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430977c8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1428399c0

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

// @f4 0x142839ab0
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839ac0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143097708;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_6(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143097708;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_142839ac0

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

// @f4 0x142839ba0
// std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839bb0 {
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
	char pad08[0x8];
};
extern void* DAT_143097848[];

Object* std_Func_impl_Move_8(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x10, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143097848;
	return pObject;
}
}   // namespace f4m_142839bb0

// @f4 0x142839c50
// std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839c60 {
// src: reasoned name

extern unsigned char DAT_1438c83d0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438c83d0;
}
}   // namespace f4m_142839c60

// @f4 0x142839c60
// std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,st   functional:239
namespace f4m_142839c70 {
// src: reasoned name

extern unsigned char DAT_1438c8590[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438c8590;
}
}   // namespace f4m_142839c70

// @f4 0x142839c70
// std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> >,void,un   functional:239
namespace f4m_142839c80 {
// src: reasoned name

extern unsigned char DAT_1438c8510[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438c8510;
}
}   // namespace f4m_142839c80

// @f4 0x142839c80
// std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Ni   functional:239
namespace f4m_142839c90 {
// A global singleton instance.
extern char DAT_1438c84d0[];

// Returns the global instance at DAT_1438c84d0.
void* std_Func_impl_Target_type_4()
{
    return DAT_1438c84d0;
}
}   // namespace f4m_142839c90

// @f4 0x142839c90
// std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_142839ca0 {
// src: reasoned name

extern unsigned char DAT_1438c8450[];

void* std_Func_impl_Target_type_5()
{
    return DAT_1438c8450;
}
}   // namespace f4m_142839ca0

// @f4 0x142839ca0
// std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std:   functional:239
namespace f4m_142839cb0 {
// src: reasoned name

extern unsigned char DAT_1438c8410[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1438c8410;
}
}   // namespace f4m_142839cb0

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

// @f4 0x142839cd0
// std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:514
namespace f4m_142839ce0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839ce0

// @f4 0x142839d00
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_142839d10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839d10

// @f4 0x142839d30
// std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Allocator> const &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_142839d40 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839d40

// @f4 0x142839d60
// std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_142839d70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_4(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839d70

// @f4 0x142839d90
// std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_142839da0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_5(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142839da0

// @f4 0x142839dc0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   xmemory0:590
namespace f4m_142839dd0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_142839dd0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_142839dd0

// @f4 0x142839e30
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloca   xmemory0:590
namespace f4m_142839e40 {
// std_allocator_allocate: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142839e40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142839e40(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142839e40 {
    Item_142839e40* std_allocator_allocate(size_t a_count);
};

Item_142839e40* Allocator_142839e40::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142839e40) < a_count ||
               (block = HeapAllocate_142839e40(a_count * sizeof(Item_142839e40))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142839e40*>(block);
}
}   // namespace f4m_142839e40

// @f4 0x142839ea0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   xmemory0:590
namespace f4m_142839eb0 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_142839eb0(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_142839eb0

// @f4 0x142839f10
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloca   xmemory0:590
namespace f4m_142839f20 {
// std_allocator_allocate_2: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142839f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142839f20(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142839f20 {
    Item_142839f20* std_allocator_allocate_2(size_t a_count);
};

Item_142839f20* Allocator_142839f20::std_allocator_allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142839f20) < a_count ||
               (block = HeapAllocate_142839f20(a_count * sizeof(Item_142839f20))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142839f20*>(block);
}
}   // namespace f4m_142839f20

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

// @f4 0x142839ff0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   xmemory0:590
namespace f4m_14283a000 {
struct MemoryManager;
struct Allocator;
struct RenderPassCapture
{
    void* shaderProperty;
    void* renderContext;
    void* renderPasses;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline RenderPassCapture* AllocateCaptures(size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<RenderPassCapture*>(
        MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(RenderPassCapture), 0, false));
}

RenderPassCapture* std_allocator_allocate_4(Allocator*, size_t count)
{
    RenderPassCapture* captures = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / sizeof(RenderPassCapture) ||
            !(captures = AllocateCaptures(count)))
        {
            std::_Xbad_alloc();
        }
    }
    return captures;
}
}   // namespace f4m_14283a000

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

// @f4 0x14283a0d0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_fc0b1edd0e44b87ee8f7b83612f47a7d>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   xmemory0:590
namespace f4m_14283a0e0 {
// std_allocator_allocate_6: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14283a0e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14283a0e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14283a0e0 {
    Item_14283a0e0* std_allocator_allocate_6(size_t a_count);
};

Item_14283a0e0* Allocator_14283a0e0::std_allocator_allocate_6(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14283a0e0) < a_count ||
               (block = HeapAllocate_14283a0e0(a_count * sizeof(Item_14283a0e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14283a0e0*>(block);
}
}   // namespace f4m_14283a0e0

// @f4 0x14283a160
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0130c5f5b7af476843d91c891c7d41ff>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   xmemory0:585
namespace f4m_14283a170 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a170

// @f4 0x14283a1a0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_0f372fe2caf63a32ad7be51a11219d8b>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloca   xmemory0:585
namespace f4m_14283a1b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a1b0

// @f4 0x14283a1e0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_2e9353996ef31dba39c8029ef29317a4>,0>,std::allocator<std::_Func_class<void,unsigned int,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::   xmemory0:585
namespace f4m_14283a1f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a1f0

// @f4 0x14283a220
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_2f6d6b02ef19c948c746f8b099acb567>,0>,std::allocator<std::_Func_class<void,BSTArray<NVFlex::DebrisData,BSTAlignedHeapArrayAllocator<16>::Alloca   xmemory0:585
namespace f4m_14283a230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a230

// @f4 0x14283a260
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_8e243b3fe42ff88cc62e562568eaa66a>,0>,std::allocator<std::_Func_class<BSShaderProperty::RenderPassArray *,std::_Nil,std::_Nil,std::_Nil,std::_N   xmemory0:585
namespace f4m_14283a270 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a270

// @f4 0x14283a2a0
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_caa16e10f5f5a8eb09eef71dab7d9225>,0>,std::allocator<std::_Func_class<bool,NVFlex::DebrisInstanceNode &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   xmemory0:585
namespace f4m_14283a2b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a2b0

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

// @f4 0x142b4bd80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bd90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bd90

// @f4 0x142b4bd90
// `dynamic initializer for 'NVFlex::DebrisInstanceGroup::ms_RTTI''   debrisinstancegroup.cpp:58
namespace f4m_142b4bda0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceGroup_ms_RTTI;
extern TypeInfo NVFlex_DebrisInstanceDataOwner_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceGroup type by name.  src: STRING "DebrisInstanceGroup"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceGroup_ms_RTTI, "DebrisInstanceGroup", &NVFlex_DebrisInstanceDataOwner_ms_RTTI);
}
}   // namespace f4m_142b4bda0

// @f4 0x142c09470
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c09480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c09480
