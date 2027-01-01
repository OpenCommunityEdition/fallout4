#include "f4_common.h"
#include <atomic>
#include <memory>
#include <new>
#include <stdarg.h>
#include <cstdarg>
#include <stdint.h>
#include <vector>

// @f4 0x14262a2d0
// ??$AllocateInstance@VUgcUploadDetails@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_14262a2e0 {
// impl_Memory_AllocateInstance: calls the function the global impl_Memory_s_allocator points to with 0x230.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance()
{
    impl_Memory_s_allocator(0x230);
}
}   // namespace f4m_14262a2e0

// @f4 0x14262a2e0
// ??$Create@VUgcUploadDetails@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUgcUploadDetails@bnet@@@2@PEAVUgcUploadDetails@2@@Z
namespace f4m_14262a2f0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_14262a2f0

// @f4 0x14262a320
// ??$Delete@VUgcUploadDetails@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcUploadDetails@2@@Z
namespace f4m_14262a330 {
extern void* DAT_1465a34c0;

void bnet_UgcUploadDetails_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcUploadDetails_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14262a330

// @f4 0x14262a350
// ??$Deleter@VUgcUploadDetails@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcUploadDetails@2@@Z
namespace f4m_14262a360 {
extern void* DAT_1465a34c0;

void bnet_UgcUploadDetails_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcUploadDetails_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14262a360

// @f4 0x14262a380
// ??$New@VUgcUploadDetails@bnet@@@Memory@_impl@bnet@@SAPEAVUgcUploadDetails@2@XZ
namespace f4m_14262a390 {
extern void* (*impl_Memory_s_allocator)(int);

void bnet_UgcUploadDetails_ctor(void*);

void impl_Memory_New()
{
    void* result = impl_Memory_s_allocator(560);
    if (result != 0) {
        bnet_UgcUploadDetails_ctor(result);
    }
}
}   // namespace f4m_14262a390

// @f4 0x14262a3c0
// ??$SetData@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUgcUploadDetails@bnet@@@1@@Z
namespace f4m_14262a3d0 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner14262a3d0 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer14262a3d0 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner14262a3d0 inner;         // 0x18
};

void bnet_Callback_SetData(Outer14262a3d0* self, Inner14262a3d0* other)
{
    self->hasValue = true;

    Inner14262a3d0& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner14262a3d0* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_14262a3d0

// @f4 0x14262a410
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@
namespace f4m_14262a420 {
namespace bnet {

class BaseTarget_14262a420 {};
class DerivedSource_14262a420 : public BaseTarget_14262a420 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_14262a420> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14262a420>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262a420*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262a420> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262a420>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262a420>(static_cast<bnet::BaseTarget_14262a420*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262a420

// @f4 0x14262a440
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr
namespace f4m_14262a450 {
struct Request14262a450;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14262a450* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14262a450 {
    Request14262a450* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request14262a450* Request14262a450::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_14262a450

// @f4 0x14262a4a0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VUgcUploa
namespace f4m_14262a4b0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14262a4b0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14262a4b0* self, size_t cap);
void std_vector_push_back(SmallVec_14262a4b0* self, const char* const* val);

struct SmallVec_14262a4b0 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_14262a4b0 {
    uint8_t unk00[0x18];
    ~CbSlot_14262a4b0();
};

struct CbBase_14262a4b0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262a4b0 Clone() const;
};

struct Member215d8_14262a4b0;
void impl_JsonBuilder_ctor(Member215d8_14262a4b0* self);
struct Member215d8_14262a4b0 {
    uint8_t unk00[0x1070];
    Member215d8_14262a4b0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14262a4b0();
};

struct HttpRequestBase_14262a4b0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14262a4b0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262a4b0 {
    virtual ~HttpRequestBase_14262a4b0();
    uint8_t unk08[0x1158];
    SmallVec_14262a4b0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262a4b0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262ab10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcUploadDetails;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262a4b0 {
public:
    Member215d8_14262a4b0 m_215d8;
    CbSlot_14262a4b0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262a4b0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcUploadDetails>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262a4b0& cb, bool a7)
    : HttpRequestBase_14262a4b0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262ab10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14262a4b0

// @f4 0x14262a690
// ??0UgcUploadDetails@bnet@@QEAA@XZ
namespace f4m_14262a6a0 {
struct Pool_14262a6a0 {
    uint64_t data;
    uint64_t cursor;
    uint64_t end;
    uint64_t limit;
    uint8_t flag;
    void Init() throw() { uint64_t* d = &data; *d = 0; cursor = 0; end = 0; limit = 0; flag = 0; cursor = *d; }
};

struct Obj_14262a6a0 {
    uint32_t kind;                  // 0x00
    char pad04[4];
    Pool_14262a6a0 pool0;           // 0x08
    char pad30[0x50 - 0x30];
    uint64_t f50;                   // 0x50
    uint64_t f58;                   // 0x58
    Pool_14262a6a0 pool1;           // 0x60
    char pad88[0xc8 - 0x88];
    Pool_14262a6a0 pool2;           // 0xc8
    char padF0[0x1e8 - 0xf0];
    uint64_t f1e8;
    uint64_t f1f0;
    uint64_t f1f8;
    Pool_14262a6a0 pool3;           // 0x200
};

extern "C" Obj_14262a6a0* bnet_UgcUploadDetails_ctor(Obj_14262a6a0* self)
{
    self->kind = 0x17;
    self->pool0.Init();
    self->f50 = 0;
    self->f58 = 0;
    self->pool1.Init();
    self->pool2.Init();
    self->f1e8 = 0;
    self->f1f0 = 0;
    self->f1f8 = 0x1000000000000ULL;
    self->pool3.Init();
    return self;
}
}   // namespace f4m_14262a6a0

// @f4 0x14262a760
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14262a770 {
struct Member_14262a770 {
    ~Member_14262a770();   // 0x14260c2a0
};

struct Base_14262a770 {
    virtual ~Base_14262a770();   // 0x14260c030
};

struct HttpRequest_14262a770 : public Base_14262a770 {
    char unk08[0x215d0];
    Member_14262a770 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262a770();
};

// src: PDB 1.10.155
HttpRequest_14262a770::~HttpRequest_14262a770() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262a770

// @f4 0x14262a7c0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14262a7d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262a7d0

// @f4 0x14262a800
// ??1?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@QEAA@XZ
namespace f4m_14262a810 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262a810

// @f4 0x14262a840
// ??1UgcContentUploadDetailsRequest@bnet@@UEAA@XZ
namespace f4m_14262a850 {
struct Member_14262a850 {
    ~Member_14262a850();   // 0x14260c2a0
};

struct Base_14262a850 {
    virtual ~Base_14262a850();   // 0x14260c030
};

struct HttpRequest_14262a850 : public Base_14262a850 {
    char unk08[0x215d0];
    Member_14262a850 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262a850();
};

// src: PDB 1.10.155
HttpRequest_14262a850::~HttpRequest_14262a850() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262a850

// @f4 0x14262a8a0
// ??1UgcUploadDetails@bnet@@QEAA@XZ
namespace f4m_14262a8b0 {
typedef void (*deleter_t)(void*);
extern deleter_t DAT_1465a34c0;

struct UgcUploadDetails // src: PDB 1.10.155
{
    char pad_0[8];
    void* field_8;
    char pad_10[0x50];
    void* field_60;
    char pad_68[0x60];
    void* field_c8;
    char pad_d0[0x130];
    void* field_200;
};

void bnet_UgcUploadDetails_dtor(UgcUploadDetails* thisPtr) // src: PDB 1.10.155 bnet::UgcUploadDetails::~UgcUploadDetails
{
    void* ptr = thisPtr->field_200;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_200 = 0;
        *(void**)((char*)thisPtr + 0x208) = 0;
        *(void**)((char*)thisPtr + 0x210) = 0;
    }
    ptr = thisPtr->field_c8;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_c8 = 0;
        *(void**)((char*)thisPtr + 0xd0) = 0;
        *(void**)((char*)thisPtr + 0xd8) = 0;
    }
    ptr = thisPtr->field_60;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_60 = 0;
        *(void**)((char*)thisPtr + 0x68) = 0;
        *(void**)((char*)thisPtr + 0x70) = 0;
    }
    ptr = thisPtr->field_8;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_8 = 0;
        *(void**)((char*)thisPtr + 0x10) = 0;
        *(void**)((char*)thisPtr + 0x18) = 0;
    }
}
}   // namespace f4m_14262a8b0

// @f4 0x14262a940
// ??4?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14262a950 {
struct CallbackOwnedPointer14262a950 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14262a950* MoveCallbackOwnedPointer_14262a950(CallbackOwnedPointer14262a950* destination, CallbackOwnedPointer14262a950* source)
{
    const CallbackOwnedPointer14262a950::Release sourceRelease = source->release;
    const CallbackOwnedPointer14262a950::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14262a950::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14262a950

// @f4 0x14262a9d0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14262a9e0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262a9e0 {
    ~Member_14262a9e0();   // 0x14260c2a0
};

struct Base_14262a9e0 {
    virtual ~Base_14262a9e0();   // 0x14260c030
};

struct HttpRequest_14262a9e0 : public Base_14262a9e0 {
    char unk08[0x215d0];
    Member_14262a9e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262a9e0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262a9e0(HttpRequest_14262a9e0* p, unsigned int flags) {
    p->HttpRequest_14262a9e0::~HttpRequest_14262a9e0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262a9e0

// @f4 0x14262aa50
// ??_GUgcContentUploadDetailsRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14262aa60 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262aa60 {
    ~Member_14262aa60();   // 0x14260c2a0
};

struct Base_14262aa60 {
    virtual ~Base_14262aa60();   // 0x14260c030
};

struct HttpRequest_14262aa60 : public Base_14262aa60 {
    char unk08[0x215d0];
    Member_14262aa60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262aa60() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262aa60(HttpRequest_14262aa60* p, unsigned int flags) {
    p->HttpRequest_14262aa60::~HttpRequest_14262aa60();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262aa60

// @f4 0x14262aad0
// ??_GUgcUploadDetails@bnet@@QEAAPEAXI@Z
namespace f4m_14262aae0 {
void bnet_UgcUploadDetails_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14262aad0(void* apArg1, int apArg2)
{
    bnet_UgcUploadDetails_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14262aae0

// @f4 0x14262add0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_14262ade0 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace f4m_14262ade0

// @f4 0x14262adf0
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_14262ae00 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14262ae00

// @f4 0x14262ae10
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262ae20 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262ae20

// @f4 0x14262ae20
// ?GetOperationId@?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_14262ae30 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_14262ae30

// @f4 0x14262ae30
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262ae40 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262ae40

// @f4 0x14262af60
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_14262af70 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14262af70

// @f4 0x14262af70
// ?GetStatus@?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_14262af80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14262af80

// @f4 0x14262af80
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_14262af90 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace f4m_14262af90

// @f4 0x14262af90
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14262afa0 {
void detail_FixedString_Append(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append(apArg1);
}
}   // namespace f4m_14262afa0

// @f4 0x14262afc0
// ?SetError@?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14262afd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14262afd0

// @f4 0x14262afd0
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14262afe0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14262afe0

// @f4 0x14262b170
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14262b180 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262b180

// @f4 0x14262b180
// ?SetStatus@?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14262b190 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m30);
}
}   // namespace f4m_14262b190

// @f4 0x14262b190
// ?append@?$FixedString@D$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD@Z
namespace f4m_14262b1a0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_14262b1a0

// @f4 0x14262b1b0
// ?append@?$FixedString@D$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_14262b1c0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_14262b1c0

// @f4 0x14262b1e0
// ?format@?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_14262b1f0 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_14262b1f0

// @f4 0x14262b230
// ?reserve@?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_14262b240 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x80.
void detail_FixedString_reserve(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x80) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate(bytes, count);
        }
    }
}
}   // namespace f4m_14262b240

// @f4 0x14262b2c0
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14262b2d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262b2d0

// @f4 0x14262b300
// ?reset@?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@QEAAXXZ
namespace f4m_14262b310 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262b310
