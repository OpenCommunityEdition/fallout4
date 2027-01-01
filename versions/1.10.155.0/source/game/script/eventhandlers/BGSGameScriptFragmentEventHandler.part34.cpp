#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <utility>
#include "Setting.h"
#include <new>
#include <functional>
#include <stdint.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14130f730
// GameScript::SingleSimpleArgument<unsigned int>::operator()   bgsgamescriptargumenthelpers.h:51
namespace f4m_14130f740 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx_14130f740 {
    uint32_t saved;
    MemCtx_14130f740(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_14130f740() { etMemContextS = saved; }
};

struct TypeInfo_14130f740 {
    uint64_t raw;
    TypeInfo_14130f740() {}
    TypeInfo_14130f740(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14130f740 {
    TypeInfo_14130f740 type;
    uint64_t value;
    Variable_14130f740() {}
    Variable_14130f740(TypeInfo_14130f740 ty) : type(ty), value(0) {}
    ~Variable_14130f740() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_14130f740& other) {
        TypeInfo_14130f740 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14130f740 {
    uint64_t pad;
    Variable_14130f740* data;
};

struct Src_14130f740 {
    uint32_t f0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x14130f740
bool PackStruct_14130f740(const Src_14130f740& src, VarArray_14130f740& outArr) {
    MemCtx_14130f740 ctx(0x12);
    BSTArray_SetSize(&outArr, 1);
    {
        uint32_t v0 = src.f0;
        Variable_14130f740 tmp(TypeInfo_14130f740(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace f4m_14130f740

// @f4 0x14130fe90
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st
namespace f4m_14130fea0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_13(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fea0

// @f4 0x1413100f0
// BSScript::TypeTraits<unsigned int>::CreateVarFromValue   bsscripttypetraitsint.inl:211
namespace f4m_141310100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int BSScript_TypeInfo_GetRawType(void*, int);

void* BSScript_TypeTraits_CreateVarFromValue(Object* apArg1, int apArg2)
{
    void* tmp;
    tmp = 0;
    (*(int*)&tmp) = 3;
    apArg1->m0 = tmp;
    (&apArg1->m8)[0] = 0;
    if (BSScript_TypeInfo_GetRawType(apArg1, apArg2) == 3)
    {
        apArg1->m8 = (void*)(unsigned __int64)(unsigned int)apArg2;
    }
    return apArg1;
}
}   // namespace f4m_141310100

// @f4 0x1413108c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413108d0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d8f3d8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d8f3d8), kCallable(a) {}
};

void* std_Func_impl_Copy_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_1413108d0

// @f4 0x141310f80
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141310f90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SingleSimpleArgumentFuncImpl
{
    virtual SingleSimpleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentFuncImpl() {}

    unsigned int argument;   // the wrapped SingleSimpleArgument<unsigned int>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310f90

// @f4 0x1413111c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413111d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleSimpleArgument_op_call(void*);

void std_Func_impl_Do_call_13(Object* apArg1)
{
    GameScript_SingleSimpleArgument_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111d0

// @f4 0x141311380
// std::_Callable_base<GameScript::SingleSimpleArgument<unsigned int>,0>::_Get   xrefwrap:326
namespace f4m_141311390 {
void* std_Callable_base_Get_25(void* value)
{
    return value;
}
}   // namespace f4m_141311390

// @f4 0x141311390
// std::_Callable_base<GameScript::SingleSimpleArgument<unsigned int>,0>::_Get   xrefwrap:321
namespace f4m_1413113a0 {
void* std_Callable_base_Get_26(void* value)
{
    return value;
}
}   // namespace f4m_1413113a0

// @f4 0x1413114c0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1413114d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114d0

// @f4 0x141311e40
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_141311e50 {
// src: reasoned name

extern unsigned char DAT_14380c830[];

void* std_Func_impl_Target_type_13()
{
    return DAT_14380c830;
}
}   // namespace f4m_141311e50

// @f4 0x141312770
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::   bstscrapstlallocator.h:114
namespace f4m_141312780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_13(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312780
