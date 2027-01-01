#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142685b50
// ??$Create@VPurchaseResult@Wallet@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@2@PEAVPurchaseResult@Wallet@VCCS@2@@Z
namespace f4m_142685b60 {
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
}   // namespace f4m_142685b60

// @f4 0x142685b90
// ??$Delete@VPurchaseResult@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVPurchaseResult@Wallet@VCCS@2@@Z
namespace f4m_142685ba0 {
extern void* DAT_1465a34c0;

typedef void (*ReleaseFn)(void*);

static inline void Free(void* p)
{
    ((ReleaseFn)DAT_1465a34c0)(p);
}

struct Resource
{
    void* value;
    ReleaseFn release;

    ~Resource()
    {
        ReleaseFn fn = release;
        if (fn != 0)
        {
            fn(value);
        }
        value = 0;
    }
};

struct Storage
{
    void* first;
    void* last;
    void* end;

    ~Storage()
    {
        void* p = first;
        if (p != 0)
        {
            Free(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct PurchaseResult
{
    Resource resource;
    Storage storage;
};

void impl_Memory_Delete(PurchaseResult* result)
{
    if (result != 0)
    {
        result->~PurchaseResult();
        Free(result);
    }
}
}   // namespace f4m_142685ba0

// @f4 0x142685c00
// ??$Deleter@VPurchaseResult@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVPurchaseResult@Wallet@VCCS@2@@Z
namespace f4m_142685c10 {
extern void* DAT_1465a34c0;

typedef void (*ReleaseFn)(void*);

static inline void Free(void* p)
{
    ((ReleaseFn)DAT_1465a34c0)(p);
}

struct Resource
{
    void* value;
    ReleaseFn release;

    ~Resource()
    {
        ReleaseFn fn = release;
        if (fn != 0)
        {
            fn(value);
        }
        value = 0;
    }
};

struct Storage
{
    void* first;
    void* last;
    void* end;

    ~Storage()
    {
        void* p = first;
        if (p != 0)
        {
            Free(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct PurchaseResult
{
    Resource resource;
    Storage storage;
};

void impl_Memory_Deleter(PurchaseResult* result)
{
    if (result != 0)
    {
        result->~PurchaseResult();
        Free(result);
    }
}
}   // namespace f4m_142685c10

// @f4 0x142685c70
// ??$New@VPurchaseResult@Wallet@VCCS@bnet@@@Memory@_impl@bnet@@SAPEAVPurchaseResult@Wallet@VCCS@2@XZ
namespace f4m_142685c80 {
extern "C" void* (*impl_Memory_s_allocator)(size_t);
inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// Nullable pointer member.
struct RawPtr
{
    RawPtr() : p(0) {}
    void* p;
};

// Result flag block at +0x30.
struct PurchaseFlag
{
    PurchaseFlag() : set(false) {}
    bool set;
};

// bnet purchase result: 0x58-byte allocation, first 0x31 bytes initialized.
struct PurchaseResult
{
    PurchaseResult()
    {
        cur = begin;
    }
    RawPtr field00;
    RawPtr field08;
    RawPtr begin;
    RawPtr cur;
    RawPtr end;
    RawPtr cap;
    PurchaseFlag flag;
    uint8_t remainder[0x27];
};

// Allocates and constructs a purchase result through the bnet allocator.
PurchaseResult* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(sizeof(PurchaseResult));
    return memory ? new (memory) PurchaseResult : 0;
}
}   // namespace f4m_142685c80

// @f4 0x142685cd0
// ??$SetData@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VPurchaseResult@Wal
namespace f4m_142685ce0 {
struct MovePair_142685ce0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142685ce0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142685ce0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142685ce0 pair;

    void bnet_Callback_SetData(MovePair_142685ce0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142685ce0::bnet_Callback_SetData(MovePair_142685ce0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142685ce0

// @f4 0x142685d20
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet
namespace f4m_142685d30 {
namespace bnet {

class BaseTarget_142685d30 {};
class DerivedSource_142685d30 : public BaseTarget_142685d30 {};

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
bnet::UniquePtr<bnet::BaseTarget_142685d30> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142685d30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142685d30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142685d30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142685d30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142685d30>(static_cast<bnet::BaseTarget_142685d30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142685d30

// @f4 0x142685d50
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?
namespace f4m_142685d60 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142685d60

// @f4 0x142685dd0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr
namespace f4m_142685de0 {
// HttpRequest<Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo>> vftable
extern const unsigned char DAT_1430681b8[];
// "application/json" in wide characters
extern const unsigned char bnet_MediaTypes_APPLICATION_JSON[];

// bnet::BaseHttpRequest::BaseHttpRequest(bnet::GlobalInfo&, bnet::BNetServer, char*, bnet::HttpMethod, bool)
// src: PDB 1.10.155
void bnet_BaseHttpRequest_ctor(void* self, void* info, int server, char* url, int method, bool flag);
// bnet::BaseHttpRequest::~BaseHttpRequest()
// src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::JsonBuilder()
// src: PDB 1.10.155
void impl_JsonBuilder_ctor(void* builder);
// bnet::_impl::JsonBuilder::~JsonBuilder()
// src: PDB 1.10.155
void impl_JsonBuilder_dtor(void* builder);
// bnet::_impl::FixedVector<wchar_t*,3,1,StdAllocator<wchar_t*>>::CopyStaticToDynamic(unsigned __int64)
// src: PDB 1.10.155
void impl_FixedVector_CopyStaticToDynamic(void* values, unsigned __int64 newCapacity);
// std::vector<wchar_t*,bnet::_impl::StdAllocator<wchar_t*>>::push_back(wchar_t*&)
// src: PDB 1.10.155
void std_vector_push_back(void* values, wchar_t* const* value);
// bnet::HttpRequest<...>::AddUserAgentHeader(bnet::GlobalInfo&)
// src: PDB 1.10.155
void bnet_HttpRequest_AddUserAgentHeader(void* self, void* info);
// bnet::Callback<...>::~Callback()
// src: PDB 1.10.155
void bnet_UniquePtr_dtor(void* callback);

namespace bnet {

// bnet::GlobalInfo  // src: PDB 1.10.155
class GlobalInfo;

// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>  // src: PDB 1.10.155
// Keeps up to three pointers inline and switches to a heap vector beyond that.
class HeaderList
{
public:
    void push_back(wchar_t* const& value)
    {
        if (m_begin != m_end)
        {
            std_vector_push_back(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        unsigned __int64 newSize = m_size + 1;
        if (newSize > 3)
        {
            impl_FixedVector_CopyStaticToDynamic(this, newSize);
            std_vector_push_back(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        wchar_t** slot = &m_staticData[newSize - 1];
        if (slot != nullptr)
            *slot = value;
        ++m_size;
    }

private:
    wchar_t** m_begin;          // 0x00  heap storage, first element
    wchar_t** m_end;            // 0x08  heap storage, last element
    wchar_t** m_endAllocated;   // 0x10  heap storage end
    unsigned __int64 m_size;    // 0x18  element count
    wchar_t* m_staticData[3];   // 0x20  inline storage
};

// bnet::_impl::JsonBuilder  // src: PDB 1.10.155
class JsonBuilder
{
public:
    JsonBuilder() { impl_JsonBuilder_ctor(this); }
    ~JsonBuilder() { impl_JsonBuilder_dtor(this); }

private:
    unsigned char m_builder[0x1070];
};

class CallbackSlot;

// The callback object handed to the request; it is copied into the request through its own vtable.
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>
// src: PDB 1.10.155
class CallbackSource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void CopyTo(CallbackSlot& destination);   // slot 4, offset 0x20
};

// The callback pair the request keeps.  // src: reasoned
class CallbackSlot
{
public:
    ~CallbackSlot() { bnet_UniquePtr_dtor(this); }

    void* m_argument;   // 0x00
    void* m_function;   // 0x08
    void* m_owner;      // 0x10
};

// Installs the completed object's vftable at its construction point.
// src: reasoned
struct VftableInstaller
{
    explicit VftableInstaller(void* object, const unsigned char* vftable)
    {
        *(const unsigned char**)object = vftable;
    }
};

// bnet::BaseHttpRequest  // src: PDB 1.10.155
class BaseHttpRequest
{
public:
    BaseHttpRequest(GlobalInfo& info, int server, char* url, int method, bool flag)
    {
        bnet_BaseHttpRequest_ctor(this, &info, server, url, method, flag);
    }
    ~BaseHttpRequest() { bnet_BaseHttpRequest_dtor(this); }

    const unsigned char* m_vftable;          // 0x0000
    unsigned char m_request[0x1160 - 0x08];  // 0x0008  request state owned by the base class
    HeaderList m_headers;                    // 0x1160
    unsigned char m_transport[0x215d8 - 0x1198];   // 0x1198  transport state owned by the base class
};

// bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>>
// src: PDB 1.10.155
class HttpRequest : public BaseHttpRequest, private VftableInstaller
{
public:
    HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback, bool flag);

    JsonBuilder m_json;          // 0x215d8
    CallbackSlot m_callback;     // 0x22648
    __int64 m_responseValue;     // 0x22660
};

// src: PDB 1.10.155
HttpRequest::HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback,
                         bool flag)
    : BaseHttpRequest(info, server, url, method, flag)
    , VftableInstaller(this, DAT_1430681b8)
    , m_json()
    , m_callback()
{
    callback.CopyTo(m_callback);
    __nop();
    m_responseValue = 0;
    bnet_HttpRequest_AddUserAgentHeader(this, &info);

    m_headers.push_back(reinterpret_cast<wchar_t*>(const_cast<unsigned char*>(bnet_MediaTypes_APPLICATION_JSON)));
}

}   // namespace bnet
}   // namespace f4m_142685de0

// @f4 0x142685ef0
// ??0PurchaseRequest@Wallet@VCCS@bnet@@QEAA@AEBVUser@3@AEBVGlobalInfo@3@W4Id@Price@23@AEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_142685f00 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143067f40[];
extern unsigned char DAT_143068238[];
extern unsigned char DAT_1430682a8[];
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64);
void impl_JsonBuilder_AddKeyValue(__int64, __int64, int);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);

struct M0_142685f00_FUN_142686150 { __int64 d[1]; M0_142685f00_FUN_142686150(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_142685f00_FUN_142686150(); };
struct C_142685f00 {
    M0_142685f00_FUN_142686150 m0;
    C_142685f00(__int64 value, __int64 arg2, int value2, __int64 arg4);
};
C_142685f00::C_142685f00(__int64 value, __int64 arg2, int value2, __int64 arg4)
    : m0(10, arg2, (__int64)DAT_143067f40, 1, arg4, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143068238;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddUserToken(self, value);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
    bnet_BaseHttpRequest_AddFingerprint(self);
    impl_JsonBuilder_ObjectBegin(self + 136664);
    impl_JsonBuilder_AddKeyValue(self + 136664, (__int64)DAT_1430682a8, (unsigned int)value2);
    impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace f4m_142685f00

// @f4 0x142685fc0
// ??0PurchaseRequest@Wallet@VCCS@bnet@@QEAA@AEBVUser@3@AEBVGlobalInfo@3@W4Id@Price@23@PEBDAEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_142685fd0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143067f40[];
extern unsigned char DAT_143068238[];
extern unsigned char DAT_1430682a8[];
extern unsigned char DAT_1430682b8[];
void impl_JsonBuilder_AddKeyValue_2(__int64, __int64, __int64);
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64);
void impl_JsonBuilder_AddKeyValue(__int64, __int64, int);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);

struct M0_142685fd0_FUN_142686150 { __int64 d[1]; M0_142685fd0_FUN_142686150(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_142685fd0_FUN_142686150(); };
struct C_142685fd0 {
    M0_142685fd0_FUN_142686150 m0;
    C_142685fd0(__int64 value, __int64 arg2, int value2, __int64 value3, __int64 arg5);
};
C_142685fd0::C_142685fd0(__int64 value, __int64 arg2, int value2, __int64 value3, __int64 arg5)
    : m0(10, arg2, (__int64)DAT_143067f40, 1, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143068238;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddUserToken(self, value);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
    bnet_BaseHttpRequest_AddFingerprint(self);
    impl_JsonBuilder_ObjectBegin(self + 136664);
    impl_JsonBuilder_AddKeyValue(self + 136664, (__int64)DAT_1430682a8, (unsigned int)value2);
    impl_JsonBuilder_AddKeyValue_2(self + 136664, (__int64)DAT_1430682b8, value3);
    impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace f4m_142685fd0

// @f4 0x1426860e0
// ??1?$FixedString@$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426860f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426860f0

// @f4 0x142686110
// ??1?$FixedString@D$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142686120 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142686120

// @f4 0x142686140
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142686150 {
struct Member_142686150 {
    ~Member_142686150();   // 0x14260c2a0
};

struct Base_142686150 {
    virtual ~Base_142686150();   // 0x14260c030
};

struct HttpRequest_142686150 : public Base_142686150 {
    char unk08[0x215d0];
    Member_142686150 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142686150();
};

// src: PDB 1.10.155
HttpRequest_142686150::~HttpRequest_142686150() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142686150

// @f4 0x1426861a0
// ??1?$UniquePtr@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426861b0 {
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
}   // namespace f4m_1426861b0

// @f4 0x1426861e0
// ??1PurchaseRequest@Wallet@VCCS@bnet@@UEAA@XZ
namespace f4m_1426861f0 {
struct Member_1426861f0 {
    ~Member_1426861f0();   // 0x14260c2a0
};

struct Base_1426861f0 {
    virtual ~Base_1426861f0();   // 0x14260c030
};

struct HttpRequest_1426861f0 : public Base_1426861f0 {
    char unk08[0x215d0];
    Member_1426861f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426861f0();
};

// src: PDB 1.10.155
HttpRequest_1426861f0::~HttpRequest_1426861f0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426861f0

// @f4 0x142686240
// ??1PurchaseResult@Wallet@VCCS@bnet@@QEAA@XZ
namespace f4m_142686250 {
// src: reasoned name -- releases two owned resources of a compound holder:
// a three-pointer array block freed through the registered cleanup callback,
// and a callback/context pair invoked directly.
typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

class CompoundHolder {
public:
    void* object;          // 0x00
    CleanupFn callback;    // 0x08
    void* arrayObject;     // 0x10
    void* arrayEnd;        // 0x18
    void* arrayCapacity;   // 0x20

    void Wallet_PurchaseResult_dtor();
};

void CompoundHolder::Wallet_PurchaseResult_dtor()
{
    if (this->arrayObject) {
        DAT_1465a34c0(this->arrayObject);
        this->arrayObject = nullptr;
        this->arrayEnd = nullptr;
        this->arrayCapacity = nullptr;
    }
    if (this->callback) {
        this->callback(this->object);
    }
    this->object = nullptr;
}
}   // namespace f4m_142686250

// @f4 0x142686330
// ??_GPurchaseRequest@Wallet@VCCS@bnet@@UEAAPEAXI@Z
namespace f4m_142686340 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142686340 {
    ~Member_142686340();   // 0x14260c2a0
};

struct Base_142686340 {
    virtual ~Base_142686340();   // 0x14260c030
};

struct HttpRequest_142686340 : public Base_142686340 {
    char unk08[0x215d0];
    Member_142686340 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142686340() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142686340(HttpRequest_142686340* p, unsigned int flags) {
    p->HttpRequest_142686340::~HttpRequest_142686340();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142686340

// @f4 0x1426863b0
// ??_GPurchaseResult@Wallet@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_1426863c0 {
extern void (*DAT_1465a34c0)(void*);
extern void op_delete(void* apBlock);

struct ManagedHandle {
    void* pValue;
    void (*pRelease)(void*);

    ~ManagedHandle() {
        if (pRelease) {
            pRelease(pValue);
        }
        pValue = 0;
    }
};

struct ManagedBuffer {
    void* pFirst;
    void* pLast;
    void* pEnd;

    ~ManagedBuffer() {
        if (pFirst) {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct ManagedResource {
    ManagedHandle kHandle;
    ManagedBuffer kBuffer;

    ~ManagedResource() {}

    void* FUN_1426863b0(uint32_t auiFlags);
};

void* ManagedResource::FUN_1426863b0(uint32_t auiFlags) {
    this->~ManagedResource();
    if (auiFlags & 1) {
        op_delete(this);
    }
    return this;
}
}   // namespace f4m_1426863c0

// @f4 0x142686720
// ?FillBody@?A0x0964cd7c@Wallet@VCCS@bnet@@YAXAEAVJsonBuilder@_impl@4@W4Id@Price@34@PEBD@Z
namespace f4m_142686730 {
void impl_JsonBuilder_AddKeyValue_2(void*, const char*, void*);
void impl_JsonBuilder_AddKeyValue(void*, const char*, int);

void FUN_142686720(void* apArg1, int apArg2, void* apArg3)
{
    impl_JsonBuilder_AddKeyValue(apArg1, "price_id", apArg2);
    impl_JsonBuilder_AddKeyValue_2(apArg1, "annotation", apArg3);
}
}   // namespace f4m_142686730

// @f4 0x142686760
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142686770 {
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
}   // namespace f4m_142686770

// @f4 0x142686780
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142686790 {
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
}   // namespace f4m_142686790

// @f4 0x1426867a0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426867b0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426867b0

// @f4 0x1426867b0
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426867c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426867c0

// @f4 0x1426867c0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426867d0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426867d0

// @f4 0x1426867d0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426867e0 {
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
}   // namespace f4m_1426867e0

// @f4 0x1426867e0
// ?Reset@?$FixedString@D$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@IEAAXXZ
namespace f4m_1426867f0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void detail_FixedString_Reset(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_1426867f0

// @f4 0x142686800
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_142686810 {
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
}   // namespace f4m_142686810

// @f4 0x142686830
// ?SetError@?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_142686840 {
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
}   // namespace f4m_142686840

// @f4 0x142686840
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_142686850 {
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
}   // namespace f4m_142686850

// @f4 0x1426869e0
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426869f0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426869f0

// @f4 0x1426869f0
// ?SetStatus@?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_142686a00 {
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
}   // namespace f4m_142686a00

// @f4 0x142686a00
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpRespo
namespace f4m_142686a10 {
struct Object_142686a10
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_142686a10* object)
{
    return object->value;
}
}   // namespace f4m_142686a10

// @f4 0x142686a10
// ?get@?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@QEBAPEAVPurchaseResult@Wallet@VCCS@2@XZ
namespace f4m_142686a20 {
struct Object_142686a20
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_2(const Object_142686a20* object)
{
    return object->value;
}
}   // namespace f4m_142686a20

// @f4 0x142686a20
// ?reset@?$UniquePtr@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@bnet@@QEAAXXZ
namespace f4m_142686a30 {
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
}   // namespace f4m_142686a30
