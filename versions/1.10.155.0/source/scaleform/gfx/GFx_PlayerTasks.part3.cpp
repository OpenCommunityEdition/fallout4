#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142272110
// Scaleform::GFx::LoadBinaryTask::LoadBinaryTask   gfx_playertasks.cpp:194
namespace f4m_142272120 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eb9f00[];
extern unsigned char DAT_142edfa50[];
void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_String_ctor(void*, void*);

struct GFx_LoadBinaryTask_ctor
{
    void* volatile vptr;
    volatile int RefCount;
    int Reserved;
    int Flags;
    int Time;
    void* pLoadStates;
    uint64_t Level0Path;
    uint64_t Url;
    uint64_t Data0;
    uint64_t Data1;
    uint64_t Data2;
    int FileLen;
    volatile unsigned int Done;
    bool Succeeded;

    GFx_LoadBinaryTask_ctor(void* pls, void* level0Path, void* url);
};

GFx_LoadBinaryTask_ctor::GFx_LoadBinaryTask_ctor(void* pls, void* level0Path, void* url)
{
    vptr = DAT_142d274a0;
    RefCount = 1;
    vptr = DAT_142eb9f00;
    Flags = 0x20001;
    vptr = DAT_142edfa50;
    Time = 0;
    if (pls != 0)
    {
        Scaleform_RefCountImpl_AddRef(pls, pls);
    }
    pLoadStates = pls;
    Scaleform_String_ctor(&Level0Path, level0Path);
    Scaleform_String_ctor(&Url, url);
    Data0 = 0;
    Data1 = 0;
    Data2 = 0;
    FileLen = 0;
    (&Done)[0] = 0;
    (&Succeeded)[0] = false;
}
}   // namespace f4m_142272120

// @f4 0x142272820
// Scaleform::GFx::LoadQueueEntryMT_LoadBinary::~LoadQueueEntryMT_LoadBinary   gfx_playertasks.cpp:257
namespace f4m_142272830 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void Scaleform_RefCountImpl_Release(void* object);

struct SecondaryObject
{
    virtual void* unknown000(uint32_t flags);
};

struct LoadQueueEntryMT_LoadBinary
{
    void* unknown000;
    uint8_t unknown008[0x18];
    SecondaryObject* unknown020;
    void* pTask;
    void* pLoadStates;
};

extern unsigned char DAT_142edfa68[];
extern unsigned char DAT_142edf9f0[];

void GFx_LoadQueueEntryMT_LoadBinary_dtor(LoadQueueEntryMT_LoadBinary* object)
{
    object->unknown000 = DAT_142edfa68;
    void* loadStates = object->pLoadStates;
    if (loadStates != NULL)
    {
        Scaleform_RefCountImpl_Release(loadStates);
    }
    void* task = object->pTask;
    if (task != NULL)
    {
        Scaleform_RefCountImpl_Release(task);
    }
    SecondaryObject* secondary = object->unknown020;
    object->unknown000 = DAT_142edf9f0;
    if (secondary != NULL)
    {
        secondary->unknown000(1);
    }
}
}   // namespace f4m_142272830

// @f4 0x142272880
// Scaleform::GFx::LoadQueueEntryMT_LoadVars::~LoadQueueEntryMT_LoadVars   gfx_playertasks.cpp:165
namespace f4m_142272890 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void Scaleform_RefCountImpl_Release(void* object);

struct SecondaryObject
{
    virtual void* unknown000(uint32_t flags);
};

struct LoadQueueEntryMT_LoadBinary
{
    void* unknown000;
    uint8_t unknown008[0x18];
    SecondaryObject* unknown020;
    void* pTask;
    void* pLoadStates;
};

extern unsigned char DAT_142edfa38[];
extern unsigned char DAT_142edf9f0[];

void GFx_LoadQueueEntryMT_LoadVars_dtor(LoadQueueEntryMT_LoadBinary* object)
{
    object->unknown000 = DAT_142edfa38;
    void* loadStates = object->pLoadStates;
    if (loadStates != NULL)
    {
        Scaleform_RefCountImpl_Release(loadStates);
    }
    void* task = object->pTask;
    if (task != NULL)
    {
        Scaleform_RefCountImpl_Release(task);
    }
    SecondaryObject* secondary = object->unknown020;
    object->unknown000 = DAT_142edf9f0;
    if (secondary != NULL)
    {
        secondary->unknown000(1);
    }
}
}   // namespace f4m_142272890

// @f4 0x142272970
// Scaleform::GFx::MoviePreloadTask::~MoviePreloadTask
namespace f4m_142272980 {
// Scaleform::GFx::MoviePreloadTask::~MoviePreloadTask
// src: PC_PDB_2019 0x142272980

namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The virtual table of Scaleform::GFx::Task: its first slot is Task's deleting destructor.
extern const void* const DAT_142eb9f00[];

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile unsigned long RefCount;   // 0x08

