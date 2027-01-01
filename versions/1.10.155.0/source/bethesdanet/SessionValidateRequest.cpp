#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265f240
// ??$Create@VSessionValidateResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VSessionValidateResult@bnet@@@2@PEAVSessionValidateResult@2@@Z
namespace f4m_14265f250 {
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
}   // namespace f4m_14265f250

// @f4 0x14265f280
// ??$Delete@VSessionValidateResult@bnet@@@Memory@_impl@bnet@@SAXPEAVSessionValidateResult@2@@Z
namespace f4m_14265f290 {
extern void* DAT_1465a34c0;

void bnet_SessionValidateResult_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_SessionValidateResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265f290

// @f4 0x14265f2b0
// ??$Deleter@VSessionValidateResult@bnet@@@Memory@_impl@bnet@@SAXPEAVSessionValidateResult@2@@Z
namespace f4m_14265f2c0 {
extern void* DAT_1465a34c0;

void bnet_SessionValidateResult_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_SessionValidateResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265f2c0

// @f4 0x14265f2e0
// ??$New@VSessionValidateResult@bnet@@@Memory@_impl@bnet@@SAPEAVSessionValidateResult@2@XZ
namespace f4m_14265f2f0 {
extern void* (*impl_Memory_s_allocator)(int);

void bnet_SessionValidateResult_ctor(void*);

void impl_Memory_New()
{
    void* result = impl_Memory_s_allocator(672);
    if (result != 0) {
        bnet_SessionValidateResult_ctor(result);
    }
}
}   // namespace f4m_14265f2f0

// @f4 0x14265f320
// ??$SetData@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VSessionValidateResult@bnet@@
namespace f4m_14265f330 {
struct MovePair_14265f330 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14265f330& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14265f330 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14265f330 pair;

