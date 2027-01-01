#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265d7a0
// ??$Create@VTwitchAccountInfoResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VTwitchAccountInfoResult@bnet@@@2@PEAVTwitchAccountInfoResult@2@@Z
namespace f4m_14265d7b0 {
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
}   // namespace f4m_14265d7b0

// @f4 0x14265d7e0
// ??$Delete@VTwitchAccountInfoResult@bnet@@@Memory@_impl@bnet@@SAXPEAVTwitchAccountInfoResult@2@@Z
namespace f4m_14265d7f0 {
extern void* DAT_1465a34c0;

void bnet_TwitchAccountInfoResult_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_TwitchAccountInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265d7f0

// @f4 0x14265d810
// ??$Deleter@VTwitchAccountInfoResult@bnet@@@Memory@_impl@bnet@@SAXPEAVTwitchAccountInfoResult@2@@Z
namespace f4m_14265d820 {
extern void* DAT_1465a34c0;

void bnet_TwitchAccountInfoResult_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_TwitchAccountInfoResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14265d820

// @f4 0x14265d840
// ??$New@VTwitchAccountInfoResult@bnet@@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@2@@Memory@_impl@bnet@@SAPEAVTwitchAccountInfoResult@2@$$QEAV?$UniquePtr@VTwitchAccountInfoResult@bnet@@@2@@Z
namespace f4m_14265d850 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct UniqueHandle {
 void* pointer; void(*destroy)(void*);
 UniqueHandle(UniqueHandle& other):pointer(other.pointer),destroy(other.destroy) { other.pointer=0; other.destroy=0; }
 ~UniqueHandle(){if(destroy) destroy(pointer);}
};
class _FUN_14265db80 { public: _FUN_14265db80(UniqueHandle); };
_FUN_14265db80* impl_Memory_New(UniqueHandle& parameter) { return new(impl_Memory_s_allocator(0x130)) _FUN_14265db80(parameter); }
}   // namespace f4m_14265d850

// @f4 0x14265d8c0
// ??$SetData@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VTwitchAccountInfoResult@
namespace f4m_14265d8d0 {
struct MovePair_14265d8d0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14265d8d0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14265d8d0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14265d8d0 pair;

