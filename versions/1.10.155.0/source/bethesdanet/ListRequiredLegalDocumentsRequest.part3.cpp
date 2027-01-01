#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x1426bb610
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServe
namespace f4m_1426bb620 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426bb620;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426bb620* self, size_t cap);
void std_vector_push_back(SmallVec_1426bb620* self, const char* const* val);

struct SmallVec_1426bb620 {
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

struct CbSlot_1426bb620 {
    uint8_t unk00[0x18];
    ~CbSlot_1426bb620();
};

struct CbBase_1426bb620 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426bb620 Clone() const;
};

struct Member215d8_1426bb620;
void impl_JsonBuilder_ctor(Member215d8_1426bb620* self);
struct Member215d8_1426bb620 {
    uint8_t unk00[0x1070];
    Member215d8_1426bb620() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426bb620();
};

struct HttpRequestBase_1426bb620;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426bb620* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426bb620 {
    virtual ~HttpRequestBase_1426bb620();
    uint8_t unk08[0x1158];
    SmallVec_1426bb620 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426bb620(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426bbfe0 { void AddUserAgentHeader(const void* globalInfo); };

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
class LegalDocument;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426bb620 {
public:
    Member215d8_1426bb620 m_215d8;
    CbSlot_1426bb620 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426bb620& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426bb620& cb, bool a7)
    : HttpRequestBase_1426bb620(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426bbfe0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426bb620

// @f4 0x1426bbe10
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426bbe20 {
struct Member_1426bbe20 {
    ~Member_1426bbe20();   // 0x14260c2a0
};

struct Base_1426bbe20 {
    virtual ~Base_1426bbe20();   // 0x14260c030
};

struct HttpRequest_1426bbe20 : public Base_1426bbe20 {
    char unk08[0x215d0];
    Member_1426bbe20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426bbe20();
};

// src: PDB 1.10.155
HttpRequest_1426bbe20::~HttpRequest_1426bbe20() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426bbe20

// @f4 0x1426bbe70
// ??1ListRequiredLegalDocumentsRequest@bnet@@UEAA@XZ
namespace f4m_1426bbe80 {
struct Member_1426bbe80 {
    ~Member_1426bbe80();   // 0x14260c2a0
};

struct Base_1426bbe80 {
    virtual ~Base_1426bbe80();   // 0x14260c030
};

struct HttpRequest_1426bbe80 : public Base_1426bbe80 {
    char unk08[0x215d0];
    Member_1426bbe80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426bbe80();
};

// src: PDB 1.10.155
HttpRequest_1426bbe80::~HttpRequest_1426bbe80() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426bbe80

// @f4 0x1426bbed0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426bbee0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426bbee0 {
    ~Member_1426bbee0();   // 0x14260c2a0
};

struct Base_1426bbee0 {
    virtual ~Base_1426bbee0();   // 0x14260c030
};

struct HttpRequest_1426bbee0 : public Base_1426bbee0 {
    char unk08[0x215d0];
    Member_1426bbee0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426bbee0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426bbee0(HttpRequest_1426bbee0* p, unsigned int flags) {
    p->HttpRequest_1426bbee0::~HttpRequest_1426bbee0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426bbee0

// @f4 0x1426bbf50
// ??_GListRequiredLegalDocumentsRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426bbf60 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426bbf60 {
    ~Member_1426bbf60();   // 0x14260c2a0
};

struct Base_1426bbf60 {
    virtual ~Base_1426bbf60();   // 0x14260c030
};

struct HttpRequest_1426bbf60 : public Base_1426bbf60 {
    char unk08[0x215d0];
    Member_1426bbf60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426bbf60() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426bbf60(HttpRequest_1426bbf60* p, unsigned int flags) {
    p->HttpRequest_1426bbf60::~HttpRequest_1426bbf60();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426bbf60

// @f4 0x1426bc310
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@
namespace f4m_1426bc320 {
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
}   // namespace f4m_1426bc320

// @f4 0x1426bc330
// ?GetAdditionalInfo@ListRequiredLegalDocumentsRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_1426bc340 {
extern const char DAT_1430594c8[];  // "Possible causes:\n    -  Missing request parameters"

// bnet_BaseHttpRequest_GetAdditionalInfo: first slot returns a constant string for the null case
__int64 bnet_BaseHttpRequest_GetAdditionalInfo();

// Member layout of the request object: a pointer at +0x22648 that points to
// the response description block whose string sits 0x258 bytes in.
struct HttpRequestLayout {
    char pad_0[0x22648];        // src: reasoned
    const char* pDescription;   // src: reasoned
};

// bnet_ListRequiredLegalDocumentsRequest_GetAdditionalInfo: real name with provenance tag, takes this (rcx) and a2 (edx)
// src: RTTI
__int64 bnet_ListRequiredLegalDocumentsRequest_GetAdditionalInfo(__int64 this_, int a2) {
    if (a2 == 400) {
        return (__int64)DAT_1430594c8;
    }
    HttpRequestLayout* self = (HttpRequestLayout*)this_;
    const char* pInfo = self->pDescription;
    if (pInfo != nullptr) {
        return (__int64)(pInfo + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace f4m_1426bc340

// @f4 0x1426bc360
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426bc370 {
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
}   // namespace f4m_1426bc370

// @f4 0x1426bc380
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_K
namespace f4m_1426bc390 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426bc390

// @f4 0x1426bc390
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEB
namespace f4m_1426bc3a0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426bc3a0

// @f4 0x1426bc3a0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA
namespace f4m_1426bc3b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426bc3b0

// @f4 0x1426bc3b0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@
namespace f4m_1426bc3c0 {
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
}   // namespace f4m_1426bc3c0

// @f4 0x1426bc3c0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@
namespace f4m_1426bc3d0 {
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
}   // namespace f4m_1426bc3d0

// @f4 0x1426bc3f0
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$
namespace f4m_1426bc400 {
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
}   // namespace f4m_1426bc400

// @f4 0x1426bc420
// ?SetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEA
namespace f4m_1426bc430 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426bc430

// @f4 0x1426bc580
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAA
namespace f4m_1426bc590 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426bc590

// @f4 0x1426bc590
// ?SetStatus@?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@
namespace f4m_1426bc5a0 {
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
}   // namespace f4m_1426bc5a0
