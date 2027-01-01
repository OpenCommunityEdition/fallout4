#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142040a50
// Scaleform::GFx::Loader::Loader   gfx_loader.cpp:268
namespace f4m_142040a60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eae710[];
void GFx_Loader_InitLoader(Object*);

void* GFx_Loader_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142eae710;
    GFx_Loader_InitLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_142040a60

// @f4 0x142040a80
// Scaleform::GFx::Loader::Loader   gfx_loader.cpp:282
namespace f4m_142040a90 {
extern void* DAT_142eae710;
extern void* Scaleform_Memory_pGlobalHeap;

void GFx_ValidateEvaluation(void* object);
void* GFx_LoaderImpl_ctor(void* object, void* arg);
void Scaleform_RefCountImpl_AddRef(void* object);

struct Source_142040a90
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

struct Result_142040a90
{
    const void* const* vtable;  
    void* unk08;
    void* unk10;
};

Result_142040a90* GFx_Loader_ctor_2(Result_142040a90* result, Source_142040a90* source)
{
    result->vtable = &DAT_142eae710;
    GFx_ValidateEvaluation(result);

    void* manager = Scaleform_Memory_pGlobalHeap;
    void* allocated = (*(void* (__fastcall**)(void*, int, int))(*(uint64_t*)manager + 0x50))(manager, 0x78, 0);

    if (allocated != 0)
        allocated = GFx_LoaderImpl_ctor(allocated, source->unk08);

    result->unk08 = allocated;
    result->unk10 = source->unk10;

    if (result->unk10 != 0)
        Scaleform_RefCountImpl_AddRef(result->unk10);

    return result;
}
}   // namespace f4m_142040a90

// @f4 0x142040af0
// Scaleform::GFx::Loader::Loader   gfx_loader.cpp:275
namespace f4m_142040b00 {
extern void* DAT_142eae710;

void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);
void GFx_Loader_InitLoader(void* self, void* args);

struct RefPtr_142040b00
{
    void* ptr;
};

struct Args_142040b00
{
    int unk00;
    RefPtr_142040b00 first;
    RefPtr_142040b00 second;
};

void* GFx_Loader_ctor_3(void* self, RefPtr_142040b00* a, RefPtr_142040b00* b)
{
    *(void**)self = &DAT_142eae710;

    Args_142040b00 args;
    args.unk00 = 0;

    void* firstPtr = a->ptr;
    if (firstPtr != 0)
        Scaleform_RefCountImpl_AddRef(firstPtr);

    void* secondPtr = b->ptr;
    void* savedFirst = a->ptr;
    args.first.ptr = savedFirst;

    if (secondPtr != 0)
        Scaleform_RefCountImpl_AddRef(secondPtr);

    void* savedSecond = b->ptr;
    args.second.ptr = savedSecond;

    GFx_Loader_InitLoader(self, &args);

    if (savedSecond != 0)
        Scaleform_RefCountImpl_Release(savedSecond);
    if (savedFirst != 0)
        Scaleform_RefCountImpl_Release(savedFirst);

    return self;
}
}   // namespace f4m_142040b00

// @f4 0x142040b80
// Scaleform::GFx::Loader::LoaderConfig::LoaderConfig   gfx_loader.h:1599
namespace f4m_142040b90 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_AddRef(); /* AddRef */ };
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) {
        if (src.pObject)
            src.pObject->Scaleform_RefCountImpl_AddRef();
        pObject = src.pObject;
    }
    C* pObject;
};
namespace GFx {
class FileOpenerBase : public RefCountVImpl {};
class ZlibSupportBase : public RefCountVImpl {};
class Loader {
public:
    struct LoaderConfig {
        LoaderConfig(unsigned loadFlags, const Ptr<FileOpenerBase>& pfileOpener, const Ptr<ZlibSupportBase>& zlib);
        unsigned DefLoadFlags;              // 00
        Ptr<FileOpenerBase> pFileOpener;    // 08
        Ptr<ZlibSupportBase> pZLibSupport;  // 10
    };
};
}}