    void bnet_Callback_SetData(MovePair_14265d8d0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14265d8d0::bnet_Callback_SetData(MovePair_14265d8d0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14265d8d0

// @f4 0x14265d910
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHtt
namespace f4m_14265d920 {
namespace bnet {

class BaseTarget_14265d920 {};
class DerivedSource_14265d920 : public BaseTarget_14265d920 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265d920> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14265d920>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265d920*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265d920> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265d920>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265d920>(static_cast<bnet::BaseTarget_14265d920*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265d920

// @f4 0x14265d940
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Un
namespace f4m_14265d950 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14265d950

// @f4 0x14265d9b0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VT
namespace f4m_14265d9c0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14265d9c0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14265d9c0* self, size_t cap);
void std_vector_push_back(SmallVec_14265d9c0* self, const char* const* val);

struct SmallVec_14265d9c0 {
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

struct CbSlot_14265d9c0 {
    uint8_t unk00[0x18];
    ~CbSlot_14265d9c0();
};

struct CbBase_14265d9c0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14265d9c0 Clone() const;
};

struct Member215d8_14265d9c0;
void impl_JsonBuilder_ctor(Member215d8_14265d9c0* self);
struct Member215d8_14265d9c0 {
    uint8_t unk00[0x1070];
    Member215d8_14265d9c0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14265d9c0();
};

struct HttpRequestBase_14265d9c0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14265d9c0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14265d9c0 {
    virtual ~HttpRequestBase_14265d9c0();
    uint8_t unk08[0x1158];
    SmallVec_14265d9c0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14265d9c0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14265e020 { void AddUserAgentHeader(const void* globalInfo); };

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
class TwitchAccountInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14265d9c0 {
public:
    Member215d8_14265d9c0 m_215d8;
    CbSlot_14265d9c0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265d9c0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::TwitchAccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14265d9c0& cb, bool a7)
    : HttpRequestBase_14265d9c0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14265e020*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14265d9c0

// @f4 0x14265daf0
// ??0TwitchAccountInfoRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBV?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_14265db00 {
// src: RTTI (??_7TwitchAccountInfoRequest@bnet@@6B@; an HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>,
// HttpResponseInfo>> over BaseHttpRequest). Hands the "/accounts/me" path to the HttpRequest base (request kind 1),
// then fills the request.

struct CbBase_14265d9c0;

namespace bnet
{
    class TwitchAccountInfoResult;
    class HttpResponseInfo;
    template <class T> class UniquePtr;
    template <class TResult, class TInfo> class Callback;

    class BaseHttpRequest;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* apThis, const char* apAccessToken);

    // "/accounts/me"
    extern const char* DAT_1438ba078;

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    template <class TCallback>
    class __declspec(novtable) HttpRequest : public BaseHttpRequest
    {
    public:
        HttpRequest(unsigned int auiKind, const void* apSession, const void* apPath, unsigned int auiFlags,
            const CbBase_14265d9c0& akCallback, bool abFlag);
    };

    class TwitchAccountInfoRequest : public HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> >
    {
    public:
        TwitchAccountInfoRequest(const void* apSession, const char* apAccessToken, const CbBase_14265d9c0& akCallback);
        virtual ~TwitchAccountInfoRequest();
    };

    TwitchAccountInfoRequest::TwitchAccountInfoRequest(const void* apSession, const char* apAccessToken,
        const CbBase_14265d9c0& akCallback) :
        HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> >(1, apSession, DAT_1438ba078, 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddUserToken(this, apAccessToken);
    }
}
}   // namespace f4m_14265db00

// @f4 0x14265db70
// ??0TwitchAccountInfoResult@bnet@@QEAA@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@1@@Z
namespace f4m_14265db80 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator;

namespace _detail
{
// src: The three pointers describe the dynamically allocated string range.
template <class Char>
struct StringAllocation
{
    StringAllocation() : begin(nullptr), end(nullptr), allocationEnd(nullptr) {}
    ~StringAllocation();

    bool hasStorage() const
    {
        return allocationEnd - begin != 0;
    }

    Char* begin;
    Char* end;
    Char* allocationEnd;
};

// src: FixedString Append symbols and the inline storage layout.
template <class Char, size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString
{
public:
    FixedString(const Char* text)
        : allocation(), inlineLength(0)
    {
        inlineBuffer[0] = Char();
        allocation.end = allocation.begin;
        Append(text);
    }

    ~FixedString();

    const Char* c_str() const
    {
        if (AllowOverflow && allocation.hasStorage())
            return allocation.begin;
        return inlineBuffer;
    }

private:
    void Append(const Char* text);

    StringAllocation<Char> allocation;
    size_t inlineLength;
    Char inlineBuffer[Capacity];
};

typedef FixedString<char, 40, true, true, StdAllocator<char> > AccountId;
}
}

void detail_FixedString_Append(_impl::_detail::AccountId* string, const char* text);

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(pointer);
        pointer = nullptr;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
    void (*deleter)(T*);
};

namespace _impl
{
namespace _detail
{
template <>
inline void AccountId::Append(const char* text)
{
    detail_FixedString_Append(this, text);
}
}
}

// src: TwitchAccountInfoResult appears in the associated response callback type.
class TwitchAccountInfoResult
{
    typedef _impl::_detail::FixedString<char, 64, true, true, _impl::StdAllocator<char> > AccountName;
    typedef _impl::_detail::FixedString<char, 96, true, true, _impl::StdAllocator<char> > AccountText;

public:
    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult> result);

private:
    _impl::_detail::AccountId accountId;
    AccountName accountName;
    AccountText accountText;
    bool linked;
};

TwitchAccountInfoResult::TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult> result)
    : accountId(result->accountId.c_str()),
      accountName(result->accountName.c_str()),
      accountText(result->accountText.c_str()),
      linked(result->linked)
{
}
}
}   // namespace f4m_14265db80

// @f4 0x14265dc80
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14265dc90 {
struct Member_14265dc90 {
    ~Member_14265dc90();   // 0x14260c2a0
};

struct Base_14265dc90 {
    virtual ~Base_14265dc90();   // 0x14260c030
};

struct HttpRequest_14265dc90 : public Base_14265dc90 {
    char unk08[0x215d0];
    Member_14265dc90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265dc90();
};

// src: PDB 1.10.155
HttpRequest_14265dc90::~HttpRequest_14265dc90() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265dc90

// @f4 0x14265dce0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265dcf0 {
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
}   // namespace f4m_14265dcf0

