#include "f4_common.h"
#include <string.h>
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142684bc0
// ??$Create@VBalance@Wallet@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@2@PEAVBalance@Wallet@VCCS@2@@Z
namespace f4m_142684bd0 {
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
}   // namespace f4m_142684bd0

// @f4 0x142684c00
// ??$Delete@VBalance@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVBalance@Wallet@VCCS@2@@Z
namespace f4m_142684c10 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142684c10 {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};

// Frees the object's block (through the function at 0x1465a34c0), then the object.
void impl_Memory_Delete(Object_142684c10* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142684c10

// @f4 0x142684c40
// ??$Deleter@VBalance@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVBalance@Wallet@VCCS@2@@Z
namespace f4m_142684c50 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142684c50 {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};

// Frees the object's block (through the function at 0x1465a34c0), then the object.
void impl_Memory_Deleter(Object_142684c50* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142684c50

// @f4 0x142684c80
// ??$New@VBalance@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAPEAVBalance@Wallet@VCCS@2@XZ
namespace f4m_142684c90 {
// src: PC_PDB_2019 0x142684c90 (declaration types; members are read and written at byte offsets)

extern uint8_t* impl_Memory_s_allocator;

uint64_t impl_Memory_New()
{
    uint64_t r0;
    r0 = ((uint64_t (*)(uint32_t))impl_Memory_s_allocator)(0x80);
    if (r0) {
        *(uint64_t*)((uint8_t*)r0 + 0x8) = 0;
        ((uint64_t*)((uint8_t*)r0 + 0x10))[0] = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x20) = 0;
        ((uint8_t*)((uint8_t*)r0 + 0x28))[0] = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x10) = *(uint64_t*)((uint8_t*)r0 + 0x8);
        *(uint32_t*)((uint8_t*)r0 + 0x78) = 0;
    } else {
        r0 = 0;
    }
    return r0;
}
}   // namespace f4m_142684c90

// @f4 0x142684ce0
// ??$SetData@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@1@@Z
namespace f4m_142684cf0 {
// A callback: the object it is called with and the function to call.  src: reasoned name
struct Callback {
    void* object;              // 0x00
    void (*fn)(void*);         // 0x08
};

// Holds one callback together with the flag that marks it as handed over.
// src: reasoned name
struct Owner {
    unsigned char unknown00[0x10];  // 0x00
    bool active;                    // 0x10
    unsigned char unknown11[7];     // 0x11
    Callback callback;              // 0x18
};

// Swaps the owner's callback with the target's, then calls the callback the owner
// held and clears the target's object.  src: reasoned name
void HandOverCallback(Owner* self, Callback* target)
{
    self->active = true;
    Callback& cb = self->callback;
    void (*fn)(void*) = target->fn;
    void (*mine)(void*) = cb.fn;
    cb.fn = fn;
    target->fn = mine;
    void* theirs = target->object;
    void* ours = cb.object;
    cb.object = theirs;
    target->object = ours;
    if (target->fn)
        target->fn(target->object);
    target->object = 0;
}
}   // namespace f4m_142684cf0

