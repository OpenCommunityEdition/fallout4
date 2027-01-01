#include "f4_common.h"
#include <vector>
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <xutility>
#include <algorithm>
#include <xmemory>
#include <intrin.h>
#include <cstring>
#include <type_traits>
#include <cstdint>

// @f4 0x142686a60
// ??$?0PEBQEBD@?$FixedVector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$03$00V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@
namespace f4m_142686a70 {
// src: PC_PDB_2019 0x142686a70
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_142686a70 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_142686a70(void* apFirst, void* apLast);
};

void impl_FixedVector_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_142686a70::FixedVectorImpl_142686a70(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_assign(this, apFirst, apLast);
}
}   // namespace f4m_142686a70

// @f4 0x142686ac0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@b
namespace f4m_142686ad0 {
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
}   // namespace f4m_142686ad0

// @f4 0x142686af0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@b
namespace f4m_142686b00 {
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
    class UgcMtxPurchaseFlow;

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
    typedef CallbackBind<HttpResponseCallback, UgcMtxPurchaseFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_142686b00
{
    ~CallbackHandle_142686b00();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_142686b00 impl_UniquePtrFactory_Create(bnet::HttpResponseCallback* callback);

// Copies a bound UgcMtxPurchaseFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_142686b00 bnet_CallbackFactory_Create(const bnet::ChunkedUploadCallback& callback)
{
    return impl_UniquePtrFactory_Create(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_142686b00

// @f4 0x142686bb0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet
namespace f4m_142686bc0 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142686bc0

// @f4 0x142686be0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Ca
namespace f4m_142686bf0 {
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
}   // namespace f4m_142686bf0

// @f4 0x142686c10
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Ca
namespace f4m_142686c20 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142686c20

// @f4 0x142686c40
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callb
namespace f4m_142686c50 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142686c50

// @f4 0x142686c90
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_142686ca0 {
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
}   // namespace f4m_142686ca0

// @f4 0x142686cc0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callbac
namespace f4m_142686cd0 {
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
}   // namespace f4m_142686cd0

// @f4 0x142686cf0
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespon
namespace f4m_142686d00 {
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
}   // namespace f4m_142686d00

// @f4 0x142686d20
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callba
namespace f4m_142686d30 {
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
}   // namespace f4m_142686d30

// @f4 0x142686d70
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResp
namespace f4m_142686d80 {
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
class UgcMtxPurchaseFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::UgcMtxPurchaseFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_4(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_142686d80

// @f4 0x142686e10
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_142686e20 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143068930[];
}

struct _142686e20_Sub1 {
    uint64_t m00;
    _142686e20_Sub1() : m00((uint64_t)-1) {}
};

struct _142686e20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142686e20_Sub2() : m00(0), m08(0) {}
};

struct _142686e20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142686e20_Sub1 s1;
    uint8_t pad28[8];
    _142686e20_Sub2 s2;
    uint8_t pad40[0x200];
    _142686e20_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142686e20_Base(_142686e20_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142686e20_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142686e20_CallbackBind : public _142686e20_Base {
    _142686e20_Tail tail;

    _142686e20_CallbackBind(_142686e20_CallbackBind& o)
        : _142686e20_Base(o)
    {
        vtbl = DAT_143068930;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142686e20_CallbackBind* Clone_142686e20();
};

_142686e20_CallbackBind* _142686e20_CallbackBind::Clone_142686e20() {
    return new _142686e20_CallbackBind(*this);
}
}   // namespace f4m_142686e20

// @f4 0x142686ec0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Call
namespace f4m_142686ed0 {
extern "C" {
extern char DAT_143048460[];
extern char DAT_1430688f8[];
extern void* (*impl_Memory_s_allocator)(size_t);
}

void* operator new(size_t size) { return impl_Memory_s_allocator(size); }

struct CallbackObject {
    void* vtable;
    void* callback;
    bool done;
    uint8_t unk011;
    uint8_t unk012;
    uint8_t unk013;
    uint8_t unk014;
    uint8_t unk015;
    uint8_t unk016;
    uint8_t unk017;
    void* field018;
    void* field020;
    void* field028;
    struct Sentinel { int64_t value; Sentinel() : value(-1) {} };
    Sentinel sequence;
    uint64_t unk038;
    void* field040;
    bool field048;
    uint8_t unk049;
    uint8_t unk04a;
    uint8_t unk04b;
    uint8_t unk04c;
    uint8_t unk04d;
    uint8_t unk04e;
    uint8_t unk04f;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    void* field250;
    bool field258;
    uint8_t unk259;
    uint8_t unk25a;
    uint8_t unk25b;
    uint8_t unk25c;
    uint8_t unk25d;
    uint8_t unk25e;
    uint8_t unk25f;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;

    CallbackObject(const CallbackObject& other)
        : vtable((void*)DAT_143048460), callback(other.callback), done(other.done),
          field018(0), field020(0), field028(0), field040(0),
          field048(0), field250(0), field258(0) {}
};

struct BoundBase : CallbackObject {
    BoundBase(const CallbackObject& other, void* vt) : CallbackObject(other)
    {
        vtable = vt;
    }
};

struct BoundCallback : BoundBase {
    void* owner;
    void* context;
    void* state;

    BoundCallback(const BoundCallback& other)
        : BoundBase(other, (void*)DAT_1430688f8), owner(other.owner), context(other.context), state(other.state) {}
};

// Copies the bound purchase callback into a freshly allocated instance.
// src: RTTI (CallbackBind<Callback<UniquePtr<PurchaseResult>>, UgcMtxPurchaseFlow> vtable)
BoundCallback* CloneBoundPurchaseCallback(const BoundCallback* source)
{
    return new BoundCallback(*source);
}
}   // namespace f4m_142686ed0

// @f4 0x142686f70
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callbac
namespace f4m_142686f80 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143048460[];
    extern void* DAT_1430688f8[];
}

struct _142686f80_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142686f80_MovePair(_142686f80_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142686f80_Sub1 {
    uint64_t m00;
    _142686f80_Sub1() : m00((uint64_t)-1) {}
};

struct _142686f80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142686f80_Sub2() : m00(0), m08(0) {}
};

struct _142686f80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142686f80_MovePair mp;
    uint64_t p28;
    _142686f80_Sub1 s1;
    uint8_t pad38[8];
    _142686f80_Sub2 s2;
    uint8_t pad50[0x200];
    _142686f80_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142686f80_Base(_142686f80_Base& o)
        : vtbl(DAT_143048460), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142686f80_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142686f80_CallbackBind : public _142686f80_Base {
    _142686f80_Tail tail;

    _142686f80_CallbackBind(_142686f80_CallbackBind& o)
        : _142686f80_Base(o)
    {
        vtbl = DAT_1430688f8;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142686f80_CallbackBind* MoveClone();
};

_142686f80_CallbackBind* _142686f80_CallbackBind::MoveClone() {
    return new _142686f80_CallbackBind(*this);
}
}   // namespace f4m_142686f80

// @f4 0x142687030
// ??$New@VPurchaseRequest@Wallet@VCCS@bnet@@AEBVUser@4@AEBVGlobalInfo@4@AEAW4Id@Price@34@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgc
namespace f4m_142687040 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace Wallet_PurchaseRequest_ctor {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// impl_Memory_New_5: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1426110b0 (identical allocation/EH frame and
// disassembly); the third parameter points to an int read into the ctor's arg.
void* impl_Memory_New_5(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (impl_Memory_s_allocator(0x22668)) Wallet_PurchaseRequest_ctor::Obj(a1, a2, *a3, a4);
}
}   // namespace f4m_142687040

// @f4 0x1426870b0
// ??$New@VRefreshEntitlementRequest@Ugc@bnet@@AEAVInternalUser@3@AEAVGlobalInfo@3@V?$ArrayView@PEBD@3@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@
namespace f4m_1426870c0 {
extern void* (*impl_Memory_s_allocator)(size_t size);

struct Pair16
{
    void* a;
    void* b;
};

class Object_FUN_14263fab0
{
public:
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    Object_FUN_14263fab0(void* p1, void* p2, Pair16 p3, void* p4);
    char data[0x22668];
};

Object_FUN_14263fab0* impl_Memory_New_6(void* p1, void* p2, const Pair16& p3, void* p4)
{
    void* memory = impl_Memory_s_allocator(sizeof(Object_FUN_14263fab0));
    return new (memory) Object_FUN_14263fab0(p1, p2, p3, p4);
}
}   // namespace f4m_1426870c0

// @f4 0x142687140
// ??$PlacementDelete@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_142687150 {
struct OwnedBlock_142687150
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void impl_Memory_PlacementDelete(OwnedBlock_142687150* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142687150

// @f4 0x142687190
// ??$PlacementNew@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@AEBQEBD@Memory@_impl@bnet@@SAPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@12@PEAXAEBQEBD@Z
namespace f4m_1426871a0 {
struct CharVec_1426871a0 {
    char* first;
    char* last;
    char* end;

    CharVec_1426871a0() : first(0), last(0), end(0) {}
    ~CharVec_1426871a0();
    void clear() { last = first; }
};

template <class T, int N>
class FixedString_1426871a0;

void detail_FixedString_Append(FixedString_1426871a0<char, 128>* self, const char* str);

template <class T, int N>
class FixedString_1426871a0 {
public:
    FixedString_1426871a0(const T* str)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        detail_FixedString_Append(this, str);
    }

    CharVec_1426871a0 vec;
    unsigned long long length;
    T buffer[N];
};

typedef FixedString_1426871a0<char, 128> FixedStringA_1426871a0;

FixedStringA_1426871a0* impl_Memory_PlacementNew(void* mem, const char** str)
{
    return new (mem) FixedStringA_1426871a0(*str);
}
}   // namespace f4m_1426871a0

// @f4 0x1426871f0
// ??$PlacementNew@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@Memory@_impl@bnet@@SAPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@12@PEAX$$QEAV312@@Z
namespace f4m_142687200 {
// A bnet fixed-buffer string; its move constructor is detail_FixedString_ctor.
struct FixedString_142687200;

FixedString_142687200* detail_FixedString_ctor(FixedString_142687200* a_this, FixedString_142687200& a_source);

struct FixedString_142687200 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_142687200(FixedString_142687200&& a_source) { detail_FixedString_ctor(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString_142687200* impl_Memory_PlacementNew_2(void* a_memory, FixedString_142687200&& a_source)
{
    return new (a_memory) FixedString_142687200(static_cast<FixedString_142687200&&>(a_source));
}
}   // namespace f4m_142687200

// @f4 0x142687230
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@2@@?$UniquePtr@V?$Callbac
namespace f4m_142687240 {
namespace bnet {

class BaseTarget_142687240 {};
class DerivedSource_142687240 : public BaseTarget_142687240 {};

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
bnet::UniquePtr<bnet::BaseTarget_142687240> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142687240>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142687240*))
{
    bnet::UniquePtr<bnet::DerivedSource_142687240> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142687240>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142687240>(static_cast<bnet::BaseTarget_142687240*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142687240

// @f4 0x142687260
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@2@@UniquePtrFactory@_impl
namespace f4m_142687270 {
extern const char impl_Memory_Deleter_3[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_3, key, 0);
    return self;
}
}   // namespace f4m_142687270

// @f4 0x142687290
// ??$StaticCast@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpRespon
namespace f4m_1426872a0 {
// src: PDB 1.10.155
namespace bnet {
namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}
class HttpResponseInfo;
class UgcMtxPurchaseFlow;
template <class Result, class Info> class Callback {};
template <class Base, class Owner> class CallbackBind : public Base {};
template <class T> class UniquePtr;

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseCallback;
typedef CallbackBind<PurchaseCallback, UgcMtxPurchaseFlow> BoundCallback;

// src: reasoned specialization of UniquePtr<PurchaseCallback>.
// The out-of-line destructor is identified by its function placeholder.
class PurchaseCallbackPtr_dtor_FUN_1425d3b30 {
public:
    PurchaseCallbackPtr_dtor_FUN_1425d3b30(PurchaseCallback* object, void (*destroy)(PurchaseCallback*)) : ptr(object), deleter(destroy) {}
    PurchaseCallback* ptr;
    void (*deleter)(PurchaseCallback*);

    ~PurchaseCallbackPtr_dtor_FUN_1425d3b30();
};
typedef PurchaseCallbackPtr_dtor_FUN_1425d3b30 PurchaseCallbackPtr;

template <>
class UniquePtr<BoundCallback> {
public:
    __forceinline explicit UniquePtr(UniquePtr&& other) : ptr(other.ptr), deleter(other.deleter) { other.ptr = 0; }
    BoundCallback* Release()
    {
        BoundCallback* object = ptr;
        ptr = 0;
        return object;
    }
    BoundCallback* ptr;
    void (*deleter)(BoundCallback*);

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    static PurchaseCallbackPtr StaticCast(UniquePtr&& src, void (*deleter)(PurchaseCallback*));
};

// src: PDB 1.10.155
PurchaseCallbackPtr UniquePtr<BoundCallback>::StaticCast(UniquePtr&& src,
                                                        void (*deleter)(PurchaseCallback*)) {
    UniquePtr owner(static_cast<UniquePtr&&>(src));
    return PurchaseCallbackPtr(owner.Release(), deleter);
}
}
}   // namespace f4m_1426872a0

// @f4 0x1426872c0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpRespon
namespace f4m_1426872d0 {
struct Request1426872d0;
// The completion callback.
void impl_Memory_Deleter_4(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request1426872d0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426872d0 {
    Request1426872d0* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_4 as its callback.
Request1426872d0* Request1426872d0::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_4, context, 0);
    return this;
}
}   // namespace f4m_1426872d0

// @f4 0x142687470
// ??$_Fn@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@23@@_Alloc_destroy@std@@SAXHAEAV?$St
namespace f4m_142687480 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void std_Alloc_destroy_Fn(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_142687480

// @f4 0x1426874a0
// ??$_Fn@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@23@AEBQEBD@_Alloc_construct@std@@SAX
namespace f4m_1426874b0 {

extern void detail_FixedString_Append(void* object, void* value);

struct TextStorage {
    TextStorage() : first(0), last(0), end(0) {}
    ~TextStorage();

    char* first;
    char* last;
    char* end;
};

struct Text_1426874b0 {
    Text_1426874b0(void* value)
    {
        length = 0;
        local[0] = 0;
        storage.last = storage.first;
        detail_FixedString_Append(this, value);
    }

    TextStorage storage;
    size_t length;
    char local[8];
};

void std_Alloc_construct_Fn(void* a1, void* a2, void* dest, void* src)
{
    ::new (dest) Text_1426874b0(*(void**)src);
}

}   // namespace f4m_1426874b0

// @f4 0x1426874f0
// ??$_Fn@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@23@V423@@_Alloc_construct@std@@SAXHA
namespace f4m_142687500 {
// A bnet fixed-buffer string; its move constructor is detail_FixedString_ctor.
struct FixedString_142687200;

FixedString_142687200* detail_FixedString_ctor(FixedString_142687200* a_this, FixedString_142687200& a_source);

struct FixedString_142687200 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_142687200(FixedString_142687200&& a_source) { detail_FixedString_ctor(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator_142687500
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_2(std::_Wrap_int, StringAllocator_142687500&, FixedString_142687200* a_where, FixedString_142687200&& a_value)
{
    ::new (static_cast<void*>(a_where)) FixedString_142687200(std::forward<FixedString_142687200>(a_value));
}
}   // namespace f4m_142687500

// @f4 0x142687520
// ??$_Insert@PEBQEBD@?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAXV
namespace f4m_142687530 {
// 64-byte element stored by the vector this insert works on.
struct Element64
{
    void* value[8];
};

// Iterator category of the inserted range; it carries no state.
struct ForwardTag
{
};

// Position handed to the insert; it holds the element to insert in front of.
struct ConstIterator
{
    Element64* target;
};

// Allocator handed to the element copy helpers; it carries no state, so its
// temporary is a single byte that nothing writes.
struct ElementAlloc
{
};

extern unsigned __int64 impl_Memory_s_allocator;
extern unsigned __int64 DAT_1465a34c0;
extern const char DAT_142c67f50[];

struct Element64Vector;

Element64* std_Uninit_move(Element64* first, Element64* last, Element64* dest,
                         ElementAlloc* alloc, void* reserved, ElementAlloc tag);
Element64* std_Uninit_copy(char** first, char** last, Element64* dest,
                         ElementAlloc* alloc, ElementAlloc tag);
void std_Rotate(Element64* first, Element64* mid, Element64* last,
                   __int64* distance, Element64* value);
void std_vector_Destroy(Element64Vector* owner, Element64* first, Element64* last);

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    unsigned __int64 size() const
    {
        return last - first;
    }

    unsigned __int64 capacity() const
    {
        return end - first;
    }

    unsigned __int64 unused() const
    {
        return end - last;
    }

    unsigned __int64 maxSize() const
    {
        return (unsigned __int64)-1 / sizeof(Element64);
    }

    unsigned __int64 growTo(unsigned __int64 count) const
    {
        unsigned __int64 cap = capacity();

        cap = maxSize() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count)
            cap = count;
        return cap;
    }

    Element64* allocate(unsigned __int64 count) const
    {
        return (Element64*)((void* (*)(unsigned __int64))impl_Memory_s_allocator)(count * sizeof(Element64));
    }

    void deallocate(Element64* block) const
    {
        ((void (*)(Element64*))DAT_1465a34c0)(block);
    }

    Element64* moveRange(Element64* from, Element64* to, Element64* dest, ElementAlloc* alloc) const
    {
        return std_Uninit_move(from, to, dest, alloc, 0, *alloc);
    }

    Element64* copyRange(char** from, char** to, Element64* dest, ElementAlloc* alloc) const
    {
        return std_Uninit_copy(from, to, dest, alloc, *alloc);
    }

    void std_vector_Insert(ConstIterator where, char** from, char** to, ForwardTag tag);
};

// Inserts the pointers of [from, to) in front of where.  The elements they name
// are appended past the end and rotated into place when the spare capacity is
// enough, otherwise a bigger block is built and the old one released.
// src: PDB 1.10.155
void Element64Vector::std_vector_Insert(ConstIterator where, char** from, char** to, ForwardTag tag)
{
    unsigned __int64 count = to - from;
    ElementAlloc alloc;

    if (count == 0)
        return;

    if (unused() < count)
    {
        if (maxSize() - size() < count)
            std::_Xlength_error(DAT_142c67f50);

        unsigned __int64 newCapacity = growTo(size() + count);
        Element64* newvec = allocate(newCapacity);
        Element64* pos = newvec;

        try
        {
            pos = moveRange(first, where.target, newvec, &alloc);
            pos = copyRange(from, to, pos, &alloc);
            moveRange(where.target, last, pos, &alloc);
        }
        catch (...)
        {
            std_vector_Destroy(this, newvec, pos);
            deallocate(newvec);
            throw;
        }

        count += size();
        if (first != 0)
        {
            std_vector_Destroy(this, first, last);
            deallocate(first);
        }

        end = newvec + newCapacity;
        last = newvec + count;
        first = newvec;
    }
    else
    {
        copyRange(from, to, last, &alloc);

        Element64* newLast = last + count;
        if (where.target != last && last != newLast)
            std_Rotate(where.target, last, newLast, 0, 0);
        last += count;
    }
}
}   // namespace f4m_142687530

// @f4 0x142687860
// ??$_Rotate@PEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00Urandom_access_iterator_tag@0@@Z
namespace f4m_142687870 {
void std_Rotate(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_2(void* apA, void* apB, void* apC)
{
	std_Rotate(apA, apB, apC, 0, 0);
}
}   // namespace f4m_142687870

// @f4 0x142687880
// ??$_Rotate@PEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00PEA_J0@Z
namespace f4m_142687890 {
namespace stub64 {
struct Elem64 { char data[64]; };
}
void std_swap(stub64::Elem64* a, stub64::Elem64* b);
namespace stub64 {
inline void swap(Elem64& a, Elem64& b) { std_swap(&a, &b); }
}

// src: PC_PDB_2019 0x142687890
template void std::_Rotate<stub64::Elem64*, __int64, stub64::Elem64>(stub64::Elem64*, stub64::Elem64*, stub64::Elem64*, __int64*, stub64::Elem64*);
}   // namespace f4m_142687890

// @f4 0x142687960
// ??$_Ucopy@PEBQEBD@?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAPEA
namespace f4m_142687970 {
struct Element_142687970;

// The vector's allocator (empty, returned by value) and the iterator-category tag (empty, passed by value).
struct ElementAllocator_142687970
{
};

struct NonscalarTag_142687970
{
};

inline NonscalarTag_142687970 PointerCategory_142687970(Element_142687970*, Element_142687970*)
{
	NonscalarTag_142687970 category;
	return category;
}

Element_142687970* std_Uninit_copy(Element_142687970* a_first, Element_142687970* a_last, Element_142687970* a_dest,
	ElementAllocator_142687970& a_allocator, NonscalarTag_142687970 a_tag);

// A vector of elements (VC2012 std::vector shape): copies a range into raw storage.
struct ElementVector_142687970
{
	Element_142687970* m_first;
	Element_142687970* m_last;
	Element_142687970* m_end;

	ElementAllocator_142687970 GetAllocator() const { return ElementAllocator_142687970(); }

	Element_142687970* std_vector_Ucopy(Element_142687970* a_first, Element_142687970* a_last, Element_142687970* a_dest);
};

// Copies [a_first, a_last) into the uninitialised storage at a_dest with the vector's allocator (the shape of
// std::vector::_Ucopy) and returns the end of the copy.
Element_142687970* ElementVector_142687970::std_vector_Ucopy(Element_142687970* a_first, Element_142687970* a_last,
	Element_142687970* a_dest)
{
	ElementAllocator_142687970 allocator = GetAllocator();
	return std_Uninit_copy(a_first, a_last, a_dest, allocator, PointerCategory_142687970(a_first, a_dest));
}
}   // namespace f4m_142687970

// @f4 0x142687990
// ??$_Umove@PEAPEBD@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@IEAAPEAPEBDPEAPEBD00@Z
namespace f4m_1426879a0 {
extern __int64 std_Uninit_move_2(char** first, char** last, char** dest,
                             void* alloc, char** constructed,
                             std::_Nonscalar_ptr_iterator_tag scalarTag);

// Moves a null-terminated range of pointers to uninitialized storage.
// The wrapped allocator handed along keeps no per-instance state, so its
// temporary starts uninitialized; the scalar path is reported with no
// pre-constructed element.  // src: reasoned
__int64 std_vector_Umove(__int64 context, char** first, char** last, char** dest)
{
    char wrapState[16];
    return std_Uninit_move_2(first, last, dest, wrapState, (char**)0,
                         std::_Nonscalar_ptr_iterator_tag());
}
}   // namespace f4m_1426879a0

// @f4 0x1426879c0
// ??$_Umove@PEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$
namespace f4m_1426879d0 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_2(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426879d0

// @f4 0x142687a10
// ??$_Uninit_copy@PEBQEBDPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@YAPEAV?$
namespace f4m_142687a20 {
namespace bnet
{
    enum LoggerSeverity
    {
        kSeverityError = 4
    };

    class BdkMemoryLogT;

    struct Logger
    {
        template <class T>
        static void Log(LoggerSeverity a_severity, const char* a_tag, ...);
    };
}

struct LoggerState_142687a20
{
    int unk00;
    int unk04;
};

extern void* bnet_Logger_s_logFct;
extern const char DAT_1430383c0[];
extern LoggerState_142687a20 bnet_Logger_s_minSeverity;
unsigned long long impl_StringUtil_CodePointLength(const char* a_text);
extern "C" void std_Wrap_alloc_destroy(void* alloc, void* elem);

struct Vec_142687a20
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;

    Vec_142687a20() : unk00(0), unk08(0), unk10(0) {}
    ~Vec_142687a20();
    void clear() { unk08 = unk00; }
};

struct DynFixedString_142689220
{
    DynFixedString_142689220(const char* a_text) : vec(), len(0)
    {
        unk20 = 0;
        vec.clear();
        if (a_text == 0) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity.unk00 <= 4 && bnet_Logger_s_minSeverity.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(a_text, impl_StringUtil_CodePointLength(a_text));
        }
    }

    void Append(const char* a_text, unsigned long long a_size);

    Vec_142687a20 vec;
    unsigned long long len;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned int unk24;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

struct Allocator_142687a20
{
    void destroy(DynFixedString_142689220* a_string) { std_Wrap_alloc_destroy(this, a_string); }
};

DynFixedString_142689220* std_Uninit_copy(const char* const* first, const char* const* last, DynFixedString_142689220* output, Allocator_142687a20& a_alloc)
{
    DynFixedString_142689220* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) DynFixedString_142689220(*first);
    } catch (...) {
        for (; next != output; ++next)
            a_alloc.destroy(next);
        throw;
    }
    return output;
}
}   // namespace f4m_142687a20

// @f4 0x142687ae0
// ??$_Uninit_move@PEAPEBDPEAPEBDV?$StdAllocator@PEBD@_impl@bnet@@PEBD@std@@YAPEAPEBDPEAPEBD00AEAU?$_Wrap_alloc@V?$StdAllocator@PEBD@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_142687af0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_2(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_142687af0

// @f4 0x142687b20
// ??$_Uninit_move@PEAPEBDPEAPEBDV?$StdAllocator@PEBD@_impl@bnet@@PEBD@std@@YAPEAPEBDPEAPEBD00AEAU?$_Wrap_alloc@V?$StdAllocator@PEBD@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_142687b30 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142687b30(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142687b30

// @f4 0x142687b40
// ??$_Uninit_move@PEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YA
namespace f4m_142687b50 {
// src: shared symbol map (move constructor)
class FixedStringMove_1426885f0
{
public:
    FixedStringMove_1426885f0(FixedStringMove_1426885f0&& other);

private:
    uint64_t storage[8];
};

typedef FixedStringMove_1426885f0 FixedString;

struct StringRangeAllocator_142687b50;
void std_Wrap_alloc_destroy(StringRangeAllocator_142687b50* allocator, FixedString* value);

inline void ConstructMovedString(FixedString* where, FixedString&& value)
{
    ::new (static_cast<void*>(where)) FixedString(static_cast<FixedString&&>(value));
}

// Move-constructs a range, rolling back the constructed prefix if a move throws.
FixedString* std_Uninit_move(FixedString* first, FixedString* last, FixedString* dest,
                           StringRangeAllocator_142687b50& allocator)
{
    FixedString* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            ConstructMovedString(dest, static_cast<FixedString&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy(&allocator, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_142687b50

// @f4 0x142687ba0
// ??$_Uninitialized_copy@PEBQEBDPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bn
namespace f4m_142687bb0 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_142687bb0

// @f4 0x142687bc0
// ??$_Uninitialized_move@PEAPEBDPEAPEBDU?$_Wrap_alloc@V?$StdAllocator@PEBD@_impl@bnet@@@std@@@std@@YAPEAPEBDPEAPEBD00AEAU?$_Wrap_alloc@V?$StdAllocator@PEBD@_impl@bnet@@@0@@Z
namespace f4m_142687bd0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142687bd0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142687bd0

// @f4 0x142687be0
// ??$_Uninitialized_move@PEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@b
namespace f4m_142687bf0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142687bf0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142687bf0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142687bf0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142687bf0

// @f4 0x142687c30
// ??$assign@PEBQEBD@?$FixedVector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$03$00V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_
namespace f4m_142687c40 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {

namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char DAT_1430383c0[];   // the library's log category

unsigned __int64 impl_StringUtil_CodePointLength(const char* apText);   // std::char_traits<char>::length

// The map's DynFixedString_142689220: a FixedString of 32 characters.
class DynFixedString_142689220 {
public:
    DynFixedString_142689220(const char* apText) : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
        Append(apText);
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    void Append(const char* apText)
    {
        if (!apText) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= bnet::kLoggerSeverity_Error && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(apText, impl_StringUtil_CodePointLength(apText));
        }
    }
    void Append(const char* apText, unsigned __int64 auiLength);

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0x20];
};

typedef std::vector<DynFixedString_142689220, bnet::_impl::StdAllocator<DynFixedString_142689220> > StringVector_142687c40;

// A FixedVector of four fixed strings: the heap vector, the count and the strings in place.
struct StringArray_142687c40 {
    bool IsUsingStaticBuffer() const { return &*kHeap.begin() == &*kHeap.end(); }

    StringVector_142687c40 kHeap;
    unsigned __int64 uiCount;
    DynFixedString_142689220 acStatic[4];
};

void impl_FixedVector_ClearStaticBuffer(StringArray_142687c40* apArray);                                         // destroys the strings in place
void std_vector_clear(StringVector_142687c40* apHeap);                                         // the heap vector's clear
void std_vector_Insert(StringVector_142687c40* apHeap, DynFixedString_142689220* apWhere, const char* const* apFirst,
    const char* const* apLast, std::random_access_iterator_tag);                            // the heap vector's range insert

// src: reasoned name 0x142687c40: FixedVector<FixedString<32>, 4>::assign over a range of C strings.
void impl_FixedVector_assign(StringArray_142687c40* apArray, const char* const* apFirst, const char* const* apLast)
{
    if (apArray->IsUsingStaticBuffer())
        impl_FixedVector_ClearStaticBuffer(apArray);
    else
        std_vector_clear(&apArray->kHeap);
    apArray->uiCount = 0;

    const unsigned __int64 uiCount = apLast - apFirst;
    if (uiCount > (!apArray->kHeap.empty() ? apArray->kHeap.capacity() : 4)) {
        std_vector_clear(&apArray->kHeap);
        std_vector_Insert(&apArray->kHeap, &*apArray->kHeap.begin(), apFirst, apLast, std::_Iter_cat(apFirst));
    } else if (uiCount != 0) {
        DynFixedString_142689220* pString = apArray->acStatic;
        unsigned __int64 i = uiCount;
        while (i != 0) {
            std::_Construct(pString, *apFirst);
            ++pString;
            ++apFirst;
            --i;
        }
    }
    apArray->uiCount = uiCount;
}
}   // namespace f4m_142687c40

// @f4 0x142687d90
// ??$assign@PEBQEBD@?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAXPE
namespace f4m_142687da0 {
struct Element64;
struct ForwardTag
{
};

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    void std_vector_clear();
    void std_vector_Insert(Element64* where, const void* from, const void* to, ForwardTag tag);
    void std_vector_assign(const void* from, const void* to);
};

void Element64Vector::std_vector_assign(const void* from, const void* to)
{
    std_vector_clear();
    ForwardTag tag;
    std_vector_Insert(first, from, to, tag);
}
}   // namespace f4m_142687da0

// @f4 0x142687e00
// ??$construct@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@AEBQEBD@?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bn
namespace f4m_142687e10 {
namespace bnet
{
namespace _impl
{
template <class T>
struct StdAllocator : public std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };
};
}
}

class DynFixedString
{
public:
    DynFixedString(const char* str);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;
    size_t m_inlineSize;
    char m_inlineBuf[32];
};

void detail_FixedString_Append(void* self, const char* str);

DynFixedString::DynFixedString(const char* str)
    : m_heap()
    , m_inlineSize(0)
{
    m_inlineBuf[0] = 0;
    m_heap.clear();
    detail_FixedString_Append(this, str);
}

struct Allocator_142687e10
{
    void construct(DynFixedString* ptr, const char* const& str);
};

// src: REASONED 0x142687e10
void Allocator_142687e10::construct(DynFixedString* ptr, const char* const& str)
{
    ::new ((void*)ptr) DynFixedString(str);
}

void std_Wrap_alloc_construct(Allocator_142687e10* alloc, DynFixedString* ptr, const char* const& str)
{
    alloc->construct(ptr, str);
}
}   // namespace f4m_142687e10

// @f4 0x142687e50
// ??$construct@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@AEBQEBD@?$allocator_traits@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_im
namespace f4m_142687e60 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append(const char*) (detail_FixedString_Append) is not in the symbol map, so the buffer size is unknown.
class FixedString_142687e60
{
public:
    FixedString_142687e60(const char* s) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        detail_FixedString_Append(s);
    }

private:
    void detail_FixedString_Append(const char* s);     // Append

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

// allocator construct (std allocator interface): placement-new an element from a C string
class Allocator_142687e60
{
public:
    void std_allocator_traits_construct(FixedString_142687e60* p, const char* const& s);
};

void Allocator_142687e60::std_allocator_traits_construct(FixedString_142687e60* p, const char* const& s)
{
    ::new ((void*)p) FixedString_142687e60(s);
}
}   // namespace f4m_142687e60

// @f4 0x142687ea0
// ??$construct@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet
namespace f4m_142687eb0 {
// src: PC_PDB_2019 0x142687eb0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void std_Wrap_alloc_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142687eb0

// @f4 0x142687ed0
// ??$construct@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$allocator_traits@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl
namespace f4m_142687ee0 {
// src: PC_PDB_2019 0x142687ee0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void std_allocator_traits_construct_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142687ee0

// @f4 0x142687f30
// ??$destroy@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@@std@
namespace f4m_142687f40 {
extern void* DAT_1465a34c0;

void std_Wrap_alloc_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142687f40

// @f4 0x142687f60
// ??$destroy@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$allocator_traits@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@
namespace f4m_142687f70 {
extern void* DAT_1465a34c0;

void std_allocator_traits_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142687f70

// @f4 0x142688030
// ??$insert@PEBQEBD@?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAA?AV
namespace f4m_142688040 {
struct Element_142688040 {
    uint8_t bytes[0x40];
};

struct InsertTag_142688040 {};

struct Iterator_142688040 {
    Element_142688040* ptr;
    Iterator_142688040(Element_142688040* p) : ptr(p) {}
};

struct Vector_142688040;
void std_vector_Insert(Vector_142688040* self, Iterator_142688040 where, void* a, void* b, InsertTag_142688040 tag);

struct Vector_142688040 {
    Element_142688040* first;
    Element_142688040* last;
    Element_142688040* end;

    Iterator_142688040 std_vector_insert(Iterator_142688040 where, void* a, void* b);
};

// src: reasoned
Iterator_142688040 Vector_142688040::std_vector_insert(Iterator_142688040 where, void* a, void* b) {
    ptrdiff_t offset = where.ptr - first;
    InsertTag_142688040 tag;
    std_vector_Insert(this, where, a, b, tag);
    return Iterator_142688040(first + offset);
}
}   // namespace f4m_142688040

// @f4 0x1426880f0
// ??$rotate@PEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@00@Z
namespace f4m_142688100 {
struct Element_142688100 {
    char data[0x40];
};
void std_Rotate(Element_142688100* first, Element_142688100* middle, Element_142688100* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate), returning where first's element ends up.
Element_142688100* std_rotate(Element_142688100* first, Element_142688100* middle, Element_142688100* last)
{
    if (first != middle && middle != last) {
        std_Rotate(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_142688100

// @f4 0x142688580
// ??0?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_142688590 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142688590

// @f4 0x1426885a0
// ??0?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1426885b0 {
// src: PC_PDB_2019 0x1426885b0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426885b0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426885b0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1426885b0::FixedVectorImpl2_1426885b0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1426885b0

// @f4 0x1426885e0
// ??0?$FixedString@D$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426885f0 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

class FixedStringMove_1426885f0;
extern void detail_FixedString_Append_2(FixedStringMove_1426885f0* self, const char* s, size_t n);

class FixedStringMove_1426885f0 {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove_1426885f0(FixedStringMove_1426885f0&& other);
    FixedStringMove_1426885f0() : heap(), len(0) {}
};

// detail_FixedString_ctor is the move constructor of the 32-character fixed string.
FixedStringMove_1426885f0::FixedStringMove_1426885f0(FixedStringMove_1426885f0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_2(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426885f0

// @f4 0x142688670
// ??0?$FixedString@D$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142688680 {
// src: PC_PDB_2019 0x142688680
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142688680 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142688680();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142688680::FixedVectorImpl2_142688680()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142688680

// @f4 0x142688ba0
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAA@XZ
namespace f4m_142688bb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142688bb0

// @f4 0x142688bb0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAA@XZ
namespace f4m_142688bc0 {
struct CallbackBase_142688bc0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142688bc0() {}
};

struct Callback_142688bc0 : public CallbackBase_142688bc0 {
    virtual ~Callback_142688bc0();
};

// src: PDB 1.10.155
Callback_142688bc0::~Callback_142688bc0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142688bc0

// @f4 0x142688c00
// ??1?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142688c10 {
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
}   // namespace f4m_142688c10

// @f4 0x142688c30
// ??1?$FixedString@D$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142688c40 {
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
}   // namespace f4m_142688c40

// @f4 0x142688c60
// ??1?$FixedVector@PEBD$03$00V?$StdAllocator@PEBD@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142688c70 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void impl_FixedVector_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142688c70

// @f4 0x142688cb0
// ??1?$FixedVector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$03$00V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAA
namespace f4m_142688cc0 {
struct RecordStorage;
void std_vector_Tidy(RecordStorage*);
struct RecordStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~RecordStorage() { std_vector_Tidy(this); }
};

struct InlineRecordList {
    RecordStorage heap;
    size_t inlineSize;
    ~InlineRecordList();
};
void impl_FixedVector_ClearStaticBuffer(InlineRecordList*);
void std_vector_clear(InlineRecordList*);

// src: reasoned from inline and heap element destruction followed by storage release
InlineRecordList::~InlineRecordList() {
    if (heap.begin == heap.end)
        impl_FixedVector_ClearStaticBuffer(this);
    else
        std_vector_clear(this);
    inlineSize = 0;
}
}   // namespace f4m_142688cc0

// @f4 0x142688cf0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142688d00 {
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
}   // namespace f4m_142688d00

// @f4 0x142688d30
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142688d40 {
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
}   // namespace f4m_142688d40

// @f4 0x142688d70
// ??1?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@QEAA@XZ
namespace f4m_142688d80 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142688d80

// @f4 0x142688da0
// ??1?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAA@XZ
namespace f4m_142688db0 {
void std_vector_Tidy();

void std_vector_dtor_2(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_142688db0

// @f4 0x142688db0
// ??1UgcMtxPurchaseFlow@bnet@@UEAA@XZ
namespace f4m_142688dc0 {
// bnet_UgcMtxPurchaseFlow_dtor: destructor of bnet::UgcMtxPurchaseFlow.
// src: RTTI ??_R0?AVUgcMtxPurchaseFlow@bnet@@@8 0x1438bb588 (vtables bound in the symbol map)

extern void (*DAT_1465a34c0)(void*);

void impl_Observable_Destroy(void* pObj);
void impl_FixedVector_ClearStaticBuffer(void* pObj);
void std_vector_clear(void* pObj);
void std_vector_Tidy(void* pObj);
void eh_vector_destructor_iterator(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));
void ProducerConsumerQueue_QueueInternal_dtor(void* pItem);

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk18;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk18 = 0;
        if (pBegin) {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct SlotStorage
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    ~SlotStorage() { std_vector_Tidy(this); }
};

struct SlotVector : SlotStorage
{
    uint64_t uiCount;
    ~SlotVector()
    {
        if (pBegin == pEnd)
            impl_FixedVector_ClearStaticBuffer(this);
        else
            std_vector_clear(this);
        uiCount = 0;
    }
};

namespace bnet
{
    enum BNetError { BNetError_None };

    class Job
    {
    public:
        virtual void unk0();
        int64_t iUnk08;
        uint64_t uiUnk10;
    };

    struct IJobCollection { virtual void unk0(); };

    namespace _detail
    {
        struct Composite : Job, IJobCollection
        {
            virtual ~Composite();
            uint64_t uiUnk20;
            uint64_t uiUnk28;
            uint64_t uiUnk30;
            uint64_t uiUnk38;
            uint64_t uiUnk40;
            uint64_t uiUnk48;
            uint64_t uiUnk50;
            uint64_t uiUnk58;
            uint64_t uiUnk60;
            uint64_t uiUnk68;
            uint64_t uiUnk70;
            uint64_t uiUnk78;
            uint64_t uiUnk80;
            uint64_t uiUnk88;
            uint64_t uiUnk90;
            uint64_t uiUnk98;
            uint64_t uiUnkA0;
            uint64_t uiUnkA8;
            uint64_t uiUnkB0;
            uint64_t uiUnkB8;
            uint64_t uiUnkC0;
            uint64_t uiUnkC8;
            uint64_t uiUnkD0;
            uint64_t uiUnkD8;
        };
    }

    template <class T> class UniquePtr { };

    struct QueueSlots
    {
        uint64_t uiSlot00;
        uint64_t uiSlot08;
        uint64_t uiSlot10;
        uint64_t uiSlot18;
        uint64_t uiSlot20;
        uint64_t uiSlot28;
        ~QueueSlots() { eh_vector_destructor_iterator(this, 0x18, 2, ProducerConsumerQueue_QueueInternal_dtor); }
    };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        QueueSlots m_slots;
    };

    struct JobBase : _detail::Composite
    {
        JobQueue m_queue;
    };

    namespace _impl
    {
        class AsyncOperation
        {
        public:
            virtual ~AsyncOperation() {}
            uint64_t uiUnk08;
        };

        template <class T, class E> struct Observable : T
        {
            virtual ~Observable() { impl_Observable_Destroy(this); }
            uint64_t uiUnk10;
            uint64_t uiUnk18;
        };
    }

    struct UgcMtxPurchaseFlow : JobBase, _impl::Observable<_impl::AsyncOperation, BNetError>
    {
        virtual ~UgcMtxPurchaseFlow();
        int64_t iSnapshot140;
        uint64_t uiUnk148;
        CallbackSlot m_callback;
        uint64_t uiUnk160;
        RefPtr m_ref;
        uint64_t uiUnk170;
        SlotVector m_slots;
        uint64_t uiUnk198;
        uint64_t uiUnk1A0;
        uint64_t uiUnk1A8;
        uint64_t uiUnk1B0;
        uint64_t uiUnk1B8;
        uint64_t uiUnk1C0;
        uint64_t uiUnk1C8;
        uint64_t uiUnk1D0;
        uint64_t uiUnk1D8;
        uint64_t uiUnk1E0;
        uint64_t uiUnk1E8;
        uint64_t uiUnk1F0;
        uint64_t uiUnk1F8;
        uint64_t uiUnk200;
        uint64_t uiUnk208;
        uint64_t uiUnk210;
        uint64_t uiUnk218;
        uint64_t uiUnk220;
        uint64_t uiUnk228;
        uint64_t uiUnk230;
        uint64_t uiUnk238;
        uint64_t uiUnk240;
        uint64_t uiUnk248;
        uint64_t uiUnk250;
        uint64_t uiUnk258;
        uint64_t uiUnk260;
        uint64_t uiUnk268;
        uint64_t uiUnk270;
        uint64_t uiUnk278;
        uint64_t uiUnk280;
        uint64_t uiUnk288;
        uint64_t uiUnk290;
        PtrVector m_vec;
    };

    UgcMtxPurchaseFlow::~UgcMtxPurchaseFlow()
    {
        iSnapshot140 = _InterlockedOr64(&iUnk08, 0);
        impl_Observable_Destroy(static_cast<_impl::Observable<_impl::AsyncOperation, BNetError>*>(this));
    }
}
}   // namespace f4m_142688dc0

// @f4 0x142688f30
// ??4?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_142688f40 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_2(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_2(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142688f40

// @f4 0x142688fa0
// ??4?$FixedString@D$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142688fb0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_2(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_2(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142688fb0

// @f4 0x142689080
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142689090 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUgcMtxPurchaseFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUgcMtxPurchaseFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_142689090

// @f4 0x142689120
// ??_G?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142689130 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine
void FreeDefaultAlignedAllocation(void* p);

struct Buffer_142689130
{
    Buffer_142689130() : data(0), size(0), capacity(0) {}
    ~Buffer_142689130()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

    void* FUN_142689120(uint32_t flags);

    void* data;
    uint64_t size;
    uint64_t capacity;
};

void* Buffer_142689130::FUN_142689120(uint32_t flags)
{
    this->~Buffer_142689130();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142689130

// @f4 0x142689170
// ??_GUgcMtxPurchaseFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142689180 {
void bnet_UgcMtxPurchaseFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142689170(void* apArg1, int apArg2)
{
    bnet_UgcMtxPurchaseFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142689180

// @f4 0x1426891a0
// ?Append@?$FixedString@D$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_1426891b0 {
struct LogChannel;
struct Logger;
struct StringBuilder;

extern Logger* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern LogChannel DAT_1430383c0;

void bnet_Logger_Log(int level, LogChannel* channel, const char* message);
size_t impl_StringUtil_CodePointLength(const char* text);
void detail_FixedString_Append_2(StringBuilder* builder, const char* text, size_t length);

// Appends a C string; a null string is reported as a warning instead.
void detail_FixedString_Append(StringBuilder* builder, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(4, &DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    detail_FixedString_Append_2(builder, text, impl_StringUtil_CodePointLength(text));
}
}   // namespace f4m_1426891b0

// @f4 0x142689390
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAAXXZ
namespace f4m_1426893a0 {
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
}   // namespace f4m_1426893a0

// @f4 0x1426893d0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAAXXZ
namespace f4m_1426893e0 {
// bnet_CallbackBind_Call_2: virtual slot 1 of CallbackBind<Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>, UgcMtxPurchaseFlow>.
// // src: RTTI (owner string in pack.json)

namespace bnet {
struct Slots { void* arg; void* out; };
typedef void (__cdecl *Fn0)(void*) throw(...);
typedef void (__cdecl *Fn1)(void*, void*, void*, void*, void*) throw(...);
struct FnGuard {
    void* arg;
    Fn0 fn;
    ~FnGuard() throw(...) { if (fn) fn(0); }
};
class CallbackBind {
public:
    void*       m_ptr8;
    char        m_flag;
    char        m_pad11[0x7];
    void*       m_arg;
    Fn0         m_fn;
    void*       m_ptr28;
    char        m_out30;
    char        m_pad31[0x427];
    void*       m_table458;
    Fn1         m_vfn460;
    int         m_idx468;
    virtual void Invoke();
};
void CallbackBind::Invoke()
{
    void* ptr28 = m_ptr28;
    if (!m_flag)
    {
        FnGuard g;
        Fn0 fn = m_fn;
        m_fn = 0;
        g.fn = fn;
        void* arg = m_arg;
        m_arg = 0;
        g.arg = arg;
        if (g.fn) g.fn(g.arg);
    }
    void* target = (char*)m_table458 + (int64_t)(int)m_idx468;
    void* p8 = m_ptr8;
    Slots s = { &m_arg, &m_out30 };
    m_vfn460(target, p8, s.arg, ptr28, s.out);
}
}
}   // namespace f4m_1426893e0

// @f4 0x142689460
// ?Cancel@UgcMtxPurchaseFlow@bnet@@UEAAXXZ
namespace f4m_142689470 {
// src: REASONED sets the field to the observed constant.
void SetByteAt1B8To1(uint8_t* fields) {
    fields[440] = 0x1;
}
}   // namespace f4m_142689470

// @f4 0x142689470
// ?ClearStaticBuffer@?$FixedVector@PEBD$03$00V?$StdAllocator@PEBD@_impl@bnet@@@_impl@bnet@@AEAAXXZ
namespace f4m_142689480 {
// Does nothing (an empty override or callback).
void impl_FixedVector_ClearStaticBuffer_2()
{
}
}   // namespace f4m_142689480

// @f4 0x142689480
// ?ClearStaticBuffer@?$FixedVector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$03$00V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@
namespace f4m_142689490 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

struct Buffer_142689490
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10
    char pad[0x28];             // 0x18
};

struct Owner_142689490
{
    char pad[0x18];
    uint64_t count;             // 0x18
    Buffer_142689490 buffers[1];// 0x20

    void impl_FixedVector_ClearStaticBuffer();
};

void Owner_142689490::impl_FixedVector_ClearStaticBuffer()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        Buffer_142689490& b = buffers[i];
        if (b.data)
        {
            DAT_1465a34c0(b.data);
            b.data = 0;
            b.size = 0;
            b.capacity = 0;
        }
    }
}
}   // namespace f4m_142689490

// @f4 0x1426894e0
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_1426894f0 {
class CallbackBind_1426894f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426894f0Ptr
{
public:
    ~CallbackBind_1426894f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426894f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426894f0*);
};

CallbackBind_1426894f0Ptr bnet_CallbackFactory_Create(const CallbackBind_1426894f0& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackBind_1426894f0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426894f0.
class CallbackBind_1426894f0
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PDB 1.10.155 0x1426894f0
bnet_UniquePtr_dtor_3 CallbackBind_1426894f0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1426894f0

// @f4 0x142689540
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VPurchaseRes
namespace f4m_142689550 {
class CallbackBind_142689550;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142689550Ptr
{
public:
    ~CallbackBind_142689550Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142689550* m_ptr;
    void (*m_deleter)(CallbackBind_142689550*);
};

CallbackBind_142689550Ptr bnet_CallbackFactory_Create_3(const CallbackBind_142689550& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142689550Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142689550.
class CallbackBind_142689550
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x142689550
bnet_UniquePtr_dtor_4 CallbackBind_142689550::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_142689550

// @f4 0x1426895a0
// ?CopyStaticToDynamic@?$FixedVector@PEBD$03$00V?$StdAllocator@PEBD@_impl@bnet@@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426895b0 {
struct _1426895b0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate(_1426895b0_Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve(_1426895b0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426895b0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426895b0

// @f4 0x142689690
// ?DoPump@UgcMtxPurchaseFlow@bnet@@MEAAXXZ
namespace f4m_1426896a0 {
struct Object_1426896a0 {
    char pad00[0x2d8];
    bool loaded;  // 2D8
};
void bnet_Job_Abort(Object_1426896a0* object);
void bnet_Sequence_DoPump(Object_1426896a0* object);

// Runs bnet_Job_Abort when loaded, then bnet_Sequence_DoPump.
void bnet_UgcMtxPurchaseFlow_DoPump(Object_1426896a0* object)
{
    if (object->loaded) {
        bnet_Job_Abort(object);
    }
    bnet_Sequence_DoPump(object);
}
}   // namespace f4m_1426896a0

// @f4 0x1426896c0
// ?GetProgress@UgcMtxPurchaseFlow@bnet@@UEBAMXZ
namespace f4m_1426896d0 {
extern float DAT_142c48d60;
class Base_1426896d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x1bc.
float bnet_UgcMtxPurchaseFlow_GetProgress(char* part)
{
    Base_1426896d0* owner = reinterpret_cast<Base_1426896d0*>(part - 0x120);
    if (owner->IsFull()) {
        return DAT_142c48d60;
    }
    return *reinterpret_cast<float*>(part + 0x1bc);
}
}   // namespace f4m_1426896d0

// @f4 0x142689780
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_142689790 {
class CallbackBind_142689790;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142689790Ptr
{
public:
    ~CallbackBind_142689790Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142689790* m_ptr;
    void (*m_deleter)(CallbackBind_142689790*);
};

CallbackBind_142689790Ptr bnet_CallbackFactory_Create_2(CallbackBind_142689790& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackBind_142689790Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142689790.
class CallbackBind_142689790
{
public:
    virtual bnet_UniquePtr_dtor_3 MakePtr();
};

// src: PDB 1.10.155 0x142689790
bnet_UniquePtr_dtor_3 CallbackBind_142689790::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142689790

// @f4 0x1426897e0
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VPurchaseR
namespace f4m_1426897f0 {
class CallbackBind_1426897f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426897f0Ptr
{
public:
    ~CallbackBind_1426897f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426897f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426897f0*);
};

CallbackBind_1426897f0Ptr bnet_CallbackFactory_Create_4(CallbackBind_1426897f0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_1426897f0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426897f0.
class CallbackBind_1426897f0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x1426897f0
bnet_UniquePtr_dtor_4 CallbackBind_1426897f0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_1426897f0

// @f4 0x142689840
// ?OnCompletion@UgcMtxPurchaseFlow@bnet@@AEAAXXZ
namespace f4m_142689850 {
struct VObj {
    virtual void v0();
    virtual void v1();
};

struct CG {
    VObj* pObj;
    void (*pFn)(VObj*);
    ~CG()
    {
        if (pFn != 0)
            pFn(pObj);
    }
};

struct Owner {
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3(CG* arg);
};

extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;

void bnet_Logger_Log_2(int32_t level, const char* text);
CG impl_UniquePtrFactory_StaticCast_3(void* extra);

// The callback goes to the owner, or is told off directly when there is none.
static __forceinline void Dispatch(__int64 a0, const CG& cb)
{
    Owner* owner = *(Owner**)((uint8_t*)a0 + 0x148);
    if (owner != 0) {
        owner->o3(const_cast<CG*>(&cb));
    } else {
        cb.pObj->v1();
    }
}

void bnet_UgcMtxPurchaseFlow_OnCompletion(__int64 a0)
{
    void* cbptr = *(void**)((uint8_t*)a0 + 0x150);
    if (cbptr == 0) {
        if (bnet_Logger_s_logFct != cbptr && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_2((int)((uintptr_t)cbptr + 5),
                "Call to OnCompletion with m_callback null, likely caused by concurrent callback from multiple threads\n");
        }
        return;
    }
    if (*(uint8_t*)((uint8_t*)a0 + 0x2d8) != 0) {
        *(uint64_t*)((uint8_t*)cbptr + 0x28) = 0x3000000000008ULL;
    }
    Dispatch(a0, impl_UniquePtrFactory_StaticCast_3((void*)((uint8_t*)a0 + 0x150)));
}
}   // namespace f4m_142689850

// @f4 0x142689b70
// ?OnUgcRefreshCompleted@UgcMtxPurchaseFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142689b80 {
struct FixedStr {
    void* vt; unsigned __int64 length; char buf[0x200];
    void detail_FixedString_Append_3(const char* s, unsigned __int64 n);
    void Assign(const FixedStr& o) { length = 0; buf[0] = 0; detail_FixedString_Append_3(o.buf, o.length); }
};
struct Params { unsigned int a, b; FixedStr name; FixedStr path; };
struct State { char pad[0x28]; void* user; unsigned int a, b; FixedStr name; FixedStr path; };
struct Loader {
    char pad[0x150]; State* state;
    void bnet_UgcMtxPurchaseFlow_OnCompletion();
    void bnet_UgcMtxPurchaseFlow_OnUgcRefreshCompleted(void* x, void* y, void* user, const Params& p);
};
void Loader::bnet_UgcMtxPurchaseFlow_OnUgcRefreshCompleted(void* x, void* y, void* user, const Params& p) {
    state->user = user;
    State* s = state;
    s->a = p.a;
    s->b = p.b;
    s->name.Assign(p.name);
    s->path.Assign(p.path);
    bnet_UgcMtxPurchaseFlow_OnCompletion();
}
}   // namespace f4m_142689b80

// @f4 0x142689c20
// ?SetStatus@?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXAEBVHttpResponseInfo@2@@Z
namespace f4m_142689c30 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void detail_FixedString_Append_3(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        detail_FixedString_Append_3(this, other.text, other.length);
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
}   // namespace f4m_142689c30

// @f4 0x142689e20
// ?_Reallocate@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_142689e30 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move_2(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_2(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_142689e30

// @f4 0x142689eb0
// ?_Reserve@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_142689ec0 {
struct PointerVector
{
    void** first;
    void** last;
    void** limit;

    size_t Size() const { return last - first; }
    size_t Capacity() const { return limit - first; }
    size_t UnusedCapacity() const { return limit - last; }
    size_t MaxSize() const { return SIZE_MAX / sizeof(void*); }

    size_t GrowthCapacity(size_t required) const
    {
        size_t capacity = Capacity();
        capacity = MaxSize() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < required)
            capacity = required;
        return capacity;
    }

    void std_vector_Reallocate(size_t capacity);
    void std_vector_Reserve(size_t additional);
};

void PointerVector::std_vector_Reserve(size_t additional)
{
    if (UnusedCapacity() < additional)
    {
        if (MaxSize() - Size() < additional)
            std::_Xlength_error("vector<T> too long");

        return std_vector_Reallocate(GrowthCapacity(Size() + additional));
    }
}
}   // namespace f4m_142689ec0

// @f4 0x142689f40
// ?_Tidy@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@IEAAXXZ
namespace f4m_142689f50 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142689f50

// @f4 0x14268a010
// ?_Xlen@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@IEBAXXZ
namespace f4m_14268a020 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14268a020

// @f4 0x14268a030
// ?_Xlen@?$vector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBAXXZ
namespace f4m_14268a040 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14268a040

// @f4 0x14268a160
// ?clear@?$FixedVector@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$03$00V?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@
namespace f4m_14268a170 {
void impl_FixedVector_ClearStaticBuffer();
void std_vector_clear(void* a1);

void impl_FixedVector_clear(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_14268a170

// @f4 0x14268a240
// ?construct@?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@QEAAXPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@23@$$QEAV423@@Z
namespace f4m_14268a250 {
// src: PC_PDB_2019 0x14268a250 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void impl_StdAllocator_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268a250

// @f4 0x14268a2f0
// ?destroy@?$StdAllocator@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@QEAAXPEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@23@@Z
namespace f4m_14268a300 {
extern void* DAT_1465a34c0;

void impl_StdAllocator_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_14268a300

// @f4 0x14268a4a0
// ?push_back@?$FixedVector@PEBD$03$00V?$StdAllocator@PEBD@_impl@bnet@@@_impl@bnet@@QEAAX$$QEAPEBD@Z
namespace f4m_14268a4b0 {
extern void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t newCap);
extern void std_vector_push_back(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x4) {
            impl_FixedVector_CopyStaticToDynamic(self, nextCount);
            std_vector_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_14268a4b0

// @f4 0x14268a520
// ?push_back@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@QEAAX$$QEAPEBD@Z
namespace f4m_14268a530 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_14268a530

// @f4 0x14268a5b0
// ?reserve@?$vector@PEBDV?$StdAllocator@PEBD@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_14268a5c0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_14268a5c0

// @f4 0x14268a5f0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14268a600 {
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
}   // namespace f4m_14268a600

// @f4 0x14268a630
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUgcMtxPurchaseFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14268a640 {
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
}   // namespace f4m_14268a640
