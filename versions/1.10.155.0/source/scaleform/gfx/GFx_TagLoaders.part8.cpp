#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

// @f4 0x142133eb0
// Scaleform::GFx::MovieDataDef::FrameLabelInfo::FrameLabelInfo
namespace f4m_142133ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void Scaleform_StringDH_CopyConstructHelper(void*, Object*, void*);

void* MovieDataDef_FrameLabelInfo_ctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, apArg2, apArg2->m8);
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_142133ec0

// @f4 0x142134180
// Scaleform::GFx::ImportData::Symbol::Symbol
namespace f4m_142134190 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_ctor_2(void*, void*);

void* ImportData_Symbol_ctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace f4m_142134190

// @f4 0x1421344b0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::ImportData::Symb   sf_array.h:94
namespace f4m_1421344c0 {
// src: PC_PDB_2019 0x1421344c0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<...>

struct SF_RefObject {
    uint64_t reserved0;
    volatile long refCount;
};

struct SF_AllocVtbl {
    uint8_t reserved[0x60];
    void (*Deallocate)(void* alloc, void* ptr);
};

struct SF_Allocator {
    SF_AllocVtbl* vtbl;
};

extern SF_Allocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy {
    uint8_t reserved[8];
};

template <class T, int N>
struct AllocatorLH {};

namespace GFx {
namespace ImportData {

struct Symbol {
    SF_RefObject* pRef;
    uint64_t reserved8;
};

}  // namespace ImportData
}  // namespace GFx
}  // namespace Scaleform

struct ArrayData {
    Scaleform::GFx::ImportData::Symbol* Data;
    uint64_t Size;
    Scaleform::ArrayDefaultPolicy Policy;
};

void Scaleform_ArrayDataBase_dtor(ArrayData* self) {
    uint64_t count = self->Size;
    Scaleform::GFx::ImportData::Symbol* elem = self->Data + count - 1;
    if (count) {
        do {
            SF_RefObject* obj = reinterpret_cast<SF_RefObject*>(reinterpret_cast<uintptr_t>(elem->pRef) & ~static_cast<uintptr_t>(3));
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                SF_Allocator* alloc = Scaleform_Memory_pGlobalHeap;
                alloc->vtbl->Deallocate(alloc, obj);
            }
            --elem;
        } while (--count);
    }
    SF_Allocator* alloc = Scaleform_Memory_pGlobalHeap;
    alloc->vtbl->Deallocate(alloc, self->Data);
}
}   // namespace f4m_1421344c0

