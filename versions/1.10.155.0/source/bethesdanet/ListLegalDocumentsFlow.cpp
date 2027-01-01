#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <atomic>

// @f4 0x14264cfe0
// ??$AllocateInstance@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_14264cff0 {
// impl_Memory_AllocateInstance: calls the function the global impl_Memory_s_allocator points to with 0x460.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance()
{
    impl_Memory_s_allocator(0x460);
}
}   // namespace f4m_14264cff0

// @f4 0x14264cff0
// ??$AllocateInstance@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VLis
namespace f4m_14264d000 {
// impl_Memory_AllocateInstance_2: calls the function the global impl_Memory_s_allocator points to with 0x470.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance_2()
{
    impl_Memory_s_allocator(0x470);
}
}   // namespace f4m_14264d000

// @f4 0x14264d000
// ??$AllocateInstance@VListRequiredLegalDocumentsRequest@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_14264d010 {
// impl_Memory_AllocateInstance_3: calls the function the global impl_Memory_s_allocator points to with 0x22668.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance_3()
{
    impl_Memory_s_allocator(0x22668);
}
}   // namespace f4m_14264d010

// @f4 0x14264d010
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid
namespace f4m_14264d020 {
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
}   // namespace f4m_14264d020

// @f4 0x14264d040
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid
namespace f4m_14264d050 {
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ListLegalDocumentsFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ListLegalDocumentsFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_14264d050
{
    ~CallbackHandle_14264d050();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_14264d050 impl_UniquePtrFactory_Create(bnet::HttpResponseCallback* callback);

// Copies a bound ListLegalDocumentsFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_14264d050 bnet_CallbackFactory_Create(const bnet::ChunkedUploadCallback& callback)
{
    return impl_UniquePtrFactory_Create(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_14264d050

// @f4 0x14264d100
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@
namespace f4m_14264d110 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_14264d110

// @f4 0x14264d130
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocu
namespace f4m_14264d140 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_2);
}
}   // namespace f4m_14264d140

// @f4 0x14264d160
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocu
namespace f4m_14264d170 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_14264d170

// @f4 0x14264d190
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocu
namespace f4m_14264d1a0 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_14264d1a0

// @f4 0x14264d1c0
// ??$Create@VFileDownloader@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VFileDownloader@bnet@@@2@PEAVFileDownloader@2@@Z
namespace f4m_14264d1d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_3(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_3(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_3);
}
}   // namespace f4m_14264d1d0

// @f4 0x14264d220
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRes
namespace f4m_14264d230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d230

// @f4 0x14264d250
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocu
namespace f4m_14264d260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d260

// @f4 0x14264d280
// ??$Delete@VFileDownloader@bnet@@@Memory@_impl@bnet@@SAXPEAVFileDownloader@2@@Z
namespace f4m_14264d290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d290

// @f4 0x14264d2b0
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRe
namespace f4m_14264d2c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d2c0

// @f4 0x14264d2e0
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDoc
namespace f4m_14264d2f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d2f0

// @f4 0x14264d310
// ??$Deleter@VFileDownloader@bnet@@@Memory@_impl@bnet@@SAXPEAVFileDownloader@2@@Z
namespace f4m_14264d320 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d320

// @f4 0x14264d340
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttp
namespace f4m_14264d350 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class ListLegalDocumentsFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ListLegalDocumentsFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_4(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_14264d350

// @f4 0x14264d3e0
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRes
namespace f4m_14264d3f0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143059a70[];
}

struct _14264d3f0_Sub1 {
    uint64_t m00;
    _14264d3f0_Sub1() : m00((uint64_t)-1) {}
};

struct _14264d3f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264d3f0_Sub2() : m00(0), m08(0) {}
};

