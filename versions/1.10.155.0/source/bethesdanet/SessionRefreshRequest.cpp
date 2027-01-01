#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9a10
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@KA?AV?$UniquePtr@VBase
namespace f4m_1426b9a20 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    return bnet::UniquePtr<bnet::BaseCallback>(bnet::UniquePtr<bnet::BaseCallback>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1426b9a20

// @f4 0x1426b9a40
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Callback@VSessi
namespace f4m_1426b9a50 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_1426b9a50

// @f4 0x1426b9a70
// ??0SessionRefreshRequest@bnet@@QEAA@PEBDAEBVGlobalInfo@1@0W4Platform@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426b9a80 {
struct GlobalInfo;

struct JsonBuilder
{
    char m_json[4096];
    char m_editionStack[24];
};

struct _FUN_1426d9f70
{
    const void* const* vftable;
    char gap_08[0x215d0];

    ~_FUN_1426d9f70();
    _FUN_1426d9f70(GlobalInfo* info, const char* url, void* callback);
};

struct SessionRefreshRequest : _FUN_1426d9f70
{
    JsonBuilder m_builder;

    SessionRefreshRequest(char* token, GlobalInfo& info, char* clientId, void* unused, void* callback);
};

extern const void* const DAT_14306efb8[];
extern const char DAT_14306edf8[];
extern const char DAT_14305d108[];
extern const char DAT_14306a8f8[];

void impl_JsonBuilder_ObjectBegin(JsonBuilder* builder);
void impl_JsonBuilder_AddKeyValue(JsonBuilder* builder, const char* key, const char* value);
void impl_JsonBuilder_ObjectEnd(JsonBuilder* builder);

// src: RTTI
SessionRefreshRequest::SessionRefreshRequest(char* token, GlobalInfo& info, char* clientId, void* unused, void* callback)
    : _FUN_1426d9f70(&info, DAT_14306edf8, callback)
{
    vftable = DAT_14306efb8;
    impl_JsonBuilder_ObjectBegin(&m_builder);
    impl_JsonBuilder_AddKeyValue(&m_builder, DAT_14305d108, token);

    if (clientId != 0 && *clientId != 0)
        impl_JsonBuilder_AddKeyValue(&m_builder, DAT_14306a8f8, clientId);

    impl_JsonBuilder_ObjectEnd(&m_builder);
}
}   // namespace f4m_1426b9a80

// @f4 0x1426b9b30
// ??1?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426b9b40 {
struct Member_1426b9b40 {
    ~Member_1426b9b40();   // 0x14260c2a0
};

struct Base_1426b9b40 {
    virtual ~Base_1426b9b40();   // 0x14260c030
};

struct HttpRequest_1426b9b40 : public Base_1426b9b40 {
    char unk08[0x215d0];
    Member_1426b9b40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9b40();
};

// src: PDB 1.10.155
HttpRequest_1426b9b40::~HttpRequest_1426b9b40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9b40