// @f4 0x142135130
// Scaleform::GFx::MovieDataDef::FrameLabelInfo::`scalar deleting destructor'
namespace f4m_142135140 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* MovieDataDef_FrameLabelInfo_scalar_deleting_destructor(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_142135140

// @f4 0x142135410
// Scaleform::GFx::ImportData::Symbol::`scalar deleting destructor'
namespace f4m_142135420 {
namespace Scaleform {

class SysAllocBase_142135420 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

}

extern Scaleform::SysAllocBase_142135420* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct StringNode_142135420 {
    char pad00[8];
    volatile long RefCount;     // 0x08
};

class String {
public:
    ~String() throw()
    {
        StringNode_142135420* node = (StringNode_142135420*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(node);
    }
    uintptr_t pData;
};

namespace GFx {
struct ImportData {
    struct Symbol {
        void* ImportData_Symbol_scalar_deleting_destructor(unsigned int flags);

        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };
};

// src: PC_PDB_2019 0x142135420
void* ImportData::Symbol::ImportData_Symbol_scalar_deleting_destructor(unsigned int flags)
{
    this->Symbol::~Symbol();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
}}
}   // namespace f4m_142135420

// @f4 0x1421359f0
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::Construct   sf_allocator.h:326
namespace f4m_142135a00 {
extern void Scaleform_StringDH_CopyConstructHelper(uint64_t, uint64_t, uint64_t);

void Scaleform_ConstructorMov_Construct(int64_t argument1,int64_t argument2)
{
  if (argument1 != 0) {
    Scaleform_StringDH_CopyConstructHelper((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_142135a00

// @f4 0x142135a20
// Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::Construct   sf_allocator.h:326
namespace f4m_142135a30 {
struct DataPair_142135a30
{
    uint64_t unk00;
    uint32_t first;
    uint32_t second;
};

void Scaleform_String_ctor_2(DataPair_142135a30* destination);

void Scaleform_ConstructorMov_Construct_2(DataPair_142135a30* destination, DataPair_142135a30* source)
{
    if (destination == 0)
        return;
    Scaleform_String_ctor_2(destination);
    destination->first = source->first;
    destination->second = source->second;
}
}   // namespace f4m_142135a30

// @f4 0x142135b80
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::DestructArray   sf_allocator.h:365
namespace f4m_142135b90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstructorMov_DestructArray(void* apArg1, unsigned __int64 apArg2)
{
    Object* cur = (Object*)((uint8_t*)apArg1 + ((apArg2 - 1) * 3) * 8);
    unsigned __int64 cur2 = apArg2;
    while ((cur2) != 0)
    {
        Object2* sub = (Object2*)(((unsigned __int64)cur->m0) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            Scaleform_Memory_pGlobalHeap->vf12(sub);
        }
        cur = (Object*)((uint8_t*)cur - 0x18);
        cur2 = cur2 - 1;
    }
}
}   // namespace f4m_142135b90

// @f4 0x142135bd0
// Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::DestructArray   sf_allocator.h:365
namespace f4m_142135be0 {
// src: PC_PDB_2019 0x142135be0
// Scaleform ConstructorMov<GFx::ImportData::Symbol>::DestructArray: destroys count imported symbols (releasing their
// names), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

namespace GFx
{
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned BindIndex;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::ImportData::Symbol>::DestructArray(GFx::ImportData::Symbol* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Symbol();
}
}
}   // namespace f4m_142135be0

// @f4 0x142135f30
// Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::GetCapacity   sf_array.h:100
namespace f4m_142135f40 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f40

// @f4 0x142135f40
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142135f50 {
// Scaleform_ArrayDataBase_GetCapacity_2: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_2(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f50

// @f4 0x142135f50
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_142135f60 {
// Scaleform_ArrayDataBase_GetCapacity_3: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_3(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f60

// @f4 0x142135f80
// Scaleform::GFx::LoadProcess::GetDataDef_Unsafe   gfx_loadprocess.h:196
namespace f4m_142135f90 {
struct Obj_142135f90
{
    char pad[64];
    void* f;
    void* GFx_LoadProcess_GetDataDef_Unsafe();
};

void* Obj_142135f90::GFx_LoadProcess_GetDataDef_Unsafe()
{
    return f;
}
}   // namespace f4m_142135f90

// @f4 0x1421362b0
// Scaleform::GFx::LoadProcess::IsLoadingImageData   gfx_loadprocess.h:253
namespace f4m_1421362c0 {
// Constant affirmative answer for the interior-cell world location query.
bool GFx_LoadProcess_IsLoadingImageData()
{
    return true;
}
}   // namespace f4m_1421362c0

// @f4 0x1421362c0
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::IsLogNotNull   gfx_log.h:190
namespace f4m_1421362d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool GFx_LogBase_IsLogNotNull()
{
    return false;
}
}   // namespace f4m_1421362d0

// @f4 0x1421362d0
// Scaleform::ConstructorMov<Scaleform::GFx::ExecuteTag *>::IsMovable   sf_allocator.h:381
namespace f4m_1421362e0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_1421362e0

// @f4 0x1421362e0
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::IsMovable   sf_allocator.h:381
namespace f4m_1421362f0 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_2()
{
    return true;
}
}   // namespace f4m_1421362f0

// @f4 0x1421362f0
// Scaleform::ConstructorMov<Scaleform::GFx::ImportData::Symbol>::IsMovable   sf_allocator.h:381
namespace f4m_142136300 {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_3()
{
    return true;
}
}   // namespace f4m_142136300

// @f4 0x142136350
// Scaleform::GFx::LoadProcess::IsVerboseParse   gfx_loadprocess.h:247
namespace f4m_142136360 {
// src: PC_PDB_2019 0x142136360

namespace Scaleform {
namespace GFx {

// Minimal stand-in for Scaleform::GFx::LoadProcess (size 1056).
// Only the fields touched here are modelled, at their original offsets.
class LoadProcess {
public:
    unsigned int unk00;      // 0x00  LoaderTask base region
    unsigned int unk04;      // 0x04
    unsigned int unk08;      // 0x08
    unsigned int unk0C;      // 0x0C
    unsigned int unk10;      // 0x10
    unsigned int unk14;      // 0x14
    unsigned int unk18;      // 0x18
    unsigned int unk1C;      // 0x1C
    unsigned int unk20;      // 0x20  LogBase<LoadProcess> base region
    unsigned int unk24;      // 0x24
    unsigned int ParseFlags; // 0x28

    bool IsVerboseParse() const;
};

bool LoadProcess::IsVerboseParse() const {
    return (ParseFlags & 1u) != 0u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142136360

// @f4 0x1421363e0
// Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>::LogParse   gfx_log.h:252
namespace f4m_1421363f0 {
// src: PC_PDB_2019 0x1421363f0

namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess
        {
        };

        // A log sink; the parse log takes printf-style arguments.
        template <class T>
        class LogBase
        {
        public:
            void LogParse(char const* pfmt, ...) const;
        };

        template <class T>
        void LogBase<T>::LogParse(char const* pfmt, ...) const
        {
            va_list args;
            va_start(args, pfmt);
            va_end(args);
        }

        template class LogBase<LoadProcess>;
    }
}
}   // namespace f4m_1421363f0

// @f4 0x1421364d0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> > >::PushBack   sf_array.h:503
namespace f4m_1421364e0 {
void Scaleform_ArrayData_PushBack();

void Scaleform_ArrayBase_PushBack(void)
{
    Scaleform_ArrayData_PushBack();
    return;
}
}   // namespace f4m_1421364e0

// @f4 0x1421364e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421364f0 {
extern void Scaleform_String_ctor_2(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_2(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x10 + argument1[1] * 0x10;
  if (value1 != 0) {
    Scaleform_String_ctor_2((uint64_t)(value1), (uint64_t)(argument2));
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument2 + 8);
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument2 + 0xc);
  }
  return;
}
}   // namespace f4m_1421364f0

// @f4 0x142136590
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421365a0 {
extern void Scaleform_StringDH_CopyConstructHelper(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_4(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_3((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x18 + argument1[1] * 0x18;
  if (value1 != 0) {
    Scaleform_StringDH_CopyConstructHelper((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_1421365a0

// @f4 0x1421365f0
// Scaleform::ArrayData<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::PushBack   sf_array.h:242
namespace f4m_142136600 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142136600
template <>
void ArrayData<Scaleform::GFx::ExecuteTag*, AllocatorGH<Scaleform::GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false>>::PushBack(Scaleform::GFx::ExecuteTag* const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_142136600

// @f4 0x142136670
// Scaleform::ArrayData<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142136680 {
extern void Scaleform_String_ctor_2(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_2(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x10 + argument1[1] * 0x10;
  if (value1 != 0) {
    Scaleform_String_ctor_2((uint64_t)(value1), (uint64_t)(argument2));
    *(uint32_t *)(value1 + 8) = *(uint32_t *)(argument2 + 8);
    *(uint32_t *)(value1 + 0xc) = *(uint32_t *)(argument2 + 0xc);
  }
  return;
}
}   // namespace f4m_142136680

// @f4 0x142136720
// Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_142136730 {
extern void Scaleform_StringDH_CopyConstructHelper(uint64_t, uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_3((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument1[1] + 1));
  value1 = *argument1 + -0x18 + argument1[1] * 0x18;
  if (value1 != 0) {
    Scaleform_StringDH_CopyConstructHelper((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(value1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_142136730

// @f4 0x1421369b0
// Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::Reserve   sf_array.h:114
namespace f4m_1421369c0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace GFx { class ExecuteTag; }

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1421369c0
	template <>
	void ArrayDataBase<GFx::ExecuteTag*, AllocatorGH<GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, 0>>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<GFx::ExecuteTag*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ExecuteTag**)AllocatorGH<GFx::ExecuteTag*, 2>::Realloc(Data, sizeof(GFx::ExecuteTag*) * newCapacity);
			else
				Data = (GFx::ExecuteTag**)AllocatorGH<GFx::ExecuteTag*, 2>::Alloc(pheapAddr, sizeof(GFx::ExecuteTag*) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1421369c0

// @f4 0x142136a60
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142136a70 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct FrameLabelInfo { char pad[24]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x142136a70
template void ArrayDataBase<GFx::MovieDataDef::FrameLabelInfo, AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136a70

// @f4 0x142136b10
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142136b20 {
// Scaleform array storage (SF_Array.h): growing or releasing the buffer of an array of import symbols.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class ImportData
{
public:
    struct Symbol
    {
        void* pName;
        void* pExtra;
    };
};
}

// src: PC_PDB_2019 0x142136b20
template void ArrayDataBase<GFx::ImportData::Symbol, AllocatorLH<GFx::ImportData::Symbol, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_142136b20

// @f4 0x142136da0
// Scaleform::ArrayDataBase<Scaleform::GFx::ExecuteTag *,Scaleform::AllocatorGH<Scaleform::GFx::ExecuteTag *,2>,Scaleform::ArrayConstPolicy<32,16,0> >::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136db0 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void Scaleform_ArrayDataBase_Reserve(ArrData* self, void* heap, uint64_t newCap);

void target_142136db0(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142136db0

// @f4 0x142136e00
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136e10 {
// src: PC_PDB_2019 0x142136e10 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class StringDH, a string with its heap)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (allocator class templates, DestructArray)
    template <class Elem, int id>
    struct AllocatorDH
    {
    public:
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* pheapAddr, size_t newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    namespace GFx
    {
        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (struct, members Name, Number)
            struct FrameLabelInfo
            {
                StringDH Name;
                unsigned long Number;
            };
        };
    }

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<GFx::MovieDataDef::FrameLabelInfo, AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorDH<GFx::MovieDataDef::FrameLabelInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_142136e10

// @f4 0x142136ec0
// Scaleform::ArrayDataBase<Scaleform::GFx::ImportData::Symbol,Scaleform::AllocatorLH<Scaleform::GFx::ImportData::Symbol,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142136ed0 {
// src: PC_PDB_2019 0x142136ed0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the atomic operation templates, written after the Scaleform GFx 4.3 source)
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef long T;
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw
    {
    };

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Elem>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(Elem)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            Elem c;
            T t;
        };

    public:
        static Elem ExchangeAdd_NoSync(volatile Elem* p, Elem val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class String, DataDesc with RefCount, GetData, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (allocator class templates, DestructArray)
    template <class Elem, int id>
    struct AllocatorLH
    {
    public:
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    class ArrayDataBase
    {
    public:
        void Reserve(const void* pheapAddr, size_t newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    namespace GFx
    {
        class ImportData
        {
        public:
            // src: PDB 1.10.155 (struct, members SymbolName, CharacterId, BindIndex)
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };
        };
    }

    // The target is an explicit specialization of the array base's member for this instance.
    template <>
    void ArrayDataBase<GFx::ImportData::Symbol, AllocatorLH<GFx::ImportData::Symbol, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocatorLH<GFx::ImportData::Symbol, 2>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_142136ed0
