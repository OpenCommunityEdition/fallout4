#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c2ee0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@b
namespace f4m_1426c2ef0 {
namespace bnet {

class BaseTarget_1426c2ef0 {};
class DerivedSource_1426c2ef0 : public BaseTarget_1426c2ef0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426c2ef0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426c2ef0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426c2ef0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426c2ef0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426c2ef0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426c2ef0>(static_cast<bnet::BaseTarget_1426c2ef0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426c2ef0

// @f4 0x1426c2f10
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V
namespace f4m_1426c2f20 {
struct Request1426c2f20;
// The completion callback.
void impl_Memory_Deleter(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426c2f20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426c2f20 {
    Request1426c2f20* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter as its callback.
Request1426c2f20* Request1426c2f20::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter, context, 0);
    return this;
}
}   // namespace f4m_1426c2f20

// @f4 0x1426c3090
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426c30a0 {
struct Member_1426c30a0 {
    ~Member_1426c30a0();   // 0x14260c2a0
};

struct Base_1426c30a0 {
    virtual ~Base_1426c30a0();   // 0x14260c030
};

struct HttpRequest_1426c30a0 : public Base_1426c30a0 {
    char unk08[0x215d0];
    Member_1426c30a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c30a0();
};

// src: PDB 1.10.155
HttpRequest_1426c30a0::~HttpRequest_1426c30a0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c30a0

// @f4 0x1426c30f0
// ??1BeamAuthenticationRequest@bnet@@UEAA@XZ
namespace f4m_1426c3100 {
struct Member_1426c3100 {
    ~Member_1426c3100();   // 0x14260c2a0
};

struct Base_1426c3100 {
    virtual ~Base_1426c3100();   // 0x14260c030
};

struct HttpRequest_1426c3100 : public Base_1426c3100 {
    char unk08[0x215d0];
    Member_1426c3100 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3100();
};

// src: PDB 1.10.155
HttpRequest_1426c3100::~HttpRequest_1426c3100() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3100

// @f4 0x1426c3150
// ??1BeamUserCredentialsAuthenticationRequest@bnet@@UEAA@XZ
namespace f4m_1426c3160 {
struct Member_1426c3160 {
    ~Member_1426c3160();   // 0x14260c2a0
};

struct Base_1426c3160 {
    virtual ~Base_1426c3160();   // 0x14260c030
};

struct HttpRequest_1426c3160 : public Base_1426c3160 {
    char unk08[0x215d0];
    Member_1426c3160 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3160();
};

// src: PDB 1.10.155
HttpRequest_1426c3160::~HttpRequest_1426c3160() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3160

// @f4 0x1426c31d0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426c31e0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c31e0 {
    ~Member_1426c31e0();   // 0x14260c2a0
};

struct Base_1426c31e0 {
    virtual ~Base_1426c31e0();   // 0x14260c030
};

struct HttpRequest_1426c31e0 : public Base_1426c31e0 {
    char unk08[0x215d0];
    Member_1426c31e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c31e0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c31e0(HttpRequest_1426c31e0* p, unsigned int flags) {
    p->HttpRequest_1426c31e0::~HttpRequest_1426c31e0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c31e0

// @f4 0x1426c3250
// ??_GBeamUserCredentialsAuthenticationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c3260 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c3260 {
    ~Member_1426c3260();   // 0x14260c2a0
};

struct Base_1426c3260 {
    virtual ~Base_1426c3260();   // 0x14260c030
};

struct HttpRequest_1426c3260 : public Base_1426c3260 {
    char unk08[0x215d0];
    Member_1426c3260 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3260() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c3260(HttpRequest_1426c3260* p, unsigned int flags) {
    p->HttpRequest_1426c3260::~HttpRequest_1426c3260();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c3260

// @f4 0x1426c32d0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c32e0 {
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
}   // namespace f4m_1426c32e0

// @f4 0x1426c32f0
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426c3300 {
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
}   // namespace f4m_1426c3300

// @f4 0x1426c3310
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c3320 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c3320

// @f4 0x1426c3320
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c3330 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c3330

// @f4 0x1426c3330
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426c3340 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c3340

// @f4 0x1426c3340
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426c3350 {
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
}   // namespace f4m_1426c3350

// @f4 0x1426c3350
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426c3360 {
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
}   // namespace f4m_1426c3360

// @f4 0x1426c3380
// ?SetError@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426c3390 {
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
}   // namespace f4m_1426c3390

// @f4 0x1426c3390
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426c33a0 {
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
}   // namespace f4m_1426c33a0
