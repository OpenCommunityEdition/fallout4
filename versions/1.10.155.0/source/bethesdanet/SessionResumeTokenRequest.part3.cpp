#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426dd4c0
// ??$SetData@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAX$$QEAV?
namespace f4m_1426dd4d0 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer6dd4d0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}
};

// Takes over the other buffer's heap block.
void std_vector_op_assign(TextBuffer6dd4d0* a_buffer, TextBuffer6dd4d0* a_other);
// Appends a_length bytes of text.
void detail_FixedString_Append(TextBuffer6dd4d0* a_buffer, const char* a_text, unsigned long long a_length);

// An object with a flag at +0x10 and a text buffer at +0x18.
struct TextHolder6dd4d0
{
	void*             unk00;   // 00
	void*             unk08;   // 08
	bool              m_set;   // 10
	TextBuffer6dd4d0  m_text;  // 18

	void bnet_Callback_SetData(TextBuffer6dd4d0* a_other);
};

// Marks the holder set and moves the other buffer's text into its own: a heap block is taken over (with the length),
// inline text is copied; the other buffer is left empty.
void TextHolder6dd4d0::bnet_Callback_SetData(TextBuffer6dd4d0* a_other)
{
	m_set = true;
	TextBuffer6dd4d0& text = m_text;
	text.Clear();
	if (a_other->HeapCapacity()) {
		std_vector_op_assign(&text, a_other);
		text.m_length = a_other->m_length;
	} else {
		detail_FixedString_Append(&text, a_other->m_inline, a_other->m_length);
	}
	a_other->Clear();
}
}   // namespace f4m_1426dd4d0