// @f4 0x14265dd20
// ??1?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265dd30 {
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
}   // namespace f4m_14265dd30

// @f4 0x14265dd60
// ??1TwitchAccountInfoRequest@bnet@@UEAA@XZ
namespace f4m_14265dd70 {
struct Member_14265dd70 {
    ~Member_14265dd70();   // 0x14260c2a0
};

struct Base_14265dd70 {
    virtual ~Base_14265dd70();   // 0x14260c030
};

struct HttpRequest_14265dd70 : public Base_14265dd70 {
    char unk08[0x215d0];
    Member_14265dd70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265dd70();
};

// src: PDB 1.10.155
HttpRequest_14265dd70::~HttpRequest_14265dd70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265dd70

// @f4 0x14265ddc0
// ??1TwitchAccountInfoResult@bnet@@QEAA@XZ
namespace f4m_14265ddd0 {
// Deallocation hook the network allocator calls for its dynamic buffers.
extern void (__cdecl *DAT_1465a34c0)(void* pBuffer);

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

// Fixed-size string with a heap overflow buffer.
template <int N>
struct FixedString
{
    DynamicBuffer m_dynamicBuffer;
    __int64 m_length;
    char m_buffer[N];

    ~FixedString()
    {
        if (m_dynamicBuffer.m_pData != nullptr) {
            DAT_1465a34c0(m_dynamicBuffer.m_pData);
            m_dynamicBuffer.m_pData = nullptr;
            m_dynamicBuffer.m_pEnd = nullptr;
            m_dynamicBuffer.m_pCapacityEnd = nullptr;
        }
    }
};

struct TwitchAccountInfoResult // src: PDB 1.10.155
{
    FixedString<40> m_userId;
    FixedString<64> m_userName;
    FixedString<96> m_userEmail;
    bool m_dataValid;
};

// bnet::TwitchAccountInfoResult::~TwitchAccountInfoResult  // src: PDB 1.10.155
void bnet_TwitchAccountInfoResult_dtor(TwitchAccountInfoResult* self)
{
    self->m_userEmail.~FixedString<96>();
    self->m_userName.~FixedString<64>();
    self->m_userId.~FixedString<40>();
}
}   // namespace f4m_14265ddd0

// @f4 0x14265de40
// ??4?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14265de50 {
struct Resource;
typedef void (*ResourceRelease)(Resource* resource);

struct ResourceOwner
{
    Resource* resource;
    ResourceRelease release;

    ResourceOwner& bnet_UniquePtr_op_assign(ResourceOwner&& source);
};

ResourceOwner& ResourceOwner::bnet_UniquePtr_op_assign(ResourceOwner&& source)
{
    ResourceRelease oldRelease = release;
    release = source.release;
    Resource* incoming = source.resource;
    source.release = oldRelease;

    Resource* previous = resource;
    resource = incoming;
    ResourceRelease cleanup = source.release;
    source.resource = previous;
    if (cleanup)
        cleanup(previous);
    source.resource = 0;
    return *this;
}
}   // namespace f4m_14265de50

// @f4 0x14265dee0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14265def0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265def0 {
    ~Member_14265def0();   // 0x14260c2a0
};

struct Base_14265def0 {
    virtual ~Base_14265def0();   // 0x14260c030
};