        // Drops one reference; true when it was the last one.
        bool Release()
        {
            return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return (DataDesc*)(HeapTypeBits & ~(size_t)3);
    }

    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~String() throw()
    {
        DataDesc* pdesc = GetData();
        if (pdesc->Release())
            Scaleform_Memory_pGlobalHeap->Free(pdesc);
    }

    size_t HeapTypeBits;   // 0x00
};

class RefCountImplCore
{
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

template<class T> class Ptr
{
    T* pObject;
public:
    // Q14: throw() keeps the compiler from adding an exception frame the game's unit does not have.
    ~Ptr() throw() { if (pObject) pObject->Release(); }
};

namespace GFx {

class Task : public RefCountImplCore
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Task's virtual table here by itself.
    // That table has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Task() { *(void**)this = (void*)DAT_142eb9f00; }

    unsigned int ThisTaskId;         // 0x10
    unsigned int CurrentState;       // 0x14 (volatile in the SDK; this destructor does not touch it)
};

class LoadStates : public RefCountVImpl {};
class Resource
{
public:
    void Release();
};
class MovieDefImpl : public Resource {};

// The game's destructor is the compiler-generated one, which stores no virtual table of its own. It is declared
// here so that this file can define it, and the class is novtable so that the declaration adds no store.
class __declspec(novtable) MoviePreloadTask : public Task
{
public:
    virtual ~MoviePreloadTask();

    Ptr<LoadStates> pLoadStates;    // 0x18
    unsigned int LoadFlags;         // 0x20
    String Level0Path;              // 0x28
    String Url;                     // 0x30
    String UrlStrGfx;               // 0x38
    Ptr<MovieDefImpl> pDefImpl;     // 0x40
    unsigned int Done;              // 0x48 (volatile in the SDK; this destructor does not touch it)
};

// Releases pDefImpl, UrlStrGfx, Url, Level0Path and pLoadStates in that order, then runs Task's destructor.
MoviePreloadTask::~MoviePreloadTask()
{
}

}}  // namespace Scaleform::GFx
}   // namespace f4m_142272980

// @f4 0x142272ad0
// Scaleform::GFx::LoadBinaryTask::`scalar deleting destructor'
namespace f4m_142272ae0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_LoadBinaryTask_dtor(void*, int);

void* GFx_LoadBinaryTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_LoadBinaryTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272ae0

// @f4 0x142272b60
// Scaleform::GFx::LoadQueueEntryMT_LoadBinary::`scalar deleting destructor'
namespace f4m_142272b70 {
struct MemoryManager_142276d00;

extern void* DAT_142edfa68;
extern void* DAT_142edf9f0;
extern MemoryManager_142276d00* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* object);

struct RefCounted_142272b70
{
    virtual void unk00(int flags) = 0;
};

struct Object_142272b70
{
    void* vtable;                      
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_142272b70* unk20;       
    void* unk28;                       
    void* unk30;                       
};

Object_142272b70* GFx_LoadQueueEntryMT_LoadBinary_scalar_deleting_destructor(Object_142272b70* self, int flags)
{
    self->vtable = &DAT_142edfa68;

    if (self->unk30 != 0)
        Scaleform_RefCountImpl_Release(self->unk30);

    if (self->unk28 != 0)
        Scaleform_RefCountImpl_Release(self->unk28);

    RefCounted_142272b70* ref = self->unk20;
    self->vtable = &DAT_142edf9f0;

    if (ref != 0)
        ref->unk00(1);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *static_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, Object_142272b70*)>(vtbl[12])(manager, self);
    }

    return self;
}
}   // namespace f4m_142272b70

// @f4 0x142272be0
// Scaleform::GFx::LoadQueueEntryMT_LoadVars::`scalar deleting destructor'
namespace f4m_142272bf0 {
struct MemoryManager_142276d00;

extern void* DAT_142edfa38;
extern void* DAT_142edf9f0;
extern MemoryManager_142276d00* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* object);

struct RefCounted_142272bf0
{
    virtual void Release(int flags) = 0;
};

struct Object_142272bf0
{
    void* vtable;                      
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_142272bf0* unk20;       
    void* unk28;                       
    void* unk30;                       
};

Object_142272bf0* GFx_LoadQueueEntryMT_LoadVars_scalar_deleting_destructor(Object_142272bf0* self, int flags)
{
    self->vtable = &DAT_142edfa38;

    if (self->unk30 != 0)
        Scaleform_RefCountImpl_Release(self->unk30);

    if (self->unk28 != 0)
        Scaleform_RefCountImpl_Release(self->unk28);

    RefCounted_142272bf0* ref = self->unk20;
    self->vtable = &DAT_142edf9f0;

    if (ref != 0)
        ref->Release(1);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *static_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, Object_142272bf0*)>(vtbl[12])(manager, self);
    }

    return self;
}
}   // namespace f4m_142272bf0