// @f4 0x142684d30
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpRespons
namespace f4m_142684d40 {
namespace bnet {

class BaseTarget_142684d40 {};
class DerivedSource_142684d40 : public BaseTarget_142684d40 {};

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
bnet::UniquePtr<bnet::BaseTarget_142684d40> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142684d40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142684d40*))
{
    bnet::UniquePtr<bnet::DerivedSource_142684d40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142684d40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142684d40>(static_cast<bnet::BaseTarget_142684d40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142684d40

// @f4 0x142684d60
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Unique
namespace f4m_142684d70 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142684d70

// @f4 0x142684da0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VBalan
namespace f4m_142684db0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142625850;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142625850* self, size_t cap);
void std_vector_push_back(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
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

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void impl_JsonBuilder_ctor(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142685350 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_142684db0 {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; }; };
extern const void* DAT_143067e28;
struct VtStore_142684db0 { VtStore_142684db0(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase_142625850, public VtStore_142684db0 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::Balance>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , VtStore_142684db0(this, &DAT_143067e28)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142685350*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142684db0

// @f4 0x1426850e0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426850f0 {
struct Member_1426850f0 {
    ~Member_1426850f0();   // 0x14260c2a0
};

struct Base_1426850f0 {
    virtual ~Base_1426850f0();   // 0x14260c030
};

struct HttpRequest_1426850f0 : public Base_1426850f0 {
    char unk08[0x215d0];
    Member_1426850f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426850f0();
};

// src: PDB 1.10.155
HttpRequest_1426850f0::~HttpRequest_1426850f0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426850f0

// @f4 0x142685140
// ??1Balance@Wallet@VCCS@bnet@@QEAA@XZ
namespace f4m_142685150 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void Wallet_Balance_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142685150

// @f4 0x142685170
// ??1BalanceRequest@Wallet@VCCS@bnet@@UEAA@XZ
namespace f4m_142685180 {
struct Member_142685180 {
    ~Member_142685180();   // 0x14260c2a0
};

struct Base_142685180 {
    virtual ~Base_142685180();   // 0x14260c030
};

struct HttpRequest_142685180 : public Base_142685180 {
    char unk08[0x215d0];
    Member_142685180 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142685180();
};

// src: PDB 1.10.155
HttpRequest_142685180::~HttpRequest_142685180() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142685180

// @f4 0x1426851f0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142685200 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142685200 {
    ~Member_142685200();   // 0x14260c2a0
};

struct Base_142685200 {
    virtual ~Base_142685200();   // 0x14260c030
};

struct HttpRequest_142685200 : public Base_142685200 {
    char unk08[0x215d0];
    Member_142685200 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142685200() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142685200(HttpRequest_142685200* p, unsigned int flags) {
    p->HttpRequest_142685200::~HttpRequest_142685200();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142685200

// @f4 0x142685270
// ??_GBalance@Wallet@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_142685280 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142685280 {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};
void op_delete(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object_142685280* FUN_142685270(Object_142685280* object, uint32_t flags)
{
    if (object->first) {
        DAT_1465a34c0(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_142685280

// @f4 0x1426852c0
// ??_GBalanceRequest@Wallet@VCCS@bnet@@UEAAPEAXI@Z
namespace f4m_1426852d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426852d0 {
    ~Member_1426852d0();   // 0x14260c2a0
};

struct Base_1426852d0 {
    virtual ~Base_1426852d0();   // 0x14260c030
};

struct HttpRequest_1426852d0 : public Base_1426852d0 {
    char unk08[0x215d0];
    Member_1426852d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426852d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426852d0(HttpRequest_1426852d0* p, unsigned int flags) {
    p->HttpRequest_1426852d0::~HttpRequest_1426852d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426852d0

// @f4 0x142685620
// ?BuildUrl@?A0x2a33fa64@Wallet@VCCS@bnet@@YA?AVUrl@4@PEBD@Z
namespace f4m_142685630 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685630
Url BuildUrl(const char* currencyExternalId)
{
    Url url("/wallet/balance");
    bnet_Url_AppendQuery(&url, "currency_external_id", currencyExternalId);
    return url;
}
}
}
}
}
}   // namespace f4m_142685630

// @f4 0x142685760
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142685770 {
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
}   // namespace f4m_142685770

// @f4 0x142685780
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142685790 {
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
}   // namespace f4m_142685790

// @f4 0x1426857a0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426857b0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426857b0

// @f4 0x1426857b0
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426857c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426857c0

// @f4 0x1426857c0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426857d0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426857d0

// @f4 0x1426857d0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426857e0 {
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
}   // namespace f4m_1426857e0

// @f4 0x1426857e0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426857f0 {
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
}   // namespace f4m_1426857f0

// @f4 0x142685810
// ?SetError@?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_142685820 {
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
}   // namespace f4m_142685820

// @f4 0x142685820
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_142685830 {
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
}   // namespace f4m_142685830

// @f4 0x1426859c0
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426859d0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426859d0

// @f4 0x1426859d0
// ?SetStatus@?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426859e0 {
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
}   // namespace f4m_1426859e0

// @f4 0x1426859e0
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@X
namespace f4m_1426859f0 {
struct Object_1426859f0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1426859f0* object)
{
    return object->value;
}
}   // namespace f4m_1426859f0