struct _14264d3f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14264d3f0_Sub1 s1;
    uint8_t pad28[8];
    _14264d3f0_Sub2 s2;
    uint8_t pad40[0x200];
    _14264d3f0_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14264d3f0_Base(_14264d3f0_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14264d3f0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264d3f0_CallbackBind : public _14264d3f0_Base {
    _14264d3f0_Tail tail;

    _14264d3f0_CallbackBind(_14264d3f0_CallbackBind& o)
        : _14264d3f0_Base(o)
    {
        vtbl = DAT_143059a70;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14264d3f0_CallbackBind* Clone_14264d3f0();
};

_14264d3f0_CallbackBind* _14264d3f0_CallbackBind::Clone_14264d3f0() {
    return new _14264d3f0_CallbackBind(*this);
}
}   // namespace f4m_14264d3f0

// @f4 0x14264d490
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocumen
namespace f4m_14264d4a0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143059a38[];
}

struct _14264d4a0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14264d4a0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14264d4a0_Sub1 {
    uint64_t m00;
    _14264d4a0_Sub1() : m00((uint64_t)-1) {}
};

struct _14264d4a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264d4a0_Sub2() : m00(0), m08(0) {}
};

struct _14264d4a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14264d4a0_Zero3 z;
    _14264d4a0_Sub1 s1;
    uint8_t pad38[8];
    _14264d4a0_Sub2 s2;
    uint8_t pad50[0x200];
    _14264d4a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14264d4a0_Base(const _14264d4a0_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14264d4a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264d4a0_CallbackBind : public _14264d4a0_Base {
    _14264d4a0_Tail tail;

    _14264d4a0_CallbackBind(const _14264d4a0_CallbackBind& o)
        : _14264d4a0_Base(o)
    {
        vtbl = DAT_143059a38;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14264d4a0_CallbackBind* Clone();
};

_14264d4a0_CallbackBind* _14264d4a0_CallbackBind::Clone() {
    return new _14264d4a0_CallbackBind(*this);
}
}   // namespace f4m_14264d4a0

// @f4 0x14264d540
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocumen
namespace f4m_14264d550 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143059a38[];
}

struct _14264d550_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14264d550_MovePair(_14264d550_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14264d550_Sub1 {
    uint64_t m00;
    _14264d550_Sub1() : m00((uint64_t)-1) {}
};

struct _14264d550_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264d550_Sub2() : m00(0), m08(0) {}
};

struct _14264d550_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14264d550_MovePair mp;
    uint64_t p28;
    _14264d550_Sub1 s1;
    uint8_t pad38[8];
    _14264d550_Sub2 s2;
    uint8_t pad50[0x200];
    _14264d550_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14264d550_Base(_14264d550_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14264d550_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264d550_CallbackBind : public _14264d550_Base {
    _14264d550_Tail tail;

    _14264d550_CallbackBind(_14264d550_CallbackBind& o)
        : _14264d550_Base(o)
    {
        vtbl = DAT_143059a38;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14264d550_CallbackBind* MoveClone();
};

_14264d550_CallbackBind* _14264d550_CallbackBind::MoveClone() {
    return new _14264d550_CallbackBind(*this);
}
}   // namespace f4m_14264d550

// @f4 0x14264d600
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEBVGlobalInfo@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDo
namespace f4m_14264d610 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1426bb720 { public: _FUN_1426bb720(void*,unsigned int,unsigned int,void*); };
_FUN_1426bb720* impl_Memory_New_5(void* first,const unsigned int& second,const unsigned int& third,void* fourth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426bb720(first,second,third,fourth);
}
}   // namespace f4m_14264d610

// @f4 0x14264d680
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEBVGlobalInfo@2@AEAW4Language@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAl
namespace f4m_14264d690 {
class Obj_FUN_1426bb900
{
public:
    Obj_FUN_1426bb900(void* a1, uint32_t a2, uint32_t a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*impl_Memory_s_allocator)(size_t);

Obj_FUN_1426bb900* impl_Memory_New_6(void* a1, const uint32_t& a2, const uint32_t& a3, const uint32_t& a4, void* a5)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_1426bb900))) Obj_FUN_1426bb900(a1, a2, a3, a4, a5);
}
}   // namespace f4m_14264d690