// src: PC_PDB_2019 0x142040b90
Scaleform::GFx::Loader::LoaderConfig::LoaderConfig(unsigned loadFlags, const Ptr<FileOpenerBase>& pfileOpener, const Ptr<ZlibSupportBase>& zlib)
    : DefLoadFlags(loadFlags), pFileOpener(pfileOpener), pZLibSupport(zlib) {
}
}   // namespace f4m_142040b90

// @f4 0x142040c60
// Scaleform::GFx::System::System   gfx_loader.cpp:436
namespace f4m_142040c70 {
extern void Scaleform_System_Init(uint64_t, uint64_t);

uint64_t GFx_System_ctor(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Scaleform_System_Init((uint64_t)(argument2), (uint64_t)(argument3));
  return argument1;
}
}   // namespace f4m_142040c70

// @f4 0x142040c80
// Scaleform::GFx::System::System   gfx_loader.cpp:430
namespace f4m_142040c90 {
namespace Scaleform
{
    class SysAllocBase;

    namespace MemoryHeap
    {
        struct HeapDesc
        {
            unsigned int Flags;
            size_t MinAlign;
            size_t Granularity;
            size_t Reserve;
            size_t Threshold;
            size_t Limit;
            size_t HeapId;
            size_t Arena;
        };
    }

    class System
    {
    public:
        static void Init(const MemoryHeap::HeapDesc& rootHeapDesc, SysAllocBase* psysAlloc);
    };

    namespace GFx
    {
        class System : public Scaleform::System
        {
        public:
            System(Scaleform::SysAllocBase* psysAlloc);
        };
    }
}

// src: PC_PDB_2019 0x142040c90
Scaleform::GFx::System::System(Scaleform::SysAllocBase* psysAlloc)
{
    MemoryHeap::HeapDesc rootHeapDesc = { 0, 16, 0x4000, 0x4000, 0x40000, 0, 1, 0 };
    Scaleform::System::Init(rootHeapDesc, psysAlloc);
}
}   // namespace f4m_142040c90

// @f4 0x142040d30
// Scaleform::GFx::Loader::~Loader   gfx_loader.cpp:297
namespace f4m_142040d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eae710[];
void Scaleform_RefCountImpl_Release(void*);

void* GFx_Loader_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eae710;
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8);
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m10);
    }
    apArg1->m0 = DAT_142eae6e8;
    return DAT_142eae6e8;
}
}   // namespace f4m_142040d40

// @f4 0x142040d70
// Scaleform::GFx::Loader::LoaderConfig::~LoaderConfig
namespace f4m_142040d80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void Scaleform_RefCountImpl_Release(void* object);

struct LoaderConfig
{
    uint8_t unknown000[0x08];
    void* unknown008;
    void* unknown010;
};

void Loader_LoaderConfig_dtor(LoaderConfig* object)
{
    void* first = object->unknown010;
    if (first != NULL)
        Scaleform_RefCountImpl_Release(first);
    void* second = object->unknown008;
    if (second != NULL)
        Scaleform_RefCountImpl_Release(second);
}
}   // namespace f4m_142040d80

// @f4 0x142040f00
// Scaleform::GFx::Loader::`scalar deleting destructor'
namespace f4m_142040f10 {
void Scaleform_RefCountImpl_Release(void* object);
void op_delete(void* object);

extern void* DAT_142eae710;
extern void* DAT_142eae6e8;

struct UnkObject_142040f10
{
    void* vftable;      
    void* unk08;        
    void* unk10;        
};

UnkObject_142040f10* GFx_Loader_scalar_deleting_destructor(UnkObject_142040f10* object, int flags)
{
    object->vftable = &DAT_142eae710;

    if (object->unk08 != 0)
        Scaleform_RefCountImpl_Release(object->unk08);

    if (object->unk10 != 0)
        Scaleform_RefCountImpl_Release(object->unk10);

    object->vftable = &DAT_142eae6e8;

    if (flags & 1)
        op_delete(object);

    return object;
}
}   // namespace f4m_142040f10

// @f4 0x142041030
// Scaleform::GFx::URLBuilder::BuildURL   gfx_loader.cpp:49
namespace f4m_142041040 {
void GFx_URLBuilder_DefaultBuildURL(void*, void*, void*);

void GFx_URLBuilder_BuildURL(void* apArg1, void* apArg2, void* apArg3)
{
    GFx_URLBuilder_DefaultBuildURL(apArg2, apArg3, apArg3);
}
}   // namespace f4m_142041040