    void bnet_Callback_SetData(MovePair_14265f330* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14265f330::bnet_Callback_SetData(MovePair_14265f330* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14265f330

// @f4 0x14265f370
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpRes
namespace f4m_14265f380 {
namespace bnet {

class BaseTarget_14265f380 {};
class DerivedSource_14265f380 : public BaseTarget_14265f380 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265f380> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14265f380>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265f380*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265f380> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265f380>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265f380>(static_cast<bnet::BaseTarget_14265f380*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265f380

// @f4 0x14265f3a0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Uniq
namespace f4m_14265f3b0 {
struct Request14265f3b0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14265f3b0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14265f3b0 {
    Request14265f3b0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request14265f3b0* Request14265f3b0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_14265f3b0

// @f4 0x14265f400
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VSes
namespace f4m_14265f410 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14265f410;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14265f410* self, size_t cap);
void std_vector_push_back(SmallVec_14265f410* self, const char* const* val);

struct SmallVec_14265f410 {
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

struct CbSlot_14265f410 {
    uint8_t unk00[0x18];
    ~CbSlot_14265f410();
};

struct CbBase_14265f410 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14265f410 Clone() const;
};

struct Member215d8_14265f410;
void impl_JsonBuilder_ctor(Member215d8_14265f410* self);
struct Member215d8_14265f410 {
    uint8_t unk00[0x1070];
    Member215d8_14265f410() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14265f410();
};

struct HttpRequestBase_14265f410;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14265f410* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14265f410 {
    virtual ~HttpRequestBase_14265f410();
    uint8_t unk08[0x1158];
    SmallVec_14265f410 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14265f410(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14265fb00 { void AddUserAgentHeader(const void* globalInfo); };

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
class SessionValidateResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14265f410 {
public:
    Member215d8_14265f410 m_215d8;
    CbSlot_14265f410 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265f410& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::SessionValidateResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265f410& cb, bool a7)
    : HttpRequestBase_14265f410(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14265fb00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14265f410

// @f4 0x14265f510
// ??0SessionValidateRequest@bnet@@QEAA@PEBDAEBVGlobalInfo@1@AEBV?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_14265f520 {
struct CbBase_14265f410;
struct RequestBodyWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* name, const char* value);
    void impl_JsonBuilder_ObjectEnd();
};
extern const char* DAT_1438ba220;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class SessionValidateResult;
typedef UniquePtr<SessionValidateResult> SessionValidateResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<SessionValidateResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14265f410&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
};
typedef HttpRequest<Callback<SessionValidateResultCallbackValue,HttpResponseInfo> > SessionValidateResultRequestBase;
class SessionValidateRequest : public SessionValidateResultRequestBase {
public:
    SessionValidateRequest(const char* token, const void* service, const CbBase_14265f410& callback);
private:
    unsigned char storage[0x215d8 - sizeof(SessionValidateResultRequestBase)];
    RequestBodyWriter writer;
};

// src: bnet::SessionValidateRequest RTTI and the bound HTTP base constructor.
SessionValidateRequest::SessionValidateRequest(const char* token, const void* service, const CbBase_14265f410& callback)
    : SessionValidateResultRequestBase(2, service, DAT_1438ba220, 1, callback, false)
{
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    writer.impl_JsonBuilder_ObjectBegin();
    writer.impl_JsonBuilder_AddKeyValue("session_token", token);
    writer.impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace f4m_14265f520

// @f4 0x14265f5c0
// ??0SessionValidateResult@bnet@@QEAA@XZ
namespace f4m_14265f5d0 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Triple {
    uint64_t a, b, c;
    void Init() { a = 0; b = 0; c = 0; }
};
struct Holder {
    RangeBuf r0;
    char pad0[0x48 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad1[0x90 - 0x48 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad2[0xf0 - 0x90 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad3[0x150 - 0xf0 - sizeof(RangeBuf)];
    Triple t;
    char pad4[0x170 - 0x150 - sizeof(Triple)];
    RangeBuf r4;
    char pad5[0x1d0 - 0x170 - sizeof(RangeBuf)];
    RangeBuf r5;
    char pad6[0x210 - 0x1d0 - sizeof(RangeBuf)];
    RangeBuf r6;
    char pad7[0x258 - 0x210 - sizeof(RangeBuf)];
    RangeBuf r7;
};

Holder* bnet_SessionValidateResult_ctor(Holder* self) {
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->t.Init();
    self->r4.Init();
    self->r5.Init();
    self->r6.Init();
    self->r7.Init();
    return self;
}
}   // namespace f4m_14265f5d0

// @f4 0x14265f730
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14265f740 {
struct Member_14265f740 {
    ~Member_14265f740();   // 0x14260c2a0
};

struct Base_14265f740 {
    virtual ~Base_14265f740();   // 0x14260c030
};

struct HttpRequest_14265f740 : public Base_14265f740 {
    char unk08[0x215d0];
    Member_14265f740 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265f740();
};

// src: PDB 1.10.155
HttpRequest_14265f740::~HttpRequest_14265f740() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265f740

// @f4 0x14265f790
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265f7a0 {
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
}   // namespace f4m_14265f7a0

// @f4 0x14265f7d0
// ??1?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265f7e0 {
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
}   // namespace f4m_14265f7e0

// @f4 0x14265f810
// ??1SessionValidateRequest@bnet@@UEAA@XZ
namespace f4m_14265f820 {
struct Member_14265f820 {
    ~Member_14265f820();   // 0x14260c2a0
};

struct Base_14265f820 {
    virtual ~Base_14265f820();   // 0x14260c030
};

struct HttpRequest_14265f820 : public Base_14265f820 {
    char unk08[0x215d0];
    Member_14265f820 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265f820();
};

// src: PDB 1.10.155
HttpRequest_14265f820::~HttpRequest_14265f820() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265f820

// @f4 0x14265f870
// ??1SessionValidateResult@bnet@@QEAA@XZ
namespace f4m_14265f880 {
struct SessionExternalAccountInfo; // src: PDB 1.10.155

struct SessionValidateResult // src: PDB 1.10.155
{
    SessionExternalAccountInfo* field_0;
    char pad_8[0x40];
    SessionExternalAccountInfo* field_48;
    char pad_50[0x40];
    SessionExternalAccountInfo* field_90;
    char pad_98[0x58];
    SessionExternalAccountInfo* field_f0;
    char pad_f8[0x78];
};

void __fastcall bnet_SessionExternalAccountInfo_dtor(SessionExternalAccountInfo* self); // src: PDB 1.10.155
extern "C" unsigned __int64 DAT_1465a34c0;

void __fastcall bnet_SessionValidateResult_dtor(SessionValidateResult* self) // src: PDB 1.10.155
{
    bnet_SessionExternalAccountInfo_dtor((SessionExternalAccountInfo*)((char*)self + 0x170));

    if (self->field_f0 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_f0);
        self->field_f0 = nullptr;
        *((unsigned __int64*)((char*)&self->field_f0 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_f0 + 16)) = 0;
    }
    if (self->field_90 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_90);
        self->field_90 = nullptr;
        *((unsigned __int64*)((char*)&self->field_90 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_90 + 16)) = 0;
    }
    if (self->field_48 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_48);
        self->field_48 = nullptr;
        *((unsigned __int64*)((char*)&self->field_48 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_48 + 16)) = 0;
    }
    if (self->field_0 != nullptr)
    {
        ((void(*)(void*))*&DAT_1465a34c0)(self->field_0);
        self->field_0 = nullptr;
        *((unsigned __int64*)((char*)&self->field_0 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_0 + 16)) = 0;
    }
}
}   // namespace f4m_14265f880

// @f4 0x14265f920
// ??4?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14265f930 {
struct CallbackOwnedPointer14265f930 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14265f930* MoveCallbackOwnedPointer_14265f930(CallbackOwnedPointer14265f930* destination, CallbackOwnedPointer14265f930* source)
{
    const CallbackOwnedPointer14265f930::Release sourceRelease = source->release;
    const CallbackOwnedPointer14265f930::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14265f930::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14265f930

// @f4 0x14265f9c0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14265f9d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265f9d0 {
    ~Member_14265f9d0();   // 0x14260c2a0
};

struct Base_14265f9d0 {
    virtual ~Base_14265f9d0();   // 0x14260c030
};

struct HttpRequest_14265f9d0 : public Base_14265f9d0 {
    char unk08[0x215d0];
    Member_14265f9d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265f9d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265f9d0(HttpRequest_14265f9d0* p, unsigned int flags) {
    p->HttpRequest_14265f9d0::~HttpRequest_14265f9d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265f9d0

// @f4 0x14265fac0
// ??_GSessionValidateResult@bnet@@QEAAPEAXI@Z
namespace f4m_14265fad0 {
void bnet_SessionValidateResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265fac0(void* apArg1, int apArg2)
{
    bnet_SessionValidateResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265fad0

// @f4 0x14265fe10
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_14265fe20 {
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
}   // namespace f4m_14265fe20

// @f4 0x14265fe30
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_14265fe40 {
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
}   // namespace f4m_14265fe40

// @f4 0x14265fe50
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14265fe60 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14265fe60

// @f4 0x14265fe60
// ?GetOperationId@?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_14265fe70 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_14265fe70

// @f4 0x14265fe70
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14265fe80 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14265fe80

// @f4 0x14265fe80
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_14265fe90 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14265fe90

// @f4 0x14265fe90
// ?GetStatus@?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_14265fea0 {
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
}   // namespace f4m_14265fea0

// @f4 0x14265fea0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_14265feb0 {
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
}   // namespace f4m_14265feb0

// @f4 0x14265feb0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14265fec0 {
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
}   // namespace f4m_14265fec0

// @f4 0x14265fee0
// ?SetError@?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14265fef0 {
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
}   // namespace f4m_14265fef0

// @f4 0x14265fef0
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14265ff00 {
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
}   // namespace f4m_14265ff00

// @f4 0x142660090
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426600a0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426600a0

// @f4 0x1426600a0
// ?SetStatus@?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426600b0 {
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
}   // namespace f4m_1426600b0

// @f4 0x1426600b0
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@
namespace f4m_1426600c0 {
struct Object_1426600c0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1426600c0* object)
{
    return object->value;
}
}   // namespace f4m_1426600c0

// @f4 0x1426600c0
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426600d0 {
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
}   // namespace f4m_1426600d0

// @f4 0x142660100
// ?reset@?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_142660110 {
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
}   // namespace f4m_142660110
