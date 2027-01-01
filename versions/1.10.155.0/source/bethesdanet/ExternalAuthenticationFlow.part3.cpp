#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <cstdint>
#include <memory>
#include <new>

// @f4 0x142657e70
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@U
namespace f4m_142657e80 {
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
}   // namespace f4m_142657e80

// @f4 0x142657ea0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@U
namespace f4m_142657eb0 {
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
    class ExternalAuthenticationFlow;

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
    typedef CallbackBind<HttpResponseCallback, ExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_142657eb0
{
    ~CallbackHandle_142657eb0();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_142657eb0 impl_UniquePtrFactory_Create(bnet::HttpResponseCallback* callback);

// Copies a bound ExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_142657eb0 bnet_CallbackFactory_Create(const bnet::ChunkedUploadCallback& callback)
{
    return impl_UniquePtrFactory_Create(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_142657eb0

// @f4 0x142657f60
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoi
namespace f4m_142657f70 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142657f70

// @f4 0x142657f90
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_142657fa0 {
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
}   // namespace f4m_142657fa0

// @f4 0x142657fc0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_142657fd0 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142657fd0

// @f4 0x142657ff0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackB
namespace f4m_142658000 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_142658000

// @f4 0x142658020
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callbac
namespace f4m_142658030 {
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
}   // namespace f4m_142658030

// @f4 0x142658050
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callbac
namespace f4m_142658060 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* impl_UniquePtrFactory_Create_3(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_5(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = impl_Memory_s_allocator(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor(memory, source) : nullptr;
    impl_UniquePtrFactory_Create_3(result, created);
    return result;
}
}   // namespace f4m_142658060

// @f4 0x1426580b0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@V
namespace f4m_1426580c0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_1426580c0;
void bnet_Callback_ctor(BaseCb_1426580c0* self, const BaseCb_1426580c0* other);

struct __declspec(novtable) BaseCb_1426580c0 {
    virtual ~BaseCb_1426580c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426580c0(const BaseCb_1426580c0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426580c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426580c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BindT_1426580c0;

struct SharedPtr_1426580c0;
void impl_UniquePtrFactory_Create_3(SharedPtr_1426580c0* self, BindT_1426580c0* ptr);

struct SharedPtr_1426580c0 {
    void* p;
    SharedPtr_1426580c0(BindT_1426580c0* ptr) { impl_UniquePtrFactory_Create_3(this, ptr); }
    ~SharedPtr_1426580c0();
};

SharedPtr_1426580c0 Create_1426580c0(const BindT_1426580c0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_1426580c0));
    return SharedPtr_1426580c0(new (mem) BindT_1426580c0(src));
}
}   // namespace f4m_1426580c0

// @f4 0x142658190
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHtt
namespace f4m_1426581a0 {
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
}   // namespace f4m_1426581a0

// @f4 0x1426581c0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?
namespace f4m_1426581d0 {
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
}   // namespace f4m_1426581d0

// @f4 0x1426581f0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@
namespace f4m_142658200 {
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
}   // namespace f4m_142658200

// @f4 0x142658220
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHt
namespace f4m_142658230 {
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
}   // namespace f4m_142658230

// @f4 0x142658250
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V
namespace f4m_142658260 {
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
}   // namespace f4m_142658260

// @f4 0x142658280
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_142658290 {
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
}   // namespace f4m_142658290

// @f4 0x1426582b0
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExte
namespace f4m_1426582c0 {
namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class BaseCallback
	{
	public:
		virtual ~BaseCallback() {}
	};

	template <unsigned N>
	class FixedString
	{
	public:
		FixedString() : length(0) { buffer[0] = 0; }

		unsigned long long length;  // 00
		char buffer[N];             // 08
	};

	class HttpResponseInfo
	{
	public:
		HttpResponseInfo() : body(0), statusCode(-1) {}

		void* body;                 // 00
		long long statusCode;       // 08
		void* unk10;                // 10
		FixedString<0x200> url;     // 18
		void* unk220;               // 220
		FixedString<0x200> error;   // 228
	};

	template <class R, class A>
	class Callback : public BaseCallback
	{
	public:
		Callback() : code(-1), done(false) {}

		virtual void Invoke() = 0;

		long long code;             // 08
		bool done;                  // 10
		R result;                   // 11
		A info;                     // 18
	};

	class ExternalAuthenticationFlow;

	template <class C, class T>
	class CallbackBind : public C
	{
	public:
		typedef void (T::*Method)(long long, bool*, void*, void*);

		CallbackBind(T* a_object, Method a_method) : object(a_object), method(a_method) {}

		virtual void Invoke();

		T* object;                  // 448
		Method method;              // 450
	};

	class __multiple_inheritance ExternalAuthenticationFlow;
}

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> ExternalAuthenticationFlowCallback;

// Builds the bound HTTP-response callback for ExternalAuthenticationFlow and returns it by value
// (the caller's return slot is constructed in place; the dead [rsp] dword is its constructed flag).
ExternalAuthenticationFlowCallback bnet_MakeCallback(bnet::ExternalAuthenticationFlow* a_object, ExternalAuthenticationFlowCallback::Method a_method)
{
	return ExternalAuthenticationFlowCallback(a_object, a_method);
}
}   // namespace f4m_1426582c0

// @f4 0x142658310
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@
namespace f4m_142658320 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bb50[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_142658320 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142658320 {
    uint8_t buf[0xA28];
    InnerObj_142658320() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_142658320();
};

struct SubA_142658320 {
    uint64_t f0;
    uint64_t f8;
    SubA_142658320() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142658320 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142658320() : ptr(0), flag(0) {}
};

struct CallbackBase_142658320 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142658320 inner;
    SubA_142658320 subA;
    SubBuf_142658320 subB;
    SubBuf_142658320 subC;

    CallbackBase_142658320()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142658320();
};

struct CallbackBind_142658320 : CallbackBase_142658320 {
    void* target;
    MemFnPtr_142658320 fn;

    CallbackBind_142658320(void* t, MemFnPtr_142658320 f) : CallbackBase_142658320(), target(t), fn(f) {
        vftable = DAT_14305bb50;
    }
};

CallbackBind_142658320 bnet_MakeCallback_2(void* target, MemFnPtr_142658320 fn) {
    return CallbackBind_142658320(target, fn);
}
}   // namespace f4m_142658320

// @f4 0x1426583c0
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@V
namespace f4m_1426583d0 {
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
class ExternalAuthenticationFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_4(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_1426583d0

// @f4 0x142658460
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHtt
namespace f4m_142658470 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305bb88[];
}

struct _142658470_Sub1 {
    uint64_t m00;
    _142658470_Sub1() : m00((uint64_t)-1) {}
};

struct _142658470_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658470_Sub2() : m00(0), m08(0) {}
};

struct _142658470_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142658470_Sub1 s1;
    uint8_t pad28[8];
    _142658470_Sub2 s2;
    uint8_t pad40[0x200];
    _142658470_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142658470_Base(_142658470_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142658470_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658470_CallbackBind : public _142658470_Base {
    _142658470_Tail tail;

    _142658470_CallbackBind(_142658470_CallbackBind& o)
        : _142658470_Base(o)
    {
        vtbl = DAT_14305bb88;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142658470_CallbackBind* Clone_142658470();
};

_142658470_CallbackBind* _142658470_CallbackBind::Clone_142658470() {
    return new _142658470_CallbackBind(*this);
}
}   // namespace f4m_142658470

// @f4 0x142658510
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback
namespace f4m_142658520 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305bb18[];
}

struct _142658520_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142658520_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142658520_Sub1 {
    uint64_t m00;
    _142658520_Sub1() : m00((uint64_t)-1) {}
};

struct _142658520_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658520_Sub2() : m00(0), m08(0) {}
};

struct _142658520_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142658520_Zero3 z;
    _142658520_Sub1 s1;
    uint8_t pad38[8];
    _142658520_Sub2 s2;
    uint8_t pad50[0x200];
    _142658520_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142658520_Base(const _142658520_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142658520_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658520_CallbackBind : public _142658520_Base {
    _142658520_Tail tail;

    _142658520_CallbackBind(const _142658520_CallbackBind& o)
        : _142658520_Base(o)
    {
        vtbl = DAT_14305bb18;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142658520_CallbackBind* Clone();
};

_142658520_CallbackBind* _142658520_CallbackBind::Clone() {
    return new _142658520_CallbackBind(*this);
}
}   // namespace f4m_142658520

// @f4 0x1426585c0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?
namespace f4m_1426585d0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305bb18[];
}

struct _1426585d0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426585d0_MovePair(_1426585d0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426585d0_Sub1 {
    uint64_t m00;
    _1426585d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426585d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426585d0_Sub2() : m00(0), m08(0) {}
};

struct _1426585d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426585d0_MovePair mp;
    uint64_t p28;
    _1426585d0_Sub1 s1;
    uint8_t pad38[8];
    _1426585d0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426585d0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426585d0_Base(_1426585d0_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426585d0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426585d0_CallbackBind : public _1426585d0_Base {
    _1426585d0_Tail tail;

    _1426585d0_CallbackBind(_1426585d0_CallbackBind& o)
        : _1426585d0_Base(o)
    {
        vtbl = DAT_14305bb18;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426585d0_CallbackBind* MoveClone();
};

_1426585d0_CallbackBind* _1426585d0_CallbackBind::MoveClone() {
    return new _1426585d0_CallbackBind(*this);
}
}   // namespace f4m_1426585d0

// @f4 0x142658680
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResu
namespace f4m_142658690 {
extern "C" __declspec(dllimport) void* __stdcall impl_Memory_s_allocator_2(int);

void bnet_CallbackBind_ctor(void*, void*);

void impl_Memory_New_5(void* apArg1)
{
    void* result = impl_Memory_s_allocator_2(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor(result, apArg1);
    }
}
}   // namespace f4m_142658690

// @f4 0x1426586b0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@
namespace f4m_1426586c0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_1426586c0;
void bnet_Callback_ctor(BaseCb_1426586c0* self, const BaseCb_1426586c0* other);

struct __declspec(novtable) BaseCb_1426586c0 {
    virtual ~BaseCb_1426586c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426586c0(const BaseCb_1426586c0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426586c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426586c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BindT_1426586c0;

BindT_1426586c0* New_1426586c0(const BindT_1426586c0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_1426586c0));
    return new (mem) BindT_1426586c0(src);
}
}   // namespace f4m_1426586c0

// @f4 0x142658740
// ??$New@VBeamExternalAuthenticationRequest@bnet@@AEBVGlobalInfo@2@AEBUExternalAuthInfo@2@AEAW4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@
namespace f4m_142658750 {
// src: allocation/factory thunk; callee ctor has no decorated name in the symbol map.
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_BeamExternalAuthenticationRequest_ctor { struct Obj {
    Obj(void* a, void* b, int c, void* d);
}; }

void* impl_Memory_New_6(void* a, void* b, int* c, void* d)
{
    return ::new (impl_Memory_s_allocator(0x22668)) bnet_BeamExternalAuthenticationRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_142658750

// @f4 0x1426587c0
// ??$New@VSessionExternalAuthRequest@bnet@@AEBVGlobalInfo@2@AEBUExternalAuthInfo@2@PEBDAEAW4Platform@2@W4Language@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExter
namespace f4m_1426587d0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);
namespace bnet_SessionExternalAuthRequest_ctor {
struct Stack { unsigned int value; unsigned char flag; };
struct Obj { Obj(void* b, void* c, void* d, unsigned int e, bnet_SessionExternalAuthRequest_ctor::Stack* s, void* g); };
}
// impl_Memory_New_7: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* impl_Memory_New_7(void* a1, void* a2, void** a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    bnet_SessionExternalAuthRequest_ctor::Stack s;
    return new (impl_Memory_s_allocator(0x22670)) bnet_SessionExternalAuthRequest_ctor::Obj(
        a1, a2, *a3, *a4, (s.flag = 1, s.value = *a5, &s), a6);
}
}   // namespace f4m_1426587d0

// @f4 0x142658870
// ??$New@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@PEBDAEBVGlobalInfo@4@W4Platform@4@AEAUSteamExternalAuthInfo@4@PEBDV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet
namespace f4m_142658880 {
extern void* (*impl_Memory_s_allocator)(size_t size);

class Object_FUN_14268a790
{
public:
    Object_FUN_14268a790(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14268a790* impl_Memory_New_8(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14268a790))) Object_FUN_14268a790(*a, b, *c, d, *e, f);
}
}   // namespace f4m_142658880