// @f4 0x142041040
// Scaleform::GFx::Loader::CancelLoading   gfx_loader.cpp:417
namespace f4m_142041050 {
class PinnedArrayAllocator;
void GFx_LoaderImpl_CancelLoading(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void GFx_Loader_CancelLoading();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::GFx_Loader_CancelLoading()
{
    GFx_LoaderImpl_CancelLoading(allocator);
}
}   // namespace f4m_142041050

// @f4 0x142041050
// Scaleform::GFx::Loader::CheckTagLoader   gfx_loader.cpp:340
namespace f4m_142041060 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
    bool operator!=(const T* other) const { return pObject != other; }
};
namespace GFx {
class LoadProcess;
struct TagInfo;
typedef void (*TagLoader)(LoadProcess*, const TagInfo&);
extern "C" TagLoader Scaleform_GFx_SWF_TagLoaderTable[92], Scaleform_GFx_GFx_GFX_TagLoaderTable[10];
class LoaderImpl {
    static TagLoader FindTagLoader(unsigned tag) {
        if (tag < 92)
            return Scaleform_GFx_SWF_TagLoaderTable[tag];
        if (tag >= 1000 && tag < 1010)
            return Scaleform_GFx_GFx_GFX_TagLoaderTable[tag - 1000];
        return 0;
    }
public:
    bool CheckTagLoader(unsigned tag) const { return FindTagLoader(tag) != 0; }
};
class Loader {
    Ptr<LoaderImpl> pImpl;
protected:
    virtual bool CheckTagLoader(int tag) const;
};

// src: PC_PDB_2019 0x142041060
bool Loader::CheckTagLoader(int tag) const
{
    return pImpl != 0 ? pImpl->CheckTagLoader(tag) : 0;
}
}}
}   // namespace f4m_142041060

// @f4 0x1420410b0
// Scaleform::GFx::LoaderImpl::CheckTagLoader   gfx_loaderimpl.h:514
namespace f4m_1420410c0 {
namespace Scaleform { namespace GFx {
class LoadProcess;
struct TagInfo;
typedef void (*TagLoader)(LoadProcess*, const TagInfo&);
extern "C" TagLoader Scaleform_GFx_SWF_TagLoaderTable[92], Scaleform_GFx_GFx_GFX_TagLoaderTable[10];
class LoaderImpl {
    static TagLoader FindTagLoader(unsigned tag) {
        if (tag < 92)
            return Scaleform_GFx_SWF_TagLoaderTable[tag];
        if (tag >= 1000 && tag < 1010)
            return Scaleform_GFx_GFx_GFX_TagLoaderTable[tag - 1000];
        return 0;
    }
public:
    bool CheckTagLoader(unsigned tag) const;
};

// src: PC_PDB_2019 0x1420410c0
bool LoaderImpl::CheckTagLoader(unsigned tag) const
{
    return FindTagLoader(tag) != 0;
}
}}
}   // namespace f4m_1420410c0

// @f4 0x142041110
// Scaleform::GFx::Loader::CreateMovie   gfx_loader.cpp:387
namespace f4m_142041120 {
namespace Scaleform {
namespace GFx {

class LoaderImpl;
class MovieDef;

// A movie loader: its implementation at 0x8, default load flags at 0x18.  src: modding community (CommonLibF4 Scaleform::GFx::Loader)
class Loader {
public:
    MovieDef* CreateMovie(const char* filename, uint32_t loadConstants, uint64_t memoryArena);

    void* vtable;
    LoaderImpl* impl;
    uint64_t unk10;
    uint32_t defLoadFlags;
};

}
}

Scaleform::GFx::MovieDef* GFx_LoaderImpl_CreateMovie(Scaleform::GFx::LoaderImpl* impl, const char* filename, uint32_t loadConstants, uint64_t memoryArena);

namespace Scaleform {
namespace GFx {

// Loads a movie from a file name with the loader's default flags added; none for an empty name.  src: modding community (CommonLibF4 + Address Library)
MovieDef* Loader::CreateMovie(const char* filename, uint32_t loadConstants, uint64_t memoryArena)
{
    if (!filename || !*filename || !impl) {
        return 0;
    }
    return GFx_LoaderImpl_CreateMovie(impl, filename, loadConstants | defLoadFlags, memoryArena);
}

}
}
}   // namespace f4m_142041120