// @f4 0x142272c60
// Scaleform::GFx::LoadVarsTask::`scalar deleting destructor'
namespace f4m_142272c70 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_LoadVarsTask_dtor(void*, int);

void* GFx_LoadVarsTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_LoadVarsTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272c70

// @f4 0x142272ca0
// Scaleform::GFx::MoviePreloadTask::`scalar deleting destructor'
namespace f4m_142272cb0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_MoviePreloadTask_dtor(void*, int);

void* GFx_MoviePreloadTask_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_MoviePreloadTask_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142272cb0

// @f4 0x1422730a0
// Scaleform::GFx::LoadBinaryTask::GetData   gfx_playertasks.cpp:231
namespace f4m_1422730b0 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorGH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    void Resize(unsigned __int64 newSize);
};

template <class ArrayDataType>
class ArrayBase {
public:
    ArrayDataType Data;

    unsigned __int64 GetSize() const { return Data.Size; }
    typename ArrayDataType::ValueType* GetDataPtr() { return Data.Data; }
    const typename ArrayDataType::ValueType* GetDataPtr() const { return Data.Data; }
    void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> > {
};

namespace GFx {

class Task {
public:
    virtual ~Task();
    char pad_task[16];
};

class LoadBinaryTask : public Task {
public:
    // src: PC_PDB_2019 0x1422730b0
    bool GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data, int* fileLen, bool* succeeded) const;

    void* pLoadStates;
    void* Level0Path;
    void* Url;
    Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Data;
    int FileLen;
    volatile unsigned int Done;
    bool Succeeded;
};

bool LoadBinaryTask::GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data, int* fileLen, bool* succeeded) const
{
    if (Done != 1)
        return false;

    data->Resize(Data.GetSize());
    memcpy(data->GetDataPtr(), Data.GetDataPtr(), Data.GetSize());
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422730b0

// @f4 0x142273180
// Scaleform::GFx::GetUrlStrGfx   gfx_playertasks.cpp:25
namespace f4m_142273190 {
extern char DAT_142d271d0[];
extern char DAT_142eb9818[];

struct String_142273190
{
    uint64_t length;             
    uint32_t unk08;              
    char data[1];                
};

struct Holder_142273190
{
    String_142273190* string;    
};

static inline uint64_t StringLength_142273190(const String_142273190* str)
{
    return str->length & 0x7fffffffffffffffULL;
}

void Scaleform_String_ctor_2(void* context);
int Scaleform_String_CompareNoCase(const char* text, const char* suffix);
void Scaleform_String_Clear(void* context);
void Scaleform_String_AppendString(void* context, const char* data, uint64_t length);

void* Scaleform_GFx_GetUrlStrGfx(void* context, Holder_142273190* holder)
{
    Scaleform_String_ctor_2(context);
    String_142273190* first = (String_142273190*)((uintptr_t)holder->string & ~3ULL);
    if (StringLength_142273190(first) > 4)
    {
        if (Scaleform_String_CompareNoCase((const char*)first + 8 + StringLength_142273190(first), DAT_142d271d0) == 0)
        {
            Scaleform_String_Clear(context);
            String_142273190* second = (String_142273190*)((uintptr_t)holder->string & ~3ULL);
            Scaleform_String_AppendString(context, second->data, StringLength_142273190(second) - 4);
            Scaleform_String_AppendString(context, DAT_142eb9818, -1);
        }
    }
    return context;
}
}   // namespace f4m_142273190

// @f4 0x142273220
// Scaleform::GFx::MoviePreloadTask::IsDone   gfx_playertasks.cpp:70
namespace f4m_142273230 {
// src: PC_PDB_2019 0x142273230
namespace Scaleform { namespace GFx {

class MoviePreloadTask {
public:
    unsigned char m_task[24];      // 0x00 base class Scaleform::GFx::Task
    void* pLoadStates;             // 0x18
    unsigned int LoadFlags;        // 0x20
    void* m_level0Path;            // 0x28
    void* m_url;                   // 0x30
    void* m_urlStrGfx;             // 0x38
    void* pDefImpl;                // 0x40
    volatile unsigned int Done;    // 0x48
    bool IsDone() const;
};

bool MoviePreloadTask::IsDone() const
{
    auto const& done = Done;
    return done == 1;
}

}}
}   // namespace f4m_142273230

// @f4 0x142b212c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b212d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer setting a global 3x4 matrix to identity)
void InitIdentityMatrix142b212d0()
{
    memset(Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b212d0
