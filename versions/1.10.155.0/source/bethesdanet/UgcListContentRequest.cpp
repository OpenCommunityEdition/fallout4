#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>

// @f4 0x14262e3b0
// ??$SetData@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$Std
namespace f4m_14262e3c0 {
struct ExchangeState
{
    unsigned char pad00[0x10];
    uint8_t flag10;
    unsigned char pad11[0x07];
    void* value18;
    void* value20;
};

struct ExchangeOther
{
    void* value00;
    void* deleter08;
};

// src: reasoned name (no PDB entry for 0x1426dbf10)
void bnet_Callback_SetData(ExchangeState* state, ExchangeOther* other)
{
    state->flag10 = 1;

    void* temp20;
    temp20 = (&other->deleter08)[0];
    void* __restrict old20 = (&state->value20)[0];
    (&state->value20)[0] = temp20;
    (&other->deleter08)[0] = old20;

    void* __restrict old18;
    old18 = (&state->value18)[0];
    auto t1 = other->value00;
    (&state->value18)[0] = (t1);
    void* deleter;
    deleter = (&other->deleter08)[0];
    (&other->value00)[0] = old18;

    if (deleter)
        reinterpret_cast<void (*)(void*)>(deleter)(old18);

    other->value00 = nullptr;
}
}   // namespace f4m_14262e3c0

// @f4 0x14262e400
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V
namespace f4m_14262e410 {
namespace bnet {

class BaseTarget_14262e410 {};
class DerivedSource_14262e410 : public BaseTarget_14262e410 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262e410> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14262e410>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262e410*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262e410> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262e410>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262e410>(static_cast<bnet::BaseTarget_14262e410*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262e410

// @f4 0x14262e430
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFact
namespace f4m_14262e440 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_14262e440

// @f4 0x14262e460
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@
namespace f4m_14262e470 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14262e470;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14262e470* self, size_t cap);
void std_vector_push_back(SmallVec_14262e470* self, const char* const* val);

struct SmallVec_14262e470 {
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

struct CbSlot_14262e470 {
    uint8_t unk00[0x18];
    ~CbSlot_14262e470();
};

struct CbBase_14262e470 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262e470 Clone() const;
};

struct Member215d8_14262e470;
void impl_JsonBuilder_ctor(Member215d8_14262e470* self);
struct Member215d8_14262e470 {
    uint8_t unk00[0x1070];
    Member215d8_14262e470() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14262e470();
};

struct HttpRequestBase_14262e470;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14262e470* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262e470 {
    virtual ~HttpRequestBase_14262e470();
    uint8_t unk08[0x1158];
    SmallVec_14262e470 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262e470(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262e7e0 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcContent;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262e470 {
public:
    Member215d8_14262e470 m_215d8;
    CbSlot_14262e470 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262e470& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262e470& cb, bool a7)
    : HttpRequestBase_14262e470(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262e7e0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14262e470

// @f4 0x14262e560
// ??0UgcListContentRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@
namespace f4m_14262e570 {
struct CbBase_14262e470;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcContent;
typedef _impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > UgcContentList;
typedef UniquePtr<UgcContentList> UgcContentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcContentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14262e470&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options, bool enabled);
    void bnet_BaseHttpRequest_AddLanguage();
};
typedef HttpRequest<Callback<UgcContentResultType,HttpResponseInfo> > UgcListContentRequestBase;
class UgcListContentRequest : public UgcListContentRequestBase {
public:
    UgcListContentRequest(const void* options, const void* service, const void* url, const CbBase_14262e470& callback);
};

// src: RTTI for bnet::UgcListContentRequest and the bound HTTP base constructor.
UgcListContentRequest::UgcListContentRequest(const void* options, const void* service, const void* url, const CbBase_14262e470& callback)
    : UgcListContentRequestBase(6, service, url, 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options, true);
    bnet_BaseHttpRequest_AddLanguage();
}
}
}   // namespace f4m_14262e570

// @f4 0x14262e5f0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14262e600 {
struct Member_14262e600 {
    ~Member_14262e600();   // 0x14260c2a0
};

struct Base_14262e600 {
    virtual ~Base_14262e600();   // 0x14260c030
};

struct HttpRequest_14262e600 : public Base_14262e600 {
    char unk08[0x215d0];
    Member_14262e600 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262e600();
};

// src: PDB 1.10.155
HttpRequest_14262e600::~HttpRequest_14262e600() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262e600

// @f4 0x14262e650
// ??1UgcListContentRequest@bnet@@UEAA@XZ
namespace f4m_14262e660 {
struct Member_14262e660 {
    ~Member_14262e660();   // 0x14260c2a0
};

struct Base_14262e660 {
    virtual ~Base_14262e660();   // 0x14260c030
};

struct HttpRequest_14262e660 : public Base_14262e660 {
    char unk08[0x215d0];
    Member_14262e660 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262e660();
};

// src: PDB 1.10.155
HttpRequest_14262e660::~HttpRequest_14262e660() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262e660

// @f4 0x14262e6d0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14262e6e0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262e6e0 {
    ~Member_14262e6e0();   // 0x14260c2a0
};

struct Base_14262e6e0 {
    virtual ~Base_14262e6e0();   // 0x14260c030
};

struct HttpRequest_14262e6e0 : public Base_14262e6e0 {
    char unk08[0x215d0];
    Member_14262e6e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262e6e0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262e6e0(HttpRequest_14262e6e0* p, unsigned int flags) {
    p->HttpRequest_14262e6e0::~HttpRequest_14262e6e0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262e6e0

// @f4 0x14262e750
// ??_GUgcListContentRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14262e760 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262e760 {
    ~Member_14262e760();   // 0x14260c2a0
};

struct Base_14262e760 {
    virtual ~Base_14262e760();   // 0x14260c030
};

struct HttpRequest_14262e760 : public Base_14262e760 {
    char unk08[0x215d0];
    Member_14262e760 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262e760() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262e760(HttpRequest_14262e760* p, unsigned int flags) {
    p->HttpRequest_14262e760::~HttpRequest_14262e760();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262e760

// @f4 0x14262eab0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA
namespace f4m_14262eac0 {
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
}   // namespace f4m_14262eac0

// @f4 0x14262ead0
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_14262eae0 {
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
}   // namespace f4m_14262eae0

// @f4 0x14262eaf0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262eb00 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262eb00

// @f4 0x14262eb00
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KX
namespace f4m_14262eb10 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262eb10

// @f4 0x14262eb10
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4
namespace f4m_14262eb20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14262eb20

// @f4 0x14262eb20
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet
namespace f4m_14262eb30 {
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
}   // namespace f4m_14262eb30

// @f4 0x14262eb30
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAA
namespace f4m_14262eb40 {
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
}   // namespace f4m_14262eb40

// @f4 0x14262eb60
// ?SetError@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14262eb70 {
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
}   // namespace f4m_14262eb70

// @f4 0x14262eb70
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$Uniq
namespace f4m_14262eb80 {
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
}   // namespace f4m_14262eb80

// @f4 0x14262ed10
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4B
namespace f4m_14262ed20 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262ed20

// @f4 0x14262ed20
// ?SetStatus@?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14262ed30 {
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
}   // namespace f4m_14262ed30

// @f4 0x14262ed30
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V
namespace f4m_14262ed40 {
__int64 bnet_UniquePtr_get(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14262ed40