// @f4 0x1426dd530
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@2@@?$UniquePtr@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAlloc
namespace f4m_1426dd540 {
namespace bnet {

class BaseTarget_1426dd540 {};
class DerivedSource_1426dd540 : public BaseTarget_1426dd540 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426dd540> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426dd540>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426dd540*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426dd540> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426dd540>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426dd540>(static_cast<bnet::BaseTarget_1426dd540*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426dd540

// @f4 0x1426dd560
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@b
namespace f4m_1426dd570 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_1426dd570

// @f4 0x1426dd590
// ??0?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callba
namespace f4m_1426dd5a0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426dd5a0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426dd5a0* self, size_t cap);
void std_vector_push_back(SmallVec_1426dd5a0* self, const char* const* val);

struct SmallVec_1426dd5a0 {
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

struct CbSlot_1426dd5a0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426dd5a0();
};

struct CbBase_1426dd5a0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426dd5a0 Clone() const;
};

struct Member215d8_1426dd5a0;
void impl_JsonBuilder_ctor(Member215d8_1426dd5a0* self);
struct Member215d8_1426dd5a0 {
    uint8_t unk00[0x1070];
    Member215d8_1426dd5a0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426dd5a0();
};

struct HttpRequestBase_1426dd5a0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426dd5a0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426dd5a0 {
    virtual ~HttpRequestBase_1426dd5a0();
    uint8_t unk08[0x1158];
    SmallVec_1426dd5a0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426dd5a0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426dd900 { void AddUserAgentHeader(const void* globalInfo); };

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

template <class Cb>
class HttpRequest : public HttpRequestBase_1426dd5a0 {
public:
    Member215d8_1426dd5a0 m_215d8;
    CbSlot_1426dd5a0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dd5a0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dd5a0& cb, bool a7)
    : HttpRequestBase_1426dd5a0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426dd900*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426dd5a0

// @f4 0x1426dd690
// ??0SessionResumeTokenRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBV?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@1@@Z
namespace f4m_1426dd6a0 {
namespace bnet {

struct HttpRequestBase_FUN_1426dd5a0
{
    HttpRequestBase_FUN_1426dd5a0(int kind, void* a, const char* path, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_FUN_1426dd5a0();
    char pad[0x215d8 - 8];
};

void bnet_BaseHttpRequest_AddBNETKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);
void bnet_BaseHttpRequest_AddUserToken(void* r, void* x);

// src: PC_PDB_2019 (vtable ??_7SessionResumeTokenRequest@bnet@@6B@)
struct SessionResumeTokenRequest : HttpRequestBase_FUN_1426dd5a0
{
    SessionResumeTokenRequest(void* a, void* b, void* extra);
    virtual void v0();
};

SessionResumeTokenRequest::SessionResumeTokenRequest(void* a, void* b, void* extra)
    : HttpRequestBase_FUN_1426dd5a0(2, a, "/get-login-token", 0, extra, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, b);
}

}
}   // namespace f4m_1426dd6a0

// @f4 0x1426dd710
// ??1?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426dd720 {
struct Member_1426dd720 {
    ~Member_1426dd720();   // 0x14260c2a0
};

struct Base_1426dd720 {
    virtual ~Base_1426dd720();   // 0x14260c030
};

struct HttpRequest_1426dd720 : public Base_1426dd720 {
    char unk08[0x215d0];
    Member_1426dd720 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dd720();
};

// src: PDB 1.10.155
HttpRequest_1426dd720::~HttpRequest_1426dd720() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426dd720

// @f4 0x1426dd770
// ??1SessionResumeTokenRequest@bnet@@UEAA@XZ
namespace f4m_1426dd780 {
struct Member_1426dd780 {
    ~Member_1426dd780();   // 0x14260c2a0
};

struct Base_1426dd780 {
    virtual ~Base_1426dd780();   // 0x14260c030
};

struct HttpRequest_1426dd780 : public Base_1426dd780 {
    char unk08[0x215d0];
    Member_1426dd780 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dd780();
};

// src: PDB 1.10.155
HttpRequest_1426dd780::~HttpRequest_1426dd780() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426dd780

// @f4 0x1426dd7f0
// ??_G?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426dd800 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426dd800 {
    ~Member_1426dd800();   // 0x14260c2a0
};

struct Base_1426dd800 {
    virtual ~Base_1426dd800();   // 0x14260c030
};

struct HttpRequest_1426dd800 : public Base_1426dd800 {
    char unk08[0x215d0];
    Member_1426dd800 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dd800() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426dd800(HttpRequest_1426dd800* p, unsigned int flags) {
    p->HttpRequest_1426dd800::~HttpRequest_1426dd800();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426dd800

// @f4 0x1426dd870
// ??_GSessionResumeTokenRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426dd880 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426dd880 {
    ~Member_1426dd880();   // 0x14260c2a0
};

struct Base_1426dd880 {
    virtual ~Base_1426dd880();   // 0x14260c030
};

struct HttpRequest_1426dd880 : public Base_1426dd880 {
    char unk08[0x215d0];
    Member_1426dd880 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dd880() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426dd880(HttpRequest_1426dd880* p, unsigned int flags) {
    p->HttpRequest_1426dd880::~HttpRequest_1426dd880();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426dd880

// @f4 0x1426ddb20
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426ddb30 {
struct Inner_1426ddb30 {
    char pad00[0x290];
    char member[1];  // 290
};
struct Object_1426ddb30 {
    char pad00[0x22648];
    Inner_1426ddb30* inner;  // 22648
};
void* bnet_BaseHttpRequest_GetAdditionalInfo(Object_1426ddb30* object);

// The member at +0x290 of the inner object, or bnet_BaseHttpRequest_GetAdditionalInfo's answer when there is none.
void* bnet_HttpRequest_GetAdditionalInfo(Object_1426ddb30* object)
{
    Inner_1426ddb30* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(object);
}
}   // namespace f4m_1426ddb30

// @f4 0x1426ddb40
// ?GetBody@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426ddb50 {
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
}   // namespace f4m_1426ddb50

// @f4 0x1426ddb60
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426ddb70 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426ddb70

// @f4 0x1426ddb70
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426ddb80 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426ddb80

// @f4 0x1426ddb80
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426ddb90 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426ddb90

// @f4 0x1426ddb90
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426ddba0 {
extern "C" bool bnet_GlobalInfo_IsSslCertificateIgnored(const void* self);

namespace bnet
{
    class HttpResponseInfo;

    namespace _impl
    {
        template<typename T>
        class StdAllocator
        {
        };

        template<int Capacity, bool A, bool B, typename Allocator>
        class FixedString
        {
        };
    }

    template<typename ResultT, typename InfoT>
    class Callback
    {
    };

    template<typename CallbackT>
    class HttpRequest
    {
    public:
        char m_pad[0x22658];
        char m_subobject;

        bool GetResponseState() const;
    };

    // src: RTTI (bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char>>, bnet::HttpResponseInfo>>, virtual function slot 12)
    template<>
    bool HttpRequest<Callback<_impl::FixedString<40, true, true, _impl::StdAllocator<char>>, HttpResponseInfo>>::GetResponseState() const
    {
        return bnet_GlobalInfo_IsSslCertificateIgnored(&m_subobject);
    }
}
}   // namespace f4m_1426ddba0

// @f4 0x1426ddba0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426ddbb0 {
struct LargeStruct_1426ddbb0 {
    uint8_t unk00[0x22648];
};

extern void detail_FixedString_Append_2(void* arg);

void bnet_HttpRequest_SetAdditionalInfo(LargeStruct_1426ddbb0* large)
{
    void* inner = *(void**)((uint8_t*)large + 0x22648);
    if (*(uint64_t*)((uint8_t*)inner + 0x288) == 0) {
        uint8_t* block = (uint8_t*)inner + 0x280;
        *(uint64_t*)(block + 8) = 0;
        *(uint8_t*)(block + 0x10) = 0;
        detail_FixedString_Append_2(block);
    }
}
}   // namespace f4m_1426ddbb0

// @f4 0x1426ddbd0
// ?SetError@?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426ddbe0 {
// Stand-in for the object holding the pointer at +0x60.
struct SlotTarget60 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* ptr60;    // +0x60
};

void bnet_Callback_SetError(SlotTarget60* self, void* value)
{
    self->ptr60 = value;
}
}   // namespace f4m_1426ddbe0

// @f4 0x1426ddbe0
// ?SetError@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426ddbf0 {
uint64_t impl_UniquePtrFactory_StaticCast(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x60) = arg3;
    impl_UniquePtrFactory_StaticCast(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426ddbf0

// @f4 0x1426ddd80
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426ddd90 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426ddd90

// @f4 0x1426ddd90
// ?SetStatus@?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426ddda0 {
extern "C" void bnet_HttpResponseInfo_op_assign(void* dst, void* src);

namespace bnet
{
    struct HttpResponseHolder_1426ddda0
    {
        char m_pad[0x68];
        char m_responseInfo;

        void MoveResponseInfo(void* src);
    };

    // src: reasoned name (adjusts this by +0x68 to the embedded HttpResponseInfo and forwards to bnet_HttpResponseInfo_op_assign, adjacent to OnHttpError at 0x1426ddc40)
    void HttpResponseHolder_1426ddda0::MoveResponseInfo(void* src)
    {
        bnet_HttpResponseInfo_op_assign(&m_responseInfo, src);
    }
}
}   // namespace f4m_1426ddda0

// @f4 0x1426ddda0
// ?get@?$UniquePtr@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl
namespace f4m_1426dddb0 {
// Returns the record's leading word.
void* bnet_UniquePtr_get(void** record)
{
    return *record;
}
}   // namespace f4m_1426dddb0