// @f4 0x14264d710
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEBVGlobalInfo@2@AEAW4Language@2@AEBVDocumentFormat@Legal@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDo
namespace f4m_14264d720 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// impl_Memory_New_7: allocate a 0x22668-byte object and construct it in place.
// src: reasoned (twin of impl_Memory_New_8)
namespace bnet_ListRequiredLegalDocumentsRequest_ctor {
struct Obj {
    Obj(void* p1, unsigned int d2, void* p3, unsigned int d4, unsigned int d5, void* p6);
};
}

void* impl_Memory_New_7(void* p1, int* p2, void* p3, int* p4, int* p5, void* p6)
{
    bnet_ListRequiredLegalDocumentsRequest_ctor::Obj* o = new (impl_Memory_s_allocator(0x22668))
        bnet_ListRequiredLegalDocumentsRequest_ctor::Obj(p1, (unsigned int)*p2, p3, (unsigned int)*p4, (unsigned int)*p5, p6);
    return o;
}
}   // namespace f4m_14264d720

// @f4 0x14264d7b0
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEBVUser@2@AEBVGlobalInfo@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocat
namespace f4m_14264d7c0 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426bb9f0 { public: _FUN_1426bb9f0(void*,void*,int,int,void*); };
_FUN_1426bb9f0* impl_Memory_New_9(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426bb9f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_14264d7c0

// @f4 0x14264d840
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEBVUser@2@AEBVGlobalInfo@2@AEAW4Language@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04
namespace f4m_14264d850 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// impl_Memory_New_8: allocate a 0x22668-byte object and construct it in place.
// src: reasoned
namespace bnet_ListRequiredLegalDocumentsRequest_ctor_2 {
struct Obj {
    Obj(void* p1, void* p2, unsigned int d3, unsigned int d4, unsigned int d5, void* p6);
};
}

void* impl_Memory_New_8(void* p1, void* p2, int* p3, int* p4, int* p5, void* p6)
{
    bnet_ListRequiredLegalDocumentsRequest_ctor_2::Obj* o = new (impl_Memory_s_allocator(0x22668))
        bnet_ListRequiredLegalDocumentsRequest_ctor_2::Obj(p1, p2, (unsigned int)*p3, (unsigned int)*p4, (unsigned int)*p5, p6);
    return o;
}
}   // namespace f4m_14264d850

// @f4 0x14264d8e0
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEBVUser@2@AEBVGlobalInfo@2@AEAW4Language@2@AEBVDocumentFormat@Legal@2@AEAW4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVect
namespace f4m_14264d8f0 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_ListRequiredLegalDocumentsRequest_ctor_3 {
struct ListRequiredLegalDocumentsRequest {
    char storage[0x22668];
    ListRequiredLegalDocumentsRequest(void* user, void* info, unsigned int language,
                                      void* format, unsigned int country,
                                      unsigned int platform, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::ListRequiredLegalDocumentsRequest>  // src: PDB 1.10.155
void* impl_Memory_New_10(void* user, void* info, unsigned int* language,
                    void* format, unsigned int* country, unsigned int* platform,
                    void* callback)
{
    void* memory = (void*)impl_Memory_s_allocator(0x22668);
    return new (memory) bnet_ListRequiredLegalDocumentsRequest_ctor_3::ListRequiredLegalDocumentsRequest(
        user, info, *language, format, *country, *platform, callback);
}
}   // namespace f4m_14264d8f0

// @f4 0x14264d980
// ??$SetData@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V
namespace f4m_14264d990 {
struct MovePair_14264d990 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14264d990& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14264d990 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14264d990 pair;