// @f4 0x1426b9b90
// ??1SessionRefreshRequest@bnet@@UEAA@XZ
namespace f4m_1426b9ba0 {
struct Member_1426b9ba0 {
    ~Member_1426b9ba0();   // 0x14260c2a0
};

struct Base_1426b9ba0 {
    virtual ~Base_1426b9ba0();   // 0x14260c030
};

struct HttpRequest_1426b9ba0 : public Base_1426b9ba0 {
    char unk08[0x215d0];
    Member_1426b9ba0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9ba0();
};

// src: PDB 1.10.155
HttpRequest_1426b9ba0::~HttpRequest_1426b9ba0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9ba0

// @f4 0x1426b9bf0
// ??1SessionTokenRequest@bnet@@UEAA@XZ
namespace f4m_1426b9c00 {
struct Member_1426b9c00 {
    ~Member_1426b9c00();   // 0x14260c2a0
};

struct Base_1426b9c00 {
    virtual ~Base_1426b9c00();   // 0x14260c030
};

struct HttpRequest_1426b9c00 : public Base_1426b9c00 {
    char unk08[0x215d0];
    Member_1426b9c00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9c00();
};

// src: PDB 1.10.155
HttpRequest_1426b9c00::~HttpRequest_1426b9c00() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426b9c00

// @f4 0x1426b9c70
// ??_G?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426b9c80 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426b9c80 {
    ~Member_1426b9c80();   // 0x14260c2a0
};

struct Base_1426b9c80 {
    virtual ~Base_1426b9c80();   // 0x14260c030
};

struct HttpRequest_1426b9c80 : public Base_1426b9c80 {
    char unk08[0x215d0];
    Member_1426b9c80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9c80() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9c80(HttpRequest_1426b9c80* p, unsigned int flags) {
    p->HttpRequest_1426b9c80::~HttpRequest_1426b9c80();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426b9c80

// @f4 0x1426b9cf0
// ??_GSessionRefreshRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426b9d00 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426b9d00 {
    ~Member_1426b9d00();   // 0x14260c2a0
};

struct Base_1426b9d00 {
    virtual ~Base_1426b9d00();   // 0x14260c030
};

struct HttpRequest_1426b9d00 : public Base_1426b9d00 {
    char unk08[0x215d0];
    Member_1426b9d00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9d00() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9d00(HttpRequest_1426b9d00* p, unsigned int flags) {
    p->HttpRequest_1426b9d00::~HttpRequest_1426b9d00();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426b9d00

// @f4 0x1426b9d70
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426b9d80 {
struct Inner_1426916c0 {
    char pad00[0xc70];
    char member[1];  // C70
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object_1426916c0* object);

// The member at +0xc70 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace f4m_1426b9d80

// @f4 0x1426b9d90
// ?GetBody@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426b9da0 {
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
}   // namespace f4m_1426b9da0

// @f4 0x1426b9db0
// ?GetBodySize@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426b9dc0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426b9dc0

// @f4 0x1426b9dc0
// ?GetOperationId@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426b9dd0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426b9dd0

// @f4 0x1426b9dd0
// ?GetSetupError@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426b9de0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426b9de0

// @f4 0x1426b9de0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426b9df0 {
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
}   // namespace f4m_1426b9df0

// @f4 0x1426b9df0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426b9e00 {
extern "C" {
    extern void detail_FixedString_Append(void* rcx);
}

struct FUN_1426b9e00_Object
{
    uint8_t unk00[0x22648];
    void* ptr;
};

struct FUN_1426b9e00_Inner
{
    uint8_t unk00[0xc68];
    uint64_t unk0c68;
};

extern "C" void bnet_HttpRequest_SetAdditionalInfo(FUN_1426b9e00_Object* self)
{
    FUN_1426b9e00_Inner* inner = (FUN_1426b9e00_Inner*)self->ptr;
    if (inner->unk0c68 == 0)
    {
        FUN_1426b9e00_Inner* arg_rcx = (FUN_1426b9e00_Inner*)((uint8_t*)inner + 0xc60);
        uint64_t* field_0x08 = (uint64_t*)((uint8_t*)arg_rcx + 0x8);
        *field_0x08 = 0;
        arg_rcx->unk00[0x10] = 0;
        detail_FixedString_Append(arg_rcx);
    }
}
}   // namespace f4m_1426b9e00

// @f4 0x1426b9e20
// ?SetError@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426b9e30 {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void bnet_Callback_SetError(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426b9e30

// @f4 0x1426b9e30
// ?SetError@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426b9e40 {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
template <class R, class A> class Callback;

struct Session_1426b9e40 {
    char pad[0xa40];
    uint64_t value;
};

void impl_UniquePtrFactory_StaticCast(void* a, Session_1426b9e40** b, uint64_t c, uint64_t d, int e);

template <class T>
class HttpRequest {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void* bnet_HttpRequest_SetError(void* a, uint64_t b, uint64_t c);

    char pad08[0x22640];
    Session_1426b9e40* session;     // 0x22648
};

template <class T>
void* HttpRequest<T>::bnet_HttpRequest_SetError(void* a, uint64_t b, uint64_t c)
{
    session->value = b;
    impl_UniquePtrFactory_StaticCast(a, &session, b, c, 0);
    return a;
}

template class HttpRequest<Callback<SessionAuthResult, HttpResponseInfo> >;

}
}   // namespace f4m_1426b9e40