// @f4 0x142041140
// Scaleform::GFx::URLBuilder::DefaultBuildURL   gfx_loader.cpp:54
namespace f4m_142041150 {
extern "C" bool GFx_URLBuilder_IsPathAbsolute(void* self);
extern "C" void Scaleform_String_op_assign(void* self, void* other);
extern "C" void Scaleform_String_AppendString(void* self, const char* str, int64_t len);
extern "C" void Scaleform_String_op_add(void* self, void* other);
extern "C" const char DAT_142d38368[];

struct Cls_142041150 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void GFx_URLBuilder_DefaultBuildURL(Cls_142041150* self, Cls_142041150* other)
{
    uint64_t v = other->unk08 & 0xFFFFFFFFFFFFFFFCULL;
    if (GFx_URLBuilder_IsPathAbsolute(reinterpret_cast<void*>(v + 0xC))) {
        Scaleform_String_op_assign(self, &other->unk08);
        return;
    }
    uint64_t a = other->unk10 & 0xFFFFFFFFFFFFFFFCULL;
    uint64_t len = *reinterpret_cast<uint64_t*>(a) & 0x7FFFFFFFFFFFFFFFULL;
    if (len > 0) {
        Scaleform_String_op_assign(self, &other->unk10);
        uint64_t b = other->unk10 & 0xFFFFFFFFFFFFFFFCULL;
        int c = *reinterpret_cast<signed char*>(b + len + 0xB);
        if (c != 0x5C && c != 0x2F) {
            Scaleform_String_AppendString(self, DAT_142d38368, -1);
        }
        Scaleform_String_op_add(self, &other->unk08);
    } else {
        Scaleform_String_op_assign(self, &other->unk08);
    }
}
}   // namespace f4m_142041150

// @f4 0x142041210
// Scaleform::GFx::System::Destroy   gfx_loader.cpp:460
namespace f4m_142041220 {
void Scaleform_System_Destroy();

void GFx_System_Destroy(void)
{
    Scaleform_System_Destroy();
    return;
}
}   // namespace f4m_142041220

// @f4 0x142041220
// Scaleform::GFx::URLBuilder::ExtractFilePath   gfx_loader.cpp:137
namespace f4m_142041230 {
// Scaleform::String: 8 bytes, union of DataDesc* or HeapTypeBits // src: PDB 1.10.155
struct Scaleform_String_DataDesc;
struct Scaleform_String {
  union {
    Scaleform_String_DataDesc *pData;
    unsigned __int64 HeapTypeBits;
  } ___u0;
};

// DataDesc: Size (8 bytes), RefCount (4 bytes volatile int), Data[1] // src: PDB 1.10.155
struct Scaleform_String_DataDesc {
  unsigned __int64 Size;
  long RefCount;
  char Data[1];
};


// Callee declarations
unsigned __int64 __fastcall Scaleform_String_GetLength(Scaleform_String *str);
unsigned int __fastcall Scaleform_String_GetCharAt(Scaleform_String *str, __int64 index);
const Scaleform_String *__fastcall Scaleform_String_Substring(Scaleform_String *str, Scaleform_String *result, unsigned int start, unsigned __int64 length);
void __fastcall Scaleform_String_op_assign(Scaleform_String *dst, const Scaleform_String *src);

// Global heap pointer
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// ExtractFilePath: strip everything after the last '/' or '\' in the path // src: PDB 1.10.155
bool __fastcall GFx_URLBuilder_ExtractFilePath(Scaleform_String *str) {
  __int64 index = Scaleform_String_GetLength(str) - 1;
  if (index >= 0) {
    while (1) {
      unsigned int ch = Scaleform_String_GetCharAt(str, index);
      if (ch == 47 || ch == 92)
        break;
      --index;
      if (index >= 0)
        continue;
      goto done;
    }
    Scaleform_String temp;
    const Scaleform_String *sub = Scaleform_String_Substring(str, &temp, 0, index + 1);
    Scaleform_String_op_assign(str, sub);
    Scaleform_String_DataDesc *desc = (Scaleform_String_DataDesc *)(temp.___u0.HeapTypeBits & ~(unsigned __int64)3);
    if (_InterlockedDecrement(&desc->RefCount) == 0) {
      void *heapPtr = (void *)Scaleform_Memory_pGlobalHeap;
      void **vtable = (void **)*(void **)heapPtr;
      ((void(__fastcall **)(void *, void *))vtable)[0x60 / 8](heapPtr, desc);
    }
  }
done:
  return index >= 0;
}
}   // namespace f4m_142041230