struct HttpRequest_14265def0 : public Base_14265def0 {
    char unk08[0x215d0];
    Member_14265def0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265def0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265def0(HttpRequest_14265def0* p, unsigned int flags) {
    p->HttpRequest_14265def0::~HttpRequest_14265def0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265def0

// @f4 0x14265df60
// ??_GTwitchAccountInfoRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265df70 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265df70 {
    ~Member_14265df70();   // 0x14260c2a0
};

struct Base_14265df70 {
    virtual ~Base_14265df70();   // 0x14260c030
};

struct HttpRequest_14265df70 : public Base_14265df70 {
    char unk08[0x215d0];
    Member_14265df70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265df70() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265df70(HttpRequest_14265df70* p, unsigned int flags) {
    p->HttpRequest_14265df70::~HttpRequest_14265df70();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265df70

// @f4 0x14265dfe0
// ??_GTwitchAccountInfoResult@bnet@@QEAAPEAXI@Z
namespace f4m_14265dff0 {
void bnet_TwitchAccountInfoResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265dfe0(void* apArg1, int apArg2)
{
    bnet_TwitchAccountInfoResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265dff0

// @f4 0x14265e320
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_14265e330 {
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
}   // namespace f4m_14265e330

// @f4 0x14265e340
// ?GetAdditionalInfo@TwitchAccountInfoRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_14265e350 {
extern uint8_t DAT_14305c3a0;

struct GameData_14265e350 {
    uint8_t unk22648[0x258];
};

void* bnet_BaseHttpRequest_GetAdditionalInfo(void* gameData, int index);

void* bnet_TwitchAccountInfoRequest_GetAdditionalInfo(GameData_14265e350* gameData, int index)
{
    if (index == 0x191)
        return &DAT_14305c3a0;

    void* result = *(void**)(gameData->unk22648 + 0x22648);
    if (result != 0)
        return (char*)result + 0x258;

    return bnet_BaseHttpRequest_GetAdditionalInfo(gameData, index);
}
}   // namespace f4m_14265e350

// @f4 0x14265e370
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_14265e380 {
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
}   // namespace f4m_14265e380

// @f4 0x14265e390
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14265e3a0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14265e3a0

// @f4 0x14265e3a0
// ?GetOperationId@?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_14265e3b0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_14265e3b0

// @f4 0x14265e3b0
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14265e3c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14265e3c0

// @f4 0x14265e3c0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_14265e3d0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14265e3d0

// @f4 0x14265e3d0
// ?GetStatus@?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_14265e3e0 {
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
}   // namespace f4m_14265e3e0

// @f4 0x14265e3e0
// ?GetTwitchDataIsValid@TwitchAccountInfoResult@bnet@@QEBA_NXZ
namespace f4m_14265e3f0 {
uint32_t bnet_TwitchAccountInfoResult_GetTwitchDataIsValid(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x128);
}
}   // namespace f4m_14265e3f0

// @f4 0x14265e3f0
// ?GetTwitchUserEmail@TwitchAccountInfoResult@bnet@@QEBAPEBDXZ
namespace f4m_14265e400 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0xa8];
    Item* first;
    char unknown0b0[0x8];
    Item* other;
    char unknown0c0[0x8];
    Item storage;

    Item* bnet_TwitchAccountInfoResult_GetTwitchUserEmail();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_TwitchAccountInfoResult_GetTwitchUserEmail()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14265e400

// @f4 0x14265e410
// ?GetTwitchUserId@TwitchAccountInfoResult@bnet@@QEBAPEBDXZ
namespace f4m_14265e420 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_TwitchAccountInfoResult_GetTwitchUserId(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_14265e420

// @f4 0x14265e420
// ?GetTwitchUserName@TwitchAccountInfoResult@bnet@@QEBAPEBDXZ
namespace f4m_14265e430 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x48];
    Item* first;
    char unknown050[0x8];
    Item* other;
    char unknown060[0x8];
    Item storage;

    Item* bnet_TwitchAccountInfoResult_GetTwitchUserName();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_TwitchAccountInfoResult_GetTwitchUserName()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14265e430

// @f4 0x14265e430
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_14265e440 {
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
}   // namespace f4m_14265e440

// @f4 0x14265e440
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14265e450 {
void detail_FixedString_Append_2(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append_2(apArg1);
}
}   // namespace f4m_14265e450

// @f4 0x14265e470
// ?SetError@?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14265e480 {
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
}   // namespace f4m_14265e480

// @f4 0x14265e480
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14265e490 {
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
}   // namespace f4m_14265e490

// @f4 0x14265e620
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14265e630 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14265e630

// @f4 0x14265e630
// ?SetStatus@?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14265e640 {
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
}   // namespace f4m_14265e640

// @f4 0x14265e640
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInf
namespace f4m_14265e650 {
struct Object_14265e650
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_14265e650* object)
{
    return object->value;
}
}   // namespace f4m_14265e650

// @f4 0x14265e650
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265e660 {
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
}   // namespace f4m_14265e660

// @f4 0x14265e690
// ?reset@?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265e6a0 {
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
}   // namespace f4m_14265e6a0
