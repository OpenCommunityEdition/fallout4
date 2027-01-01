#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14265ac60
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bn
namespace f4m_14265ac70 {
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
}   // namespace f4m_14265ac70

// @f4 0x14265ac90
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bn
namespace f4m_14265aca0 {
extern void* (*impl_Memory_s_allocator)(size_t a_size);  // bnet SDK allocator hook

namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class HttpResponseInfo;
	class __virtual_inheritance UnlinkAccountFlow;

	template <class R, class A>
	class Callback;

	// Owning handle to a heap callback.
	template <class R, class A>
	class CallbackPtr
	{
	public:
		~CallbackPtr();

		Callback<R, A>* callback;  // 00
	};

	// A fixed text buffer with its length.
	template <size_t N>
	struct FixedText
	{
		FixedText() : length(0) { text[0] = 0; }

		uint64_t length;   // 00
		char     text[N];  // 08
	};

	template <class R, class A>
	class Callback  // src: RTTI
	{
	public:
		Callback(const Callback& a_rhs) :
			context(a_rhs.context),
			enabled(a_rhs.enabled),
			unk18(0),
			requestID(static_cast<uint64_t>(-1))
		{
		}

		virtual ~Callback();
		virtual R Invoke(const A& a_arg) = 0;
		virtual CallbackPtr<R, A> Clone() const = 0;

		static void* operator new(size_t a_size) throw() { return impl_Memory_s_allocator(a_size); }
		static void operator delete(void* a_ptr);

		uint64_t       context;    // 008
		bool           enabled;    // 010
		uint64_t       unk18;      // 018
		uint64_t       requestID;  // 020
		uint64_t       unk28;      // 028
		FixedText<0x208> name;     // 030
		FixedText<0x200> detail;   // 240
	};

	template <class CB, class T>
	class CallbackBind;

	template <class R, class A, class T>
	class CallbackBind<Callback<R, A>, T> : public Callback<R, A>  // src: RTTI
	{
	public:
		typedef R (T::*Method)(const A&);

		CallbackBind(const CallbackBind& a_rhs) :
			Callback<R, A>(a_rhs),
			target(a_rhs.target),
			method(a_rhs.method)
		{
		}

		virtual R Invoke(const A& a_arg);
		virtual CallbackPtr<R, A> Clone() const;

		T*     target;  // 448
		Method method;  // 450
	};

	// Wraps a heap callback in an owning handle.
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> impl_UniquePtrFactory_Create(Callback<bnet_std::void_t, HttpResponseInfo>* a_callback);

	typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UnlinkAccountFlow> UnlinkResponseCallback;

	// src: reasoned - heap copy of an UnlinkAccountFlow HTTP response callback (RTTI names the classes)
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> bnet_CallbackFactory_Create(const UnlinkResponseCallback& a_callback)
	{
		return impl_UniquePtrFactory_Create(new UnlinkResponseCallback(a_callback));
	}
}
}   // namespace f4m_14265aca0

// @f4 0x14265ad50
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_
namespace f4m_14265ad60 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_14265ad60

// @f4 0x14265ad80
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBin
namespace f4m_14265ad90 {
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
}   // namespace f4m_14265ad90

// @f4 0x14265adb0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBin
namespace f4m_14265adc0 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_14265adc0

// @f4 0x14265ade0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V
namespace f4m_14265adf0 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_14265adf0

// @f4 0x14265ae40
// ??$DefaultData@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_14265ae50 {
// src: placeholder name bnet_Callback_DefaultData (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_14265ae50

// @f4 0x14265ae90
// ??$Delete@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@
namespace f4m_14265aea0 {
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
}   // namespace f4m_14265aea0

// @f4 0x14265aec0
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponse
namespace f4m_14265aed0 {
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
}   // namespace f4m_14265aed0

// @f4 0x14265aef0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$Uniq
namespace f4m_14265af00 {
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
}   // namespace f4m_14265af00