// @f4 0x1420412f0
// Scaleform::GFx::Loader::GetMovieInfo   gfx_loader.cpp:370
namespace f4m_142041300 {
struct Target_142041300;
bool GFx_LoaderImpl_GetMovieInfo(Target_142041300* target, const char* name, void* a, void* b, uint32_t flags) throw();

struct Owner_142041300
{
    uint64_t pad;
    Target_142041300* target;   // 0x08
    uint64_t pad2;
    uint32_t flags;             // 0x18

    int Send(const char* name, void* a, void* b, uint32_t extra)
    {
        if (target)
            return GFx_LoaderImpl_GetMovieInfo(target, name, a, b, flags | extra);
        return 0;
    }
};

uint8_t GFx_Loader_GetMovieInfo(Owner_142041300* self, const char* name, void* a, void* b, uint32_t extra)
{
    if (name && *name && a)
        return self->Send(name, a, b, extra);
    return 0;
}
}   // namespace f4m_142041300

// @f4 0x142041340
// Scaleform::GFx::Loader::GetResourceLib   gfx_loader.cpp:359
namespace f4m_142041350 {
struct C {
    long long unk00;
    long long unk08;
    void* unk10;
};

void* GFx_Loader_GetResourceLib(C* self)
{
    return self->unk10;
}
}   // namespace f4m_142041350

// @f4 0x1420413c0
// Scaleform::GFx::Loader::GetStateBagImpl   gfx_loader.cpp:335
namespace f4m_1420413d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x10.  src: reasoned name
struct Part {
    char unknown000[0x10];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* GFx_Loader_GetStateBagImpl() const;
};

// The part's member, or the default when there is no part.
Member* Owner::GFx_Loader_GetStateBagImpl() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1420413d0

// @f4 0x1420414a0
// Scaleform::GFx::System::Init   gfx_loader.cpp:449
namespace f4m_1420414b0 {
void Scaleform_System_Init();

void GFx_System_Init(void)
{
    Scaleform_System_Init();
    return;
}
}   // namespace f4m_1420414b0

// @f4 0x1420415d0
// Scaleform::GFx::URLBuilder::IsPathAbsolute   gfx_loader.cpp:85
namespace f4m_1420415e0 {
namespace Scaleform {
namespace UTF8Util {
    unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}
}

static inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}

namespace Scaleform {
namespace GFx {
class URLBuilder
{
public:
    static bool IsPathAbsolute(const char* putf8str);
};

// src: PC_PDB_2019 0x1420415e0
bool URLBuilder::IsPathAbsolute(const char* putf8str)
{
    if (!putf8str || !*putf8str)
        return true;
    unsigned long c = DecodeNextChar(&putf8str);
    if (c == '/' || c == 0x5c)
        return true;
    for (;;)
    {
        if (c == 0)
            return false;
        if (c == ':')
        {
            c = DecodeNextChar(&putf8str);
            if (c == '/' || c == 0x5c)
                return true;
        }
        else if (c == '/' || c == 0x5c)
            return false;
        c = DecodeNextChar(&putf8str);
    }
}
}
}
}   // namespace f4m_1420415e0

// @f4 0x142041660
// Scaleform::GFx::URLBuilder::IsProtocol   gfx_loader.cpp:161
namespace f4m_142041670 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Loader.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142041670
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    ~String()
    {
        GetData()->Release();
    }
    String  GetProtocol() const;
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    static bool  __cdecl IsProtocol(const String& path);
};
}}
namespace Scaleform { namespace GFx {
bool URLBuilder::IsProtocol(const String& path)
{
    String protocol = path.GetProtocol();
    return (protocol == "http://" || protocol == "file://" || protocol == "https://");
}
}
}
}   // namespace f4m_142041670

