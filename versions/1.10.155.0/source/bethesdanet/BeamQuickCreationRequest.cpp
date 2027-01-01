#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c1990
// ??$SetData@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VBeamUserData@bnet@@@1@@Z
namespace f4m_1426c19a0 {
struct MovePair_1426c19a0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426c19a0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426c19a0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426c19a0 pair;

    void bnet_Callback_SetData(MovePair_1426c19a0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426c19a0::bnet_Callback_SetData(MovePair_1426c19a0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426c19a0

// @f4 0x1426c19e0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@
namespace f4m_1426c19f0 {
// src: PDB 1.10.155
namespace bnet {
class BaseCallback {};
class BeamUserData;
class HttpResponseInfo;
template <class Data, class Info>
class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    T* ptr;
    void (*deleter)(T*);

    UniquePtr(T* value, void (*destroy)(T*)) : ptr(value), deleter(destroy) {}

    UniquePtr(UniquePtr&& other) : ptr(other.ptr), deleter(other.deleter) {
        other.ptr = nullptr;
    }

    ~UniquePtr();

protected:
    template <class Base, class Derived>
    static UniquePtr<Base> StaticCast(UniquePtr<Derived>&& src, void (*destroy)(Base*));
};

typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamCallback;
template <>
UniquePtr<BeamCallback>::~UniquePtr() {
    if (ptr)
        deleter(ptr);
}

// src: PDB 1.10.155
template <>
template <>
UniquePtr<BaseCallback> UniquePtr<BeamCallback>::StaticCast<BaseCallback, BeamCallback>(
    UniquePtr<BeamCallback>&& src, void (*destroy)(BaseCallback*)) {
    UniquePtr<BeamCallback> owner(static_cast<UniquePtr<BeamCallback>&&>(src));
    BaseCallback* callback = owner.ptr;
    owner.ptr = nullptr;
    return UniquePtr<BaseCallback>(callback, destroy);
}
}
}   // namespace f4m_1426c19f0

// @f4 0x1426c1a10
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$
namespace f4m_1426c1a20 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_1426c1a20

// @f4 0x1426c1a40
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VBeamUserData
namespace f4m_1426c1a50 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426c1a50;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426c1a50* self, size_t cap);
void std_vector_push_back(SmallVec_1426c1a50* self, const char* const* val);

struct SmallVec_1426c1a50 {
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

struct CbSlot_1426c1a50 {
    uint8_t unk00[0x18];
    ~CbSlot_1426c1a50();
};

struct CbBase_1426c1a50 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426c1a50 Clone() const;
};

struct Member215d8_1426c1a50;
void impl_JsonBuilder_ctor(Member215d8_1426c1a50* self);
struct Member215d8_1426c1a50 {
    uint8_t unk00[0x1070];
    Member215d8_1426c1a50() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426c1a50();
};

struct HttpRequestBase_1426c1a50;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426c1a50* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426c1a50 {
    virtual ~HttpRequestBase_1426c1a50();
    uint8_t unk08[0x1158];
    SmallVec_1426c1a50 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426c1a50(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426c1fd0 { void AddUserAgentHeader(const void* globalInfo); };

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
class BeamUserData;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426c1a50 {
public:
    Member215d8_1426c1a50 m_215d8;
    CbSlot_1426c1a50 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c1a50& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamUserData>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c1a50& cb, bool a7)
    : HttpRequestBase_1426c1a50(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c1fd0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426c1a50

// @f4 0x1426c1de0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426c1df0 {
struct Member_1426c1df0 {
    ~Member_1426c1df0();   // 0x14260c2a0
};

struct Base_1426c1df0 {
    virtual ~Base_1426c1df0();   // 0x14260c030
};

struct HttpRequest_1426c1df0 : public Base_1426c1df0 {
    char unk08[0x215d0];
    Member_1426c1df0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c1df0();
};

// src: PDB 1.10.155
HttpRequest_1426c1df0::~HttpRequest_1426c1df0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c1df0

// @f4 0x1426c1e40
// ??1BeamQuickCreationRequest@bnet@@UEAA@XZ
namespace f4m_1426c1e50 {
struct Member_1426c1e50 {
    ~Member_1426c1e50();   // 0x14260c2a0
};

struct Base_1426c1e50 {
    virtual ~Base_1426c1e50();   // 0x14260c030
};

struct HttpRequest_1426c1e50 : public Base_1426c1e50 {
    char unk08[0x215d0];
    Member_1426c1e50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c1e50();
};

// src: PDB 1.10.155
HttpRequest_1426c1e50::~HttpRequest_1426c1e50() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c1e50

// @f4 0x1426c1ec0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426c1ed0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c1ed0 {
    ~Member_1426c1ed0();   // 0x14260c2a0
};

struct Base_1426c1ed0 {
    virtual ~Base_1426c1ed0();   // 0x14260c030
};

struct HttpRequest_1426c1ed0 : public Base_1426c1ed0 {
    char unk08[0x215d0];
    Member_1426c1ed0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c1ed0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c1ed0(HttpRequest_1426c1ed0* p, unsigned int flags) {
    p->HttpRequest_1426c1ed0::~HttpRequest_1426c1ed0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c1ed0

// @f4 0x1426c1f40
// ??_GBeamQuickCreationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c1f50 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c1f50 {
    ~Member_1426c1f50();   // 0x14260c2a0
};

struct Base_1426c1f50 {
    virtual ~Base_1426c1f50();   // 0x14260c030
};

struct HttpRequest_1426c1f50 : public Base_1426c1f50 {
    char unk08[0x215d0];
    Member_1426c1f50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c1f50() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c1f50(HttpRequest_1426c1f50* p, unsigned int flags) {
    p->HttpRequest_1426c1f50::~HttpRequest_1426c1f50();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c1f50

// @f4 0x1426c2240
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c2250 {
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
}   // namespace f4m_1426c2250

// @f4 0x1426c2260
// ?GetAdditionalInfo@BeamQuickCreationRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c2270 {
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x258];
    unsigned char m248;
};

extern char DAT_143070480[];
extern char DAT_14305c3a0[];
extern char DAT_143059ea8[];

const char* bnet_BaseHttpRequest_GetAdditionalInfo(AddFingerprintRequest*, int, void*);

const char* bnet_BeamQuickCreationRequest_GetAdditionalInfo(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return DAT_143059ea8;
    case 0x191:
        return DAT_14305c3a0;
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return DAT_143070480;
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426c2270

// @f4 0x1426c22b0
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426c22c0 {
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
}   // namespace f4m_1426c22c0

// @f4 0x1426c22d0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c22e0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c22e0

// @f4 0x1426c22e0
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c22f0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c22f0

// @f4 0x1426c22f0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426c2300 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c2300

// @f4 0x1426c2300
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426c2310 {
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
}   // namespace f4m_1426c2310

// @f4 0x1426c2310
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426c2320 {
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
}   // namespace f4m_1426c2320

// @f4 0x1426c2340
// ?SetError@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426c2350 {
// Stand-in for the object holding the pointer at +0x28.
struct SlotTarget28 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* ptr28;    // +0x28
};

void bnet_Callback_SetError(SlotTarget28* self, void* value)
{
    self->ptr28 = value;
}
}   // namespace f4m_1426c2350

// @f4 0x1426c2350
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426c2360 {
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
}   // namespace f4m_1426c2360

// @f4 0x1426c24f0
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426c2500 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426c2500

// @f4 0x1426c2500
// ?SetStatus@?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426c2510 {
void* __cdecl bnet_HttpResponseInfo_op_assign(void* destination, const void* source);

struct RequestPayloadHolder {
    __int64 unk0;
    __int64 unk8;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 payload;
};

// src: reasoned forwarder to the payload copy at 0x1425fc200
void* __cdecl ForwardRequestPayload(RequestPayloadHolder* holder, const void* source)
{
    return bnet_HttpResponseInfo_op_assign(&holder->payload, source);
}
}   // namespace f4m_1426c2510

// @f4 0x1426c2510
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@2@XZ
namespace f4m_1426c2520 {
struct Object_1426c2520
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1426c2520* object)
{
    return object->value;
}
}   // namespace f4m_1426c2520