// @f4 0x14265af20
// ??$Deleter@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@
namespace f4m_14265af30 {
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
}   // namespace f4m_14265af30

// @f4 0x14265af50
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_14265af60 {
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
}   // namespace f4m_14265af60

// @f4 0x14265af80
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V?$Uni
namespace f4m_14265af90 {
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
}   // namespace f4m_14265af90

// @f4 0x14265afb0
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespo
namespace f4m_14265afc0 {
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
class UnlinkAccountFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::UnlinkAccountFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_4(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_14265afc0

// @f4 0x14265b050
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponse
namespace f4m_14265b060 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305c248[];
}

struct _14265b060_Sub1 {
    uint64_t m00;
    _14265b060_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b060_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b060_Sub2() : m00(0), m08(0) {}
};

struct _14265b060_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14265b060_Sub1 s1;
    uint8_t pad28[8];
    _14265b060_Sub2 s2;
    uint8_t pad40[0x200];
    _14265b060_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14265b060_Base(_14265b060_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14265b060_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b060_CallbackBind : public _14265b060_Base {
    _14265b060_Tail tail;

    _14265b060_CallbackBind(_14265b060_CallbackBind& o)
        : _14265b060_Base(o)
    {
        vtbl = DAT_14305c248;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b060_CallbackBind* Clone_14265b060();
};

_14265b060_CallbackBind* _14265b060_CallbackBind::Clone_14265b060() {
    return new _14265b060_CallbackBind(*this);
}
}   // namespace f4m_14265b060

// @f4 0x14265b100
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$U
namespace f4m_14265b110 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305c1d8[];
    extern void* DAT_14305c210[];
}

struct _14265b110_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14265b110_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14265b110_Sub1 {
    uint64_t m00;
    _14265b110_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b110_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b110_Sub2() : m00(0), m08(0) {}
};

struct _14265b110_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14265b110_Zero3 z;
    _14265b110_Sub1 s1;
    uint8_t pad38[8];
    _14265b110_Sub2 s2;
    uint8_t pad50[0x200];
    _14265b110_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14265b110_Base(const _14265b110_Base& o)
        : vtbl(DAT_14305c1d8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14265b110_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b110_CallbackBind : public _14265b110_Base {
    _14265b110_Tail tail;

    _14265b110_CallbackBind(const _14265b110_CallbackBind& o)
        : _14265b110_Base(o)
    {
        vtbl = DAT_14305c210;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b110_CallbackBind* Clone();
};

_14265b110_CallbackBind* _14265b110_CallbackBind::Clone() {
    return new _14265b110_CallbackBind(*this);
}
}   // namespace f4m_14265b110

// @f4 0x14265b1b0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V?$Uniq
namespace f4m_14265b1c0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305c1d8[];
    extern void* DAT_14305c210[];
}

struct _14265b1c0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14265b1c0_MovePair(_14265b1c0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14265b1c0_Sub1 {
    uint64_t m00;
    _14265b1c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b1c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b1c0_Sub2() : m00(0), m08(0) {}
};

struct _14265b1c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14265b1c0_MovePair mp;
    uint64_t p28;
    _14265b1c0_Sub1 s1;
    uint8_t pad38[8];
    _14265b1c0_Sub2 s2;
    uint8_t pad50[0x200];
    _14265b1c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14265b1c0_Base(_14265b1c0_Base& o)
        : vtbl(DAT_14305c1d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14265b1c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b1c0_CallbackBind : public _14265b1c0_Base {
    _14265b1c0_Tail tail;

    _14265b1c0_CallbackBind(_14265b1c0_CallbackBind& o)
        : _14265b1c0_Base(o)
    {
        vtbl = DAT_14305c210;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b1c0_CallbackBind* MoveClone();
};

_14265b1c0_CallbackBind* _14265b1c0_CallbackBind::MoveClone() {
    return new _14265b1c0_CallbackBind(*this);
}
}   // namespace f4m_14265b1c0

// @f4 0x14265b270
// ??$New@VAccountUnlinkingRequest@bnet@@VGlobalInfo@2@PEBDAEAW4AuthScheme@2@W4Platform@2@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@2@@Memory@_imp
namespace f4m_14265b280 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426c4a60 { public: _FUN_1426c4a60(void*,void*,int,int,void*); };
_FUN_1426c4a60* impl_Memory_New_5(void* first,void* const& second,const int& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426c4a60(first,second,third,fourth,fifth);
}
}   // namespace f4m_14265b280

// @f4 0x14265b300
// ??$New@VTokenUpgradeRequest@bnet@@VGlobalInfo@2@AEBVUser@2@AEAVUpgradeTokenInfo@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnl
namespace f4m_14265b310 {
extern void* (*impl_Memory_s_allocator)(size_t size);

class Object_FUN_1426c3f30
{
public:
    Object_FUN_1426c3f30(void* a, void* b, void* c, uint32_t d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22670];
};

Object_FUN_1426c3f30* impl_Memory_New_6(void* a, void* b, void* c, const uint32_t* d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_1426c3f30))) Object_FUN_1426c3f30(a, b, c, *d, e);
}
}   // namespace f4m_14265b310