// @f4 0x142658920
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@2@@?$UniquePtr@V?
namespace f4m_142658930 {
namespace bnet {

class BaseTarget_142658930 {};
class DerivedSource_142658930 : public BaseTarget_142658930 {};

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
bnet::UniquePtr<bnet::BaseTarget_142658930> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142658930>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142658930*))
{
    bnet::UniquePtr<bnet::DerivedSource_142658930> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142658930>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142658930>(static_cast<bnet::BaseTarget_142658930*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142658930

// @f4 0x142658950
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@2@@UniquePtrFacto
namespace f4m_142658960 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_142658960

// @f4 0x142658980
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExterna
namespace f4m_142658990 {
namespace bnet {

class BaseTarget_142658990 {};
class DerivedSource_142658990 : public BaseTarget_142658990 {};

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
bnet::UniquePtr<bnet::BaseTarget_142658990> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_142658990>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142658990*))
{
    bnet::UniquePtr<bnet::DerivedSource_142658990> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142658990>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142658990>(static_cast<bnet::BaseTarget_142658990*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142658990

// @f4 0x1426589b0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExterna
namespace f4m_1426589c0 {
struct Request1426589c0;
// The completion callback.
void impl_Memory_Deleter_5(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request1426589c0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426589c0 {
    Request1426589c0* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_5 as its callback.
Request1426589c0* Request1426589c0::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_5, context, 0);
    return this;
}
}   // namespace f4m_1426589c0

// @f4 0x1426589e0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@2@@?$Unique
namespace f4m_1426589f0 {
// src: PDB 1.10.155
namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class Result, class Info> class Callback {};
template <class Base, class Flow> class CallbackBind : public Base {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    T* Release() {
        T* value = ptr;
        ptr = nullptr;
        return value;
    }

private:
    T* ptr;
    Deleter deleter;
};

typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
typedef CallbackBind<AuthCallback, ExternalAuthenticationFlow> AuthBinding;

// src: reasoned name for UniquePtr<AuthCallback> with its out-of-line destructor
class AuthCallbackPtr_dtor_FUN_1425fee70 {
public:
    typedef void (*Deleter)(AuthCallback*);

    AuthCallbackPtr_dtor_FUN_1425fee70(AuthCallback* value, Deleter destroy)
        : ptr(value), deleter(destroy) {}
    ~AuthCallbackPtr_dtor_FUN_1425fee70();

private:
    AuthCallback* ptr;
    Deleter deleter;
};

typedef AuthCallbackPtr_dtor_FUN_1425fee70 AuthCallbackPtr;

}

using namespace bnet;

// src: PDB 1.10.155
// UniquePtr<AuthBinding>::StaticCast<AuthCallback, AuthBinding>
AuthCallbackPtr bnet_UniquePtr_StaticCast_3(UniquePtr<AuthBinding>&& src, void (*destroy)(AuthCallback*)) {
    UniquePtr<AuthBinding> binding(static_cast<UniquePtr<AuthBinding>&&>(src));
    return AuthCallbackPtr(binding.Release(), destroy);
}
}   // namespace f4m_1426589f0

// @f4 0x142658a10
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@2@@UniquePt
namespace f4m_142658a20 {
extern const char impl_Memory_Deleter_6[];
void bnet_UniquePtr_StaticCast_3(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_3(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_3(self, input, impl_Memory_Deleter_6, key, 0);
    return self;
}
}   // namespace f4m_142658a20

// @f4 0x142658e00
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142658e10 {
extern const void* const DAT_14305bb50[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142658e10(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305bb50;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142658e10

// @f4 0x142658e60
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@QEAA@AEAVExternalAuthenticationFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BNet
namespace f4m_142658e70 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bb50[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142658e70_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142658e70_Sub1 {
    uint64_t m00;
    _142658e70_Sub1() : m00((uint64_t)-1) {}
};

struct _142658e70_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658e70_Sub2() : m00(0), m08(0) {}
};

struct _142658e70_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142658e70_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142658e70_CallbackBind : public _142658e70_Base {
    uint64_t a40;
    _142658e70_Sub1 s1;
    uint8_t padA50[8];
    _142658e70_Sub2 s2;
    uint8_t padA68[0x200];
    _142658e70_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142658e70_Pair fn;

    _142658e70_CallbackBind(void* tgt, const _142658e70_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142658e70_CallbackBind::_142658e70_CallbackBind(void* tgt, const _142658e70_Pair* method)
    : _142658e70_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305bb50;
    fn = *method;
}
}   // namespace f4m_142658e70

// @f4 0x142658f00
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_142658f10 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bb50[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142658f10_Sub1 {
    uint64_t m00;
    _142658f10_Sub1() : m00((uint64_t)-1) {}
};

struct _142658f10_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142658f10_Sub2() : m00(0), m08(0) {}
};

struct _142658f10_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142658f10_Base(const _142658f10_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142658f10_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142658f10_CallbackWrapper : public _142658f10_Base {
    uint64_t a40;
    _142658f10_Sub1 s1;
    uint8_t padA50[8];
    _142658f10_Sub2 s2;
    uint8_t padA68[0x200];
    _142658f10_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142658f10_Tail tail;

    _142658f10_CallbackWrapper(const _142658f10_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142658f10_CallbackWrapper::_142658f10_CallbackWrapper(const _142658f10_CallbackWrapper& o)
    : _142658f10_Base(o)
    , a40(0)
{
    vtbl = DAT_14305bb50;
    tail = o.tail;
}
}   // namespace f4m_142658f10

// @f4 0x142659710
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_142659720 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142659720

// @f4 0x142659720
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_142659730 {
struct CallbackBase_142659730 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142659730() {}
};

struct Callback_142659730 : public CallbackBase_142659730 {
    virtual ~Callback_142659730();
};

// src: PDB 1.10.155
Callback_142659730::~Callback_142659730() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142659730

// @f4 0x142659770
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_142659780 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_2(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_142659780

// @f4 0x1426597b0
// ??1?$Optional@W4Language@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_1426597c0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426597c0

// @f4 0x1426597c0
// ??1?$Optional@W4Language@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_1426597d0 {
struct DeferredState
{
    uint32_t status;
    bool pending;

    void detail_Optional_dtor();
};

void DeferredState::detail_Optional_dtor()
{
    if (pending)
        pending = false;
}
}   // namespace f4m_1426597d0

// @f4 0x1426597d0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426597e0 {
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
}   // namespace f4m_1426597e0

// @f4 0x142659810
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142659820 {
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
}   // namespace f4m_142659820

// @f4 0x142659850
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142659860 {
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
}   // namespace f4m_142659860

// @f4 0x142659890
// ??1ExternalAuthenticationFlow@bnet@@UEAA@XZ
namespace f4m_1426598a0 {
// src: RTTI (bnet::ExternalAuthenticationFlow : bnet::AuthenticationFlow, member bnet::ExternalAuthInfo)

void bnet_AuthenticationFlow_dtor(void* apFlow);   // bnet::AuthenticationFlow::~AuthenticationFlow

namespace bnet
{
    // src: bnet allocator free hook (the one every bnet container releases through)
    extern void (*DAT_1465a34c0)(void* apMemory);

    // src: RTTI (bnet::_impl::_detail::FixedString<char,...>, reduced to its heap part)
    struct FixedString
    {
        ~FixedString()
        {
            if (_Myfirst)
            {
                DAT_1465a34c0(_Myfirst);
                _Myfirst = 0;
                _Mylast = 0;
                _Myend = 0;
            }
        }

        char* _Myfirst;   // 00
        char* _Mylast;    // 08
        char* _Myend;     // 10
    };

    // src: RTTI
    struct ExternalAuthInfo
    {
        virtual ~ExternalAuthInfo() {}

        int iType;             // 08
        FixedString kToken;    // 10
    };

    // src: RTTI (AuthenticationFlow, reduced to its size; its dtor is not bound yet)
    class AuthenticationFlow
    {
    public:
        ~AuthenticationFlow() { bnet_AuthenticationFlow_dtor(this); }

        char m_body[0x180];
    };

    // src: RTTI
    class ExternalAuthenticationFlow : public AuthenticationFlow
    {
    public:
        ~ExternalAuthenticationFlow();

        ExternalAuthInfo kAuthInfo;   // 180
    };

    // src: RTTI 0x1426598a0
    ExternalAuthenticationFlow::~ExternalAuthenticationFlow()
    {
    }
}
}   // namespace f4m_1426598a0

// @f4 0x142659900
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142659910 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetExternalAuthenticationFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetExternalAuthenticationFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_142659910

// @f4 0x142659930
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142659940 {
// src: placeholder name FUN_142659930 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x142659940)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14305b578;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_142659930(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305b578;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142659940

// @f4 0x1426599a0
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1426599b0 {
extern void bnet_SessionAuthResult_dtor(void*);

namespace bnet {

class SessionAuthResult {};
class HttpResponseInfo {};

struct CallbackMember {
    ~CallbackMember() {
        bnet_SessionAuthResult_dtor(this);
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template <typename TResult, typename TResponse>
class Callback : public BaseCallback {
public:
    uint64_t m_unk08;
    uint64_t m_unk10;
    CallbackMember m_member;

    virtual ~Callback() {}
};

} // namespace bnet

void* FUN_1426599a0(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* obj, unsigned int flags) {
    obj->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1) {
        ::operator delete(obj);
    }
    return obj;
}
}   // namespace f4m_1426599b0

// @f4 0x142659a00
// ??_GExternalAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142659a10 {
extern void (*DAT_1465a34c0)(void*);
void operator delete(void* p) throw();

namespace bnet {

class ExternalAuthInfo
{
public:
    virtual ~ExternalAuthInfo()
    {
        if (m_handle)
        {
            DAT_1465a34c0(m_handle);
            m_handle = 0;
            m_size = 0;
            m_capacity = 0;
        }
    }

    void* m_unused;         // 0x08
    void* m_handle;         // 0x10
    void* m_size;           // 0x18
    void* m_capacity;       // 0x20
};

class Base_FUN_1426befa0
{
public:
    virtual ~Base_FUN_1426befa0() throw();

    char pad08[0x180 - 0x8];
};

class ExternalAuthenticationFlow : public Base_FUN_1426befa0
{
public:
    void* FUN_142659a00(uint32_t flags);

    ExternalAuthInfo m_info;        // 0x180
};

void* ExternalAuthenticationFlow::FUN_142659a00(uint32_t flags)
{
    this->ExternalAuthenticationFlow::~ExternalAuthenticationFlow();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}   // namespace f4m_142659a10

// @f4 0x142659a80
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_142659a90 {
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
}   // namespace f4m_142659a90

// @f4 0x142659ac0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_142659ad0 {
// src: PDB 1.10.155

struct UniquePtr_142659ad0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142659ad0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142659ad0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142659ad0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142659ad0 {
    uint8_t data[0x428];
};

struct BaseA_142659ad0 { int a; };
struct BaseB_142659ad0 { int b; };
struct TargetObj_142659ad0 : BaseA_142659ad0, BaseB_142659ad0 {};

struct CallbackBind_142659ad0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142659ad0 up;
    void* arg2;
    Arg3_142659ad0 arg3;
    TargetObj_142659ad0* obj;
    void (TargetObj_142659ad0::*fn)(void*, UniquePtr_142659ad0&, void*, const Arg3_142659ad0&);

    void Call();
};

void CallbackBind_142659ad0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142659ad0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142659ad0

// @f4 0x142659b50
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_142659b60 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call_2(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142659b60

// @f4 0x142659bb0
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@
namespace f4m_142659bc0 {
class CallbackBind_142659bc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659bc0Ptr
{
public:
    ~CallbackBind_142659bc0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659bc0* m_ptr;
    void (*m_deleter)(CallbackBind_142659bc0*);
};

CallbackBind_142659bc0Ptr bnet_CallbackFactory_Create(const CallbackBind_142659bc0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackBind_142659bc0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659bc0.
class CallbackBind_142659bc0
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x142659bc0
bnet_UniquePtr_dtor_4 CallbackBind_142659bc0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142659bc0

// @f4 0x142659c10
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResult@
namespace f4m_142659c20 {
class CallbackBind_142659c20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659c20Ptr
{
public:
    ~CallbackBind_142659c20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659c20* m_ptr;
    void (*m_deleter)(CallbackBind_142659c20*);
};

CallbackBind_142659c20Ptr bnet_CallbackFactory_Create_3(const CallbackBind_142659c20& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142659c20Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c20.
class CallbackBind_142659c20
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PDB 1.10.155 0x142659c20
bnet_UniquePtr_dtor_5 CallbackBind_142659c20::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_142659c20

// @f4 0x142659c70
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@
namespace f4m_142659c80 {
class CallbackBind_142659c80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659c80Ptr
{
public:
    ~CallbackBind_142659c80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659c80* m_ptr;
    void (*m_deleter)(CallbackBind_142659c80*);
};

CallbackBind_142659c80Ptr bnet_CallbackFactory_Create_5(const CallbackBind_142659c80& source);
bnet_UniquePtr_dtor_6 impl_UniquePtrFactory_StaticCast_3(CallbackBind_142659c80Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c80.
class CallbackBind_142659c80
{
public:
    virtual bnet_UniquePtr_dtor_6 Clone() const;
};

// src: PDB 1.10.155 0x142659c80
bnet_UniquePtr_dtor_6 CallbackBind_142659c80::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_142659c80

// @f4 0x142659d60
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet
namespace f4m_142659d70 {
class CallbackBind_142659d70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659d70Ptr
{
public:
    ~CallbackBind_142659d70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659d70* m_ptr;
    void (*m_deleter)(CallbackBind_142659d70*);
};

CallbackBind_142659d70Ptr bnet_CallbackFactory_Create_2(CallbackBind_142659d70& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackBind_142659d70Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659d70.
class CallbackBind_142659d70
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x142659d70
bnet_UniquePtr_dtor_4 CallbackBind_142659d70::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142659d70

// @f4 0x142659dc0
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResul
namespace f4m_142659dd0 {
class CallbackBind_142659dd0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659dd0Ptr
{
public:
    ~CallbackBind_142659dd0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659dd0* m_ptr;
    void (*m_deleter)(CallbackBind_142659dd0*);
};

CallbackBind_142659dd0Ptr bnet_CallbackFactory_Create_4(CallbackBind_142659dd0& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142659dd0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659dd0.
class CallbackBind_142659dd0
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PDB 1.10.155 0x142659dd0
bnet_UniquePtr_dtor_5 CallbackBind_142659dd0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_142659dd0

// @f4 0x142659e20
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2
namespace f4m_142659e30 {
class CallbackBind_142659e30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_6
{
public:
    ~bnet_UniquePtr_dtor_6();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659e30Ptr
{
public:
    ~CallbackBind_142659e30Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659e30* m_ptr;
    void (*m_deleter)(CallbackBind_142659e30*);
};

CallbackBind_142659e30Ptr bnet_CallbackFactory_Create_6(CallbackBind_142659e30& source);
bnet_UniquePtr_dtor_6 impl_UniquePtrFactory_StaticCast_3(CallbackBind_142659e30Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659e30.
class CallbackBind_142659e30
{
public:
    virtual bnet_UniquePtr_dtor_6 MakePtr();
};

// src: PDB 1.10.155 0x142659e30
bnet_UniquePtr_dtor_6 CallbackBind_142659e30::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_142659e30

// @f4 0x14265a0a0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265a0b0 {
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
}   // namespace f4m_14265a0b0

// @f4 0x14265a0e0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265a0f0 {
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
}   // namespace f4m_14265a0f0

// @f4 0x14265a120
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265a130 {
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
}   // namespace f4m_14265a130
