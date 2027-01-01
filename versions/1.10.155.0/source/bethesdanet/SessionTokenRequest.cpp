#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>

// @f4 0x1426d9ce0
// ??$?0V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@Token@Session@bnet@@QEAA@$$QEAV?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@V?$time_point@Usystem_clock@
namespace f4m_1426d9cf0 {
struct Handle_1426d9cf0 {
    void* pointer;
};
struct Object_1426d9cf0 {
    char pad00[0x7f0];
    Handle_1426d9cf0 a;  // 7F0
    Handle_1426d9cf0 b;  // 7F8
};
void detail_FixedString_ctor(Object_1426d9cf0* object, void* source);

// Constructs through detail_FixedString_ctor, then stores a and b at +0x7f0.
Object_1426d9cf0* Session_Token_ctor(Object_1426d9cf0* object, void* source, Handle_1426d9cf0 a, Handle_1426d9cf0 b)
{
    detail_FixedString_ctor(object, source);
    object->a = a;
    object->b = b;
    return object;
}
}   // namespace f4m_1426d9cf0

// @f4 0x1426d9e60
// ??0?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInf
namespace f4m_1426d9e70 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426d9e70;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426d9e70* self, size_t cap);
void std_vector_push_back(SmallVec_1426d9e70* self, const char* const* val);

struct SmallVec_1426d9e70 {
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

struct CbSlot_1426d9e70 {
    uint8_t unk00[0x18];
    ~CbSlot_1426d9e70();
};

struct CbBase_1426d9e70 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426d9e70 Clone() const;
};

struct Member215d8_1426d9e70;
void impl_JsonBuilder_ctor(Member215d8_1426d9e70* self);
struct Member215d8_1426d9e70 {
    uint8_t unk00[0x1070];
    Member215d8_1426d9e70() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426d9e70();
};

struct HttpRequestBase_1426d9e70;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426d9e70* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426d9e70 {
    virtual ~HttpRequestBase_1426d9e70();
    uint8_t unk08[0x1158];
    SmallVec_1426d9e70 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426d9e70(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426da1c0 { void AddUserAgentHeader(const void* globalInfo); };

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
class SessionAuthResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426d9e70 {
public:
    Member215d8_1426d9e70 m_215d8;
    CbSlot_1426d9e70 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426d9e70& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426d9e70& cb, bool a7)
    : HttpRequestBase_1426d9e70(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426da1c0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426d9e70

// @f4 0x1426d9f60
// ??0SessionTokenRequest@bnet@@IEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426d9f70 {

struct CbBase_1426d9e70;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class SessionAuthResult;
typedef SessionAuthResult SessionAuthResultResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<SessionAuthResultResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426d9e70&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
};
typedef HttpRequest<Callback<SessionAuthResultResultType,HttpResponseInfo> > SessionTokenRequestBase;
class SessionTokenRequest : public SessionTokenRequestBase {
public:
    SessionTokenRequest(const void* service, const void* url, const CbBase_1426d9e70& callback);
private:
    unsigned char storage[0x22668 - sizeof(SessionTokenRequestBase)];
    bool flag;
};

// src: RTTI for bnet::SessionTokenRequest and the bound HTTP base constructor.
SessionTokenRequest::SessionTokenRequest(const void* service, const void* url, const CbBase_1426d9e70& callback)
    : SessionTokenRequestBase(2, service, url, 1, callback, false), flag(false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
}
}
}   // namespace f4m_1426d9f70

// @f4 0x1426da130
// ??_GSessionTokenRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426da140 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426da140 {
    ~Member_1426da140();   // 0x14260c2a0
};

struct Base_1426da140 {
    virtual ~Base_1426da140();   // 0x14260c030
};

struct HttpRequest_1426da140 : public Base_1426da140 {
    char unk08[0x215d0];
    Member_1426da140 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426da140() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426da140(HttpRequest_1426da140* p, unsigned int flags) {
    p->HttpRequest_1426da140::~HttpRequest_1426da140();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426da140