// @f4 0x14265b390
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@2@@?$UniquePtr@V?$Callback
namespace f4m_14265b3a0 {
namespace bnet {

class BaseTarget_14265b3a0 {};
class DerivedSource_14265b3a0 : public BaseTarget_14265b3a0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265b3a0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14265b3a0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265b3a0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265b3a0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265b3a0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265b3a0>(static_cast<bnet::BaseTarget_14265b3a0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265b3a0

// @f4 0x14265b3c0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@2@@UniquePtrFactory@_impl@
namespace f4m_14265b3d0 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_14265b3d0

// @f4 0x14265b3f0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@
namespace f4m_14265b400 {
namespace bnet {

class BaseTarget_14265b400 {};
class DerivedSource_14265b400 : public BaseTarget_14265b400 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265b400> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_14265b400>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265b400*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265b400> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265b400>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265b400>(static_cast<bnet::BaseTarget_14265b400*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265b400

// @f4 0x14265b420
// ??$StaticCast@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@
namespace f4m_14265b430 {
struct Request14265b430;
// The completion callback.
void impl_Memory_Deleter_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request14265b430* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14265b430 {
    Request14265b430* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_3 as its callback.
Request14265b430* Request14265b430::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_3, context, 0);
    return this;
}
}   // namespace f4m_14265b430

// @f4 0x14265bea0
// ??1?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_14265beb0 {
struct CallbackBase_14265beb0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14265beb0() {}
};

struct Callback_14265beb0 : public CallbackBase_14265beb0 {
    virtual ~Callback_14265beb0();
};

// src: PDB 1.10.155
Callback_14265beb0::~Callback_14265beb0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14265beb0

// @f4 0x14265bef0
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAA@XZ
namespace f4m_14265bf00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14265bf00

// @f4 0x14265bf00
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAA@XZ
namespace f4m_14265bf10 {
struct CallbackBase_14265bf10 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14265bf10() {}
};

struct Callback_14265bf10 : public CallbackBase_14265bf10 {
    virtual ~Callback_14265bf10();
};

// src: PDB 1.10.155
Callback_14265bf10::~Callback_14265bf10() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14265bf10

// @f4 0x14265bf50
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265bf60 {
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
}   // namespace f4m_14265bf60

// @f4 0x14265bf90
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265bfa0 {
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
}   // namespace f4m_14265bfa0

// @f4 0x14265bfd0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265bfe0 {
struct Resource;

struct ResourceHolder
{
    Resource* resource;
    void (*release)(Resource*);
};

void bnet_UniquePtr_dtor_3(ResourceHolder* holder)
{
    if (holder->release)
        holder->release(holder->resource);
    holder->resource = 0;
}
}   // namespace f4m_14265bfe0

// @f4 0x14265c010
// ??1?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265c020 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265c020

// @f4 0x14265c050
// ??1UnlinkAccountFlow@bnet@@UEAA@XZ
namespace f4m_14265c060 {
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
class bnet_UnlinkAccountFlow_dtor : public ImplStorage, public ObservableStorage { public: unsigned __int64 field148; CallbackHandle callback; virtual ~bnet_UnlinkAccountFlow_dtor(); };
// src: RTTI UnlinkAccountFlow destructor and its Job, IJobCollection and operation vtables, 0x14265c060
bnet_UnlinkAccountFlow_dtor::~bnet_UnlinkAccountFlow_dtor(){ObservableStorage::field20=static_cast<unsigned __int64>(_InterlockedOr64(&this->JobStorage::field08,0));impl_Observable_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_14265c060

// @f4 0x14265c140
// ??4?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14265c150 {
struct CallbackOwnedPointer14265c150 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14265c150* MoveCallbackOwnedPointer_14265c150(CallbackOwnedPointer14265c150* destination, CallbackOwnedPointer14265c150* source)
{
    const CallbackOwnedPointer14265c150::Release sourceRelease = source->release;
    const CallbackOwnedPointer14265c150::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14265c150::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14265c150

// @f4 0x14265c1c0
// ??_G?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14265c1d0 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class UpgradeTokenResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>;

}
}   // namespace f4m_14265c1d0

// @f4 0x14265c230
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14265c240 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUnlinkAccountFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUnlinkAccountFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14265c240

// @f4 0x14265c260
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14265c270 {
// src: placeholder name FUN_14265c260 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14265c270)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14305c1d8;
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

void *FUN_14265c260(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305c1d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14265c270

// @f4 0x14265c2d0
// ??_GUnlinkAccountFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14265c2e0 {
void bnet_UnlinkAccountFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265c2d0(void* apArg1, int apArg2)
{
    bnet_UnlinkAccountFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265c2e0

// @f4 0x14265c300
// ?BaseClone@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_14265c310 {
// src: PC_PDB_2019 0x14265c310

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_14265c310 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14265c310> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14265c310::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14265c310

// @f4 0x14265c370
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAAXXZ
namespace f4m_14265c380 {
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
}   // namespace f4m_14265c380

// @f4 0x14265c3b0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAAXXZ
namespace f4m_14265c3c0 {
// src: PDB 1.10.155

struct UniquePtr_14265c3c0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14265c3c0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14265c3c0& other)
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
    ~UniquePtr_14265c3c0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14265c3c0 {
    uint8_t data[0x428];
};

struct BaseA_14265c3c0 { int a; };
struct BaseB_14265c3c0 { int b; };
struct TargetObj_14265c3c0 : BaseA_14265c3c0, BaseB_14265c3c0 {};

struct CallbackBind_14265c3c0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14265c3c0 up;
    void* arg2;
    Arg3_14265c3c0 arg3;
    TargetObj_14265c3c0* obj;
    void (TargetObj_14265c3c0::*fn)(void*, UniquePtr_14265c3c0&, void*, const Arg3_14265c3c0&);

    void Call();
};

void CallbackBind_14265c3c0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14265c3c0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14265c3c0

// @f4 0x14265c440
// ?Cancel@UnlinkAccountFlow@bnet@@UEAAXXZ
namespace f4m_14265c450 {
// The block whose flag byte at offset 0x41 this accessor sets.
struct OwnedBlockQ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    unsigned char unk40;
    unsigned char unk41;
};

// Sets the block's flag byte at offset 0x41.
void bnet_UnlinkAccountFlow_Cancel(OwnedBlockQ* self)
{
    self->unk41 = 1;
}
}   // namespace f4m_14265c450

// @f4 0x14265c450
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_14265c460 {
class CallbackBind_14265c460;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c460Ptr
{
public:
    ~CallbackBind_14265c460Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c460* m_ptr;
    void (*m_deleter)(CallbackBind_14265c460*);
};

CallbackBind_14265c460Ptr bnet_CallbackFactory_Create(const CallbackBind_14265c460& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast(CallbackBind_14265c460Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c460.
class CallbackBind_14265c460
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PDB 1.10.155 0x14265c460
bnet_UniquePtr_dtor_5 CallbackBind_14265c460::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14265c460

// @f4 0x14265c4b0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@b
namespace f4m_14265c4c0 {
class CallbackBind_14265c4c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c4c0Ptr
{
public:
    ~CallbackBind_14265c4c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c4c0* m_ptr;
    void (*m_deleter)(CallbackBind_14265c4c0*);
};

CallbackBind_14265c4c0Ptr bnet_CallbackFactory_Create_3(const CallbackBind_14265c4c0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_14265c4c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c4c0.
class CallbackBind_14265c4c0
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x14265c4c0
bnet_UniquePtr_dtor CallbackBind_14265c4c0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14265c4c0

// @f4 0x14265c510
// ?DoPump@UnlinkAccountFlow@bnet@@MEAAXXZ
namespace f4m_14265c520 {
extern "C" {
    void bnet_Job_Abort(void* self);
    void bnet_Sequence_DoPump(void* self);
}

struct TargetObject {
    uint8_t unk000[0x161];
    uint8_t flag_161;
};

void bnet_UnlinkAccountFlow_DoPump(TargetObject* self) {
    if (self->flag_161 != 0) {
        bnet_Job_Abort(self);
    }
    bnet_Sequence_DoPump(self);
}
}   // namespace f4m_14265c520

// @f4 0x14265c570
// ?GetProgress@UnlinkAccountFlow@bnet@@UEBAMXZ
namespace f4m_14265c580 {
extern "C" float DAT_142c48d60;

struct VTable_14265c580 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*func28)(void*);
};

struct Obj_14265c580 {
    uint8_t unk00[0x44];
    float unk44;
};

extern "C" float bnet_UnlinkAccountFlow_GetProgress(Obj_14265c580* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    VTable_14265c580* vtbl = *reinterpret_cast<VTable_14265c580**>(base);
    if (vtbl->func28(base)) {
        return DAT_142c48d60;
    }
    return self->unk44;
}
}   // namespace f4m_14265c580

// @f4 0x14265c5c0
// ?MakePtr@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@2@
namespace f4m_14265c5d0 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_14265c5d0 {
    Result_14265c5d0();
    Result_14265c5d0(const Result_14265c5d0& a_other);

    uint64_t unk00;  // 00
};

class Object_14265c5d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_14265c5d0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_14265c5d0 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_14265c5d0 Object_14265c5d0::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_14265c5d0

// @f4 0x14265c5e0
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_14265c5f0 {
class CallbackBind_14265c5f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c5f0Ptr
{
public:
    ~CallbackBind_14265c5f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c5f0* m_ptr;
    void (*m_deleter)(CallbackBind_14265c5f0*);
};

CallbackBind_14265c5f0Ptr bnet_CallbackFactory_Create_2(CallbackBind_14265c5f0& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast(CallbackBind_14265c5f0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c5f0.
class CallbackBind_14265c5f0
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PDB 1.10.155 0x14265c5f0
bnet_UniquePtr_dtor_5 CallbackBind_14265c5f0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14265c5f0

// @f4 0x14265c640
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult
namespace f4m_14265c650 {
class CallbackBind_14265c650;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c650Ptr
{
public:
    ~CallbackBind_14265c650Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c650* m_ptr;
    void (*m_deleter)(CallbackBind_14265c650*);
};

CallbackBind_14265c650Ptr bnet_CallbackFactory_Create_4(CallbackBind_14265c650& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_14265c650Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c650.
class CallbackBind_14265c650
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x14265c650
bnet_UniquePtr_dtor CallbackBind_14265c650::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_14265c650

// @f4 0x14265c6a0
// ?MoveData@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VUpgradeTokenResult@bnet@@@2@XZ
namespace f4m_14265c6b0 {
// src: placeholder name bnet_Callback_MoveData (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_14265c6b0

// @f4 0x14265c700
// ?OnAccountUnlinked@UnlinkAccountFlow@bnet@@IEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14265c710 {
struct Field150_14265c710 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Invocable_14265c710 {
    virtual void unk00();
    virtual void invoke();
};

struct Field150_14265c710;
struct Holder_14265c710;
Holder_14265c710* impl_UniquePtrFactory_StaticCast_3(Holder_14265c710* holder, Field150_14265c710** field);

struct Holder_14265c710 {
    Invocable_14265c710* target;
    void (*callback)(void* target);
    Holder_14265c710(Field150_14265c710** field, Holder_14265c710*& out) { out = impl_UniquePtrFactory_StaticCast_3(this, field); }
    ~Holder_14265c710()
    {
        if (callback != 0)
            callback(target);
    }
};

struct Dispatcher_14265c710 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void dispatch(Holder_14265c710* holder);
};

struct Object_14265c710 {
    uint8_t unk000[0x148];
    Dispatcher_14265c710* dispatcher;
    Field150_14265c710* field150;
    uint8_t unk158[9];
    uint8_t flag161;
};


void bnet_Callback_SetStatus(Field150_14265c710* field, void* data);

// src: PC_PDB_2019 0x14265c710
void bnet_UnlinkAccountFlow_OnAccountUnlinked(Object_14265c710* object, void* arg2, void* arg3, void* arg4, void* arg5)
{
    if (arg4 != 0)
    {
        object->field150->unk18 = arg4;
        bnet_Callback_SetStatus(object->field150, arg5);
    }

    if (object->flag161 != 0)
        object->field150->unk18 = (void*)0x3000000000008ULL;

    Holder_14265c710* result;
    Holder_14265c710 holder(&object->field150, result);

    if (object->dispatcher != 0)
        object->dispatcher->dispatch(result);
    else
        result->target->invoke();
}
}   // namespace f4m_14265c710

// @f4 0x14265c7a0
// ?OnCompletion@UnlinkAccountFlow@bnet@@AEAAXXZ
namespace f4m_14265c7b0 {
// src: reasoned from the bnet HttpRequest/CallbackBind symbols in the same
// translation unit (f4blk_142650000); the target itself has no PDB name.
namespace bnet {
struct HeldObject { char pad[0x18]; unsigned long long flags; };
struct VT3 { void (*s[4])(void*, void*); };
struct VO3 { void* vtable; };
struct VT1 { void (*s[2])(void*); };
struct VO1 { void* vtable; };
struct Target { char pad0[0x148]; VO3* receiver; HeldObject* obj; char pad158[9]; char flag161; };
struct ScopedPtr { void* obj; void (*release)(void*); ~ScopedPtr(){if(release)release(obj);} };
ScopedPtr impl_UniquePtrFactory_StaticCast_3(void* src);

// The held object goes to the receiver, or straight back when there is none.
static __forceinline void Dispatch(Target* self, const ScopedPtr& held)
{
    VO3* receiver = self->receiver;
    if (receiver) { VT3* vt = (VT3*)receiver->vtable; vt->s[3](receiver, (void*)&held); }
    else { VO1* o = (VO1*)held.obj; VT1* vt = (VT1*)o->vtable; vt->s[1](o); }
}

void bnet_UnlinkAccountFlow_OnCompletion(Target* self)
{
    if (self->flag161) self->obj->flags = 0x3000000000008ull;
    Dispatch(self, impl_UniquePtrFactory_StaticCast_3(&self->obj));
}
}
}   // namespace f4m_14265c7b0

// @f4 0x14265ca40
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265ca50 {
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
}   // namespace f4m_14265ca50

// @f4 0x14265ca80
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VUnlinkAccountFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265ca90 {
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
}   // namespace f4m_14265ca90

// @f4 0x14265cac0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUnlinkAccountFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265cad0 {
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
}   // namespace f4m_14265cad0

// @f4 0x14265cb00
// ?reset@?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265cb10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265cb10