// @f4 0x142041750
// Scaleform::GFx::StateBag::OpenFile   gfx_loader.cpp:260
namespace f4m_142041760 {
extern "C" void* GFx_StateBag_GetLog(void* self, void* out);
extern "C" void* GFx_StateBag_OpenFileEx(void* self, void* arg, void* val);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

extern "C" void* GFx_StateBag_OpenFile(void* self, void* arg)
{
    void* local;
    void** result = static_cast<void**>(GFx_StateBag_GetLog(self, &local));
    void* ret = GFx_StateBag_OpenFileEx(self, arg, *result);
    if (local != nullptr) {
        Scaleform_RefCountImpl_Release(local);
    }
    return ret;
}
}   // namespace f4m_142041760

// @f4 0x1420417a0
// Scaleform::GFx::StateBag::OpenFileEx   gfx_loader.cpp:243
namespace f4m_1420417b0 {
namespace Scaleform {
class File;
class Log;
class RefCountVImpl;
namespace GFx {
class StateBag;
}
}
namespace Scaleform {
namespace GFx {
class StateBag {
public:
    Scaleform::File * OpenFileEx(char const * pfilename, Scaleform::Log * plog);
};
}
class RefCountVImpl {
public:
    void Release();
};
}

void Scaleform_Log_LogError(uint8_t *, char *, char *, ...);

// src: PC_PDB_2019 0x1420417b0
Scaleform::File * Scaleform::GFx::StateBag::OpenFileEx(char const * pfilename, Scaleform::Log * plog)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)pfilename;
    uint8_t * a2 = (uint8_t *)plog;
    struct { int64_t *v; } w_v1;
    uint8_t *v2;

    w_v1.v = (int64_t *)(*(uint64_t (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x18))(self,0xc);
    if (w_v1.v == (int64_t *)0x0) {
        if (a2 != (uint8_t *)0x0) {
            Scaleform_Log_LogError(a2,"Loader failed to open '%s', FileOpener not installed",a1);
        }
        return (Scaleform::File *)((uint8_t *)0x0);
    }
    v2 = (uint8_t *)(*(uint64_t (**)(int64_t *, char *, uint8_t *, uint64_t, uint32_t))(*w_v1.v + 0x18))(w_v1.v,a1,a2,0x21,0x1b6);
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return (Scaleform::File *)(v2);
}
}   // namespace f4m_1420417b0

// @f4 0x142041850
// Scaleform::GFx::Loader::SetResourceLib   gfx_loader.cpp:346
namespace f4m_142041860 {
namespace Scaleform {
class RefCountVImpl;
namespace GFx {
class Loader;
class ResourceLib;
}
}
namespace Scaleform {
namespace GFx {
class Loader {
public:
    void SetResourceLib(Scaleform::GFx::ResourceLib * plib);
};
}
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

// src: PC_PDB_2019 0x142041860
void Scaleform::GFx::Loader::SetResourceLib(Scaleform::GFx::ResourceLib * plib)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)plib;
    int64_t v1;
    struct { int64_t v; } w_v2;
    int64_t v3;

    if (*(int64_t *)(self + 8) != 0) {
        if (a1 != (uint8_t *)0x0) {
            ((Scaleform::RefCountVImpl *)(a1))->AddRef();
        }
        if (*(int64_t *)(self + 0x10) != 0) {
            ((Scaleform::RefCountVImpl *)(*(int64_t *)(self + 0x10)))->Release();
        }
        *(uint8_t **)(self + 0x10) = a1;
        v1 = *(int64_t *)(a1 + 0x10);
        w_v2.v = *(int64_t *)(self + 8);
        if (v1 != 0) {
            ((Scaleform::RefCountVImpl *)((uint8_t *)(v1)))->AddRef();
        }
        v3 = *(int64_t *)(w_v2.v + 0x28);
        if (v3 != 0) {
            ((Scaleform::RefCountVImpl *)(v3))->Release();
        }
        *(int64_t *)(w_v2.v + 0x28) = v1;
    }
    return;
}
}   // namespace f4m_142041860