    void bnet_Callback_SetData(MovePair_14264d990* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14264d990::bnet_Callback_SetData(MovePair_14264d990* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14264d990

// @f4 0x14264d9d0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@2@@?$UniquePtr@V?$Cal
namespace f4m_14264d9e0 {
namespace bnet {

class BaseTarget_14264d9e0 {};
class DerivedSource_14264d9e0 : public BaseTarget_14264d9e0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264d9e0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14264d9e0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264d9e0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264d9e0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264d9e0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264d9e0>(static_cast<bnet::BaseTarget_14264d9e0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264d9e0

// @f4 0x14264da00
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@2@@UniquePtrFactory@_
namespace f4m_14264da10 {
struct OwnedObject;
typedef void (*ObjectDeleter)(OwnedObject* object);

struct ObjectOwner
{
    OwnedObject* object;
    ObjectDeleter deleter;

    ObjectOwner* impl_UniquePtrFactory_StaticCast(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter);
};

void impl_Memory_Deleter_4(OwnedObject* object);
ObjectOwner* bnet_UniquePtr_StaticCast(ObjectOwner* owner, OwnedObject*& source,
    ObjectDeleter deleter, ObjectDeleter sourceDeleter, int32_t movePolicy);

ObjectOwner* ObjectOwner::impl_UniquePtrFactory_StaticCast(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter)
{
    bnet_UniquePtr_StaticCast(this, source, impl_Memory_Deleter_4, sourceDeleter, 0);
    return this;
}
}   // namespace f4m_14264da10

// @f4 0x14264da30
// ??$StaticCast@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callbac
namespace f4m_14264da40 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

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

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace f4m_14264da40

// @f4 0x14264da60
// ??$StaticCast@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callbac
namespace f4m_14264da70 {
struct Request14264da70;
// The completion callback.
void impl_Memory_Deleter_5(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request14264da70* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14264da70 {
    Request14264da70* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_5 as its callback.
Request14264da70* Request14264da70::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_5, context, 0);
    return this;
}
}   // namespace f4m_14264da70

// @f4 0x14264da90
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniqueP
namespace f4m_14264daa0 {
// src: PDB 1.10.155
namespace bnet {
class LegalDocument;
class HttpResponseInfo;
class BaseCallback {};

namespace _impl {
template <class T> class StdAllocator;
template <class T, int Capacity, int Growth, class Allocator> class FixedVector;
}

template <class T, class Info> class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(T* ptr, Deleter deleter) : ptr(ptr), deleter(deleter) {}
    UniquePtr(UniquePtr&& src) : ptr(src.Release()), deleter(src.deleter) {}

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    T* Release() {
        T* result = ptr;
        ptr = 0;
        return result;
    }

private:
    T* ptr;
    Deleter deleter;
};

typedef _impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > Documents;
typedef Callback<UniquePtr<Documents>, HttpResponseInfo> DocumentCallback;

}

// src: PDB 1.10.155
// bnet::UniquePtr<DocumentCallback>::StaticCast<BaseCallback, DocumentCallback>
bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast_3(
    bnet::UniquePtr<bnet::DocumentCallback>&& src, void (*deleter)(bnet::BaseCallback*)) {
    bnet::UniquePtr<bnet::DocumentCallback> owner(static_cast<bnet::UniquePtr<bnet::DocumentCallback>&&>(src));
    return bnet::UniquePtr<bnet::BaseCallback>(owner.Release(), deleter);
}
}   // namespace f4m_14264daa0

// @f4 0x14264dac0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtr
namespace f4m_14264dad0 {
struct Request14264dad0;
// The completion callback.
void impl_Memory_Deleter_6(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_3(Request14264dad0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14264dad0 {
    Request14264dad0* impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_6 as its callback.
Request14264dad0* Request14264dad0::impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_3(this, name, impl_Memory_Deleter_6, context, 0);
    return this;
}
}   // namespace f4m_14264dad0

// @f4 0x14264daf0
// ??$StaticCast@VJob@bnet@@VFileDownloader@2@@?$UniquePtr@VFileDownloader@bnet@@@bnet@@KA?AV?$UniquePtr@VJob@bnet@@@1@$$QEAV01@P6AXPEAVJob@1@@Z@Z
namespace f4m_14264db00 {
namespace bnet {

class BaseTarget_14264db00 {};
class DerivedSource_14264db00 : public BaseTarget_14264db00 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264db00> bnet_UniquePtr_StaticCast_4(
    bnet::UniquePtr<bnet::DerivedSource_14264db00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264db00*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264db00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264db00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264db00>(static_cast<bnet::BaseTarget_14264db00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264db00

// @f4 0x14264db20
// ??$StaticCast@VJob@bnet@@VFileDownloader@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VJob@bnet@@@2@$$QEAV?$UniquePtr@VFileDownloader@bnet@@@2@@Z
namespace f4m_14264db30 {
extern const char impl_Memory_Deleter_7[];
void bnet_UniquePtr_StaticCast_4(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_4(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_4(self, input, impl_Memory_Deleter_7, key, 0);
    return self;
}
}   // namespace f4m_14264db30

// @f4 0x14264ecd0
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@UEAA@XZ
namespace f4m_14264ece0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14264ece0

// @f4 0x14264ece0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocumentsFlo
namespace f4m_14264ecf0 {
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1,
// bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo>,
// bnet::ListLegalDocumentsFlow>::~CallbackBind  // src: PDB 1.10.155

namespace bnet
{
class LegalDocument;
class HttpResponseInfo;

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <class T, int N, int B, class A>
class FixedVector;
}  // namespace _impl

// Owns a heap object through its destroy function.  // src: PDB 1.10.155
template <class T>
class UniquePtr
{
public:
    T* object;               // 0x00
    void (*destroy)(void*);  // 0x08

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

// Common base of every callback.  // src: PDB 1.10.155
class BaseCallback
{
public:
    virtual ~BaseCallback()
    {
    }

    char pad08[0x10];  // 0x08
};

// A callback binding a callable to the object it was bound to.  // src: PDB 1.10.155
template <class R, class A>
class Callback : public BaseCallback
{
public:
    R payload;  // 0x18

    ~Callback();
};

template <class R, class A>
Callback<R, A>::~Callback()
{
}

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > > LegalDocsPayload;
typedef Callback<LegalDocsPayload, HttpResponseInfo> LegalDocsCallback;
}  // namespace bnet

// src: PDB 1.10.155
void bnet_CallbackBind_dtor_2(bnet::LegalDocsCallback* self)
{
    self->bnet::Callback<bnet::LegalDocsPayload, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_14264ecf0

// @f4 0x14264ed30
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14264ed40 {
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
}   // namespace f4m_14264ed40

// @f4 0x14264ed70
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLega
namespace f4m_14264ed80 {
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
}   // namespace f4m_14264ed80

// @f4 0x14264edb0
// ??1?$UniquePtr@VFileDownloader@bnet@@@bnet@@QEAA@XZ
namespace f4m_14264edc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264edc0

// @f4 0x14264edf0
// ??1ListLegalDocumentsFlow@bnet@@UEAA@XZ
namespace f4m_14264ee00 {
extern void impl_Observable_Destroy(void*);
extern void ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); __int64 field08; unsigned __int64 field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,ProducerConsumerQueue_QueueInternal_dtor);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_FUN_1425ec3a0 { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { impl_Observable_Destroy(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_ListLegalDocumentsFlow_dtor : public ImplStorage, public ObservableStorage { public: unsigned __int64 field148; CallbackHandle callback; virtual ~bnet_ListLegalDocumentsFlow_dtor(); };
// src: RTTI ListLegalDocumentsFlow destructor and its Job, IJobCollection and operation vtables, 0x14264ee00
bnet_ListLegalDocumentsFlow_dtor::~bnet_ListLegalDocumentsFlow_dtor(){ObservableStorage::field20=static_cast<unsigned __int64>(_InterlockedOr64(&this->JobStorage::field08,0));impl_Observable_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_14264ee00

// @f4 0x14264ef40
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14264ef50 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetListLegalDocumentsFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetListLegalDocumentsFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14264ef50

// @f4 0x14264efe0
// ??_GListLegalDocumentsFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14264eff0 {
void bnet_ListLegalDocumentsFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14264efe0(void* apArg1, int apArg2)
{
    bnet_ListLegalDocumentsFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14264eff0

// @f4 0x14264f010
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@UEAAXXZ
namespace f4m_14264f020 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14264f020

// @f4 0x14264f050
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocuments
namespace f4m_14264f060 {
namespace {

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr() : ptr(nullptr), deleter(nullptr) {}

    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }

    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }

    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = nullptr;
    }
};

struct HttpResponseInfo {
    uint8_t data[0x428];
};

struct FlowBaseA {
    uint64_t a;
};

struct FlowBaseB {
    uint64_t b;
};

struct ListLegalDocumentsFlow : FlowBaseA, FlowBaseB {
};

struct CallbackBind {
    void* vftable;
    uint64_t arg1;
    bool hasResult;
    uint8_t pad11[7];
    UniquePtr result;
    uint64_t arg3;
    HttpResponseInfo response;
    ListLegalDocumentsFlow* target;
    void (ListLegalDocumentsFlow::*method)(uint64_t, UniquePtr&, uint64_t, const HttpResponseInfo&);
};

} // namespace

void bnet_CallbackBind_Call_2(CallbackBind* self) {
    uint64_t arg3 = self->arg3;
    if (!self->hasResult) {
        UniquePtr tmp;
        tmp.Take(self->result);
        tmp.Reset();
    }
    UniquePtr& res = self->result;
    (self->target->*self->method)(self->arg1, res, arg3, self->response);
}
}   // namespace f4m_14264f060

// @f4 0x14264f0e0
// ?Cancel@ListLegalDocumentsFlow@bnet@@UEAAXXZ
namespace f4m_14264f0f0 {
// A block with a pointer area followed by a byte flag at offset 0x41.
struct OwnedBlockG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40;
    uint8_t flag41;
};

// Marks the block's flag at 0x41.
void bnet_ListLegalDocumentsFlow_Cancel(OwnedBlockG* self)
{
    self->flag41 = 1;
}
}   // namespace f4m_14264f0f0

// @f4 0x14264f0f0
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@X
namespace f4m_14264f100 {
class CallbackBind_14264f100;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f100Ptr
{
public:
    ~CallbackBind_14264f100Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f100* m_ptr;
    void (*m_deleter)(CallbackBind_14264f100*);
};

CallbackBind_14264f100Ptr bnet_CallbackFactory_Create(const CallbackBind_14264f100& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackBind_14264f100Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f100.
class CallbackBind_14264f100
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x14264f100
bnet_UniquePtr_dtor_4 CallbackBind_14264f100::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14264f100

// @f4 0x14264f150
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocument
namespace f4m_14264f160 {
class CallbackBind_14264f160;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f160Ptr
{
public:
    ~CallbackBind_14264f160Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f160* m_ptr;
    void (*m_deleter)(CallbackBind_14264f160*);
};

CallbackBind_14264f160Ptr bnet_CallbackFactory_Create_3(const CallbackBind_14264f160& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_2(CallbackBind_14264f160Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f160.
class CallbackBind_14264f160
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PDB 1.10.155 0x14264f160
bnet_UniquePtr_dtor_5 CallbackBind_14264f160::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14264f160

// @f4 0x14264f1b0
// ?DoIsCompleted@ListLegalDocumentsFlow@bnet@@MEBA_NXZ
namespace f4m_14264f1c0 {
extern "C" bool detail_Composite_DoIsCompleted(void* obj);

namespace bnet
{
    class ListLegalDocumentsFlow
    {
    public:
        bool DoIsCompleted();

        uint8_t unk000[0x170];
        std::atomic<long long> pending;
    };
}

// src: PDB 1.10.155  bnet::ListLegalDocumentsFlow::DoIsCompleted
bool bnet::ListLegalDocumentsFlow::DoIsCompleted()
{
    if (detail_Composite_DoIsCompleted(this))
    {
        long long value = pending.load();
        if (value == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_14264f1c0

// @f4 0x14264f200
// ?DoPump@ListLegalDocumentsFlow@bnet@@MEAAXXZ
namespace f4m_14264f210 {
extern "C" {
    void bnet_Job_Abort(void* self);
    void bnet_Sequence_DoPump(void* self);
}

struct TargetObject {
    uint8_t unk000[0x161];
    uint8_t flag_161;
};

void bnet_ListLegalDocumentsFlow_DoPump(TargetObject* self) {
    if (self->flag_161 != 0) {
        bnet_Job_Abort(self);
    }
    bnet_Sequence_DoPump(self);
}
}   // namespace f4m_14264f210

// @f4 0x14264f240
// ?GetProgress@ListLegalDocumentsFlow@bnet@@UEBAMXZ
namespace f4m_14264f250 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142cc01d4;

struct VTable_14264f250 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*unk28)(void*);
};

struct Obj_14264f250 {
    uint8_t unk00[0x44];
    float unk44;
};

extern "C" float bnet_ListLegalDocumentsFlow_GetProgress(Obj_14264f250* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    VTable_14264f250* vtbl = *reinterpret_cast<VTable_14264f250**>(base);
    if (vtbl->unk28(base)) {
        return DAT_142c48d60;
    }
    float value = self->unk44;
    float limit = DAT_142cc01d4;
    if (value > limit) {
        value = limit;
    }
    return value;
}
}   // namespace f4m_14264f250

// @f4 0x14264f2a0
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2
namespace f4m_14264f2b0 {
class CallbackBind_14264f2b0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f2b0Ptr
{
public:
    ~CallbackBind_14264f2b0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f2b0* m_ptr;
    void (*m_deleter)(CallbackBind_14264f2b0*);
};

CallbackBind_14264f2b0Ptr bnet_CallbackFactory_Create_2(CallbackBind_14264f2b0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackBind_14264f2b0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f2b0.
class CallbackBind_14264f2b0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x14264f2b0
bnet_UniquePtr_dtor_4 CallbackBind_14264f2b0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14264f2b0

// @f4 0x14264f300
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VListLegalDocume
namespace f4m_14264f310 {
class CallbackBind_14264f310;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f310Ptr
{
public:
    ~CallbackBind_14264f310Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f310* m_ptr;
    void (*m_deleter)(CallbackBind_14264f310*);
};

CallbackBind_14264f310Ptr bnet_CallbackFactory_Create_4(CallbackBind_14264f310& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_2(CallbackBind_14264f310Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f310.
class CallbackBind_14264f310
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PDB 1.10.155 0x14264f310
bnet_UniquePtr_dtor_5 CallbackBind_14264f310::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_14264f310

// @f4 0x14264f360
// ?OnCompletion@ListLegalDocumentsFlow@bnet@@AEAAXXZ
namespace f4m_14264f370 {
extern "C" {
    extern void* bnet_Logger_s_logFct;
    extern int32_t bnet_Logger_s_minSeverity;
    extern int32_t bnet_Logger_s_maxDetail;
    extern const char DAT_143059aa0[];
    void bnet_Logger_Log(int32_t level, const char* msg);
}

struct TargetObj {
    virtual void v0();
    virtual void v1();
};

struct Guard {
    TargetObj* obj;
    void (*cleanup)(TargetObj*);

    ~Guard() {
        if (cleanup) {
            cleanup(obj);
        }
    }
};

Guard impl_UniquePtrFactory_StaticCast_3(void** ptr);

struct HandlerInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(const Guard* guard);
};

struct StreamProcessor {
    uint8_t pad00[0x148];
    HandlerInterface* handler;
    void* target;
    uint8_t pad158[0x09];
    uint8_t flag161;

    void Invoke(const Guard& guard) {
        if (handler) {
            handler->v3(&guard);
        } else {
            guard.obj->v1();
        }
    }

    void DispatchOrClose();
};

// src: reasoned name 0x14264f370
void StreamProcessor::DispatchOrClose() {
    if (!target) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(5, DAT_143059aa0);
        }
        return;
    }

    if (flag161) {
        *reinterpret_cast<uint64_t*>(static_cast<char*>(target) + 0x28) = 0x3000000000008ULL;
    }

    Invoke(impl_UniquePtrFactory_StaticCast_3(&target));
}
}   // namespace f4m_14264f370

// @f4 0x14264f410
// ?OnLegalDocumentsDownloaded@ListLegalDocumentsFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14264f420 {
// src: PDB 1.10.155  bnet::ListLegalDocumentsFlow::OnLegalDocumentsDownloaded

extern "C" {
    void bnet_Job_Abort(void* self);
    void bnet_Callback_SetStatus(void* self, void* arg);
    extern float DAT_142c4b1ec;
    extern float DAT_142c4b1a0;
    extern float DAT_142c48d60;
}

struct StreamProcessor {
    void DispatchOrClose();
};

struct DownloadState {
    char pad00[0x18];
    unsigned __int64 count;
};

struct FlowContext {
    char pad00[0x10];
    DownloadState* state;
    char pad20[0x08];
    void* field28;
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3();
};

struct ListLegalDocumentsFlow {
    char pad00[0x150];
    FlowContext* context;
    char pad158[0x0c];
    float progress;
    char pad168[0x08];
    std::atomic<unsigned __int64> refs;
};

static inline void release_refs(ListLegalDocumentsFlow* self)
{
    _InterlockedOr64((__int64*)&self->refs, 0);
    unsigned __int64 v = self->refs.load();
    if (v == 1)
        ((StreamProcessor*)self)->DispatchOrClose();
    _InterlockedExchangeAdd64((__int64*)&self->refs, -1);
}

extern "C" void OnLegalDocumentsDownloaded(ListLegalDocumentsFlow* self,
                                           unsigned __int64 arg2,
                                           void* arg3,
                                           void* response,
                                           void* stackArg)
{
    if (!response) {
        DownloadState* state = self->context->state;
        unsigned __int64 total = state->count;
        unsigned __int64 refs = self->refs.load();
        if (--refs != 0)
            self->progress = DAT_142c48d60 - float(refs) / float(total) * DAT_142c4b1a0;
        else
            self->progress = 1.0f;
    } else {
        FlowContext* ctx = self->context;
        if (ctx) {
            if (!ctx->slot3()) {
                self->context->field28 = response;
                bnet_Callback_SetStatus(self->context, stackArg);
            }
        }
        bnet_Job_Abort(self);
    }
    release_refs(self);
}
}   // namespace f4m_14264f420

// @f4 0x14264f7e0
// ?SetStatus@?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXAEBVHttpResponseInfo@2@@Z
namespace f4m_14264f7f0 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void detail_FixedString_Append(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        detail_FixedString_Append(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_14264f7f0

// @f4 0x14264f960
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VListLegalDocumentsFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14264f970 {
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
}   // namespace f4m_14264f970

// @f4 0x14264f9a0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VList
namespace f4m_14264f9b0 {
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
}   // namespace f4m_14264f9b0

// @f4 0x14264f9e0
// ?reset@?$UniquePtr@VFileDownloader@bnet@@@bnet@@QEAAXXZ
namespace f4m_14264f9f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264f9f0
