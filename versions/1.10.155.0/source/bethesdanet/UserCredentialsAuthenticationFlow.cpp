#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1426564a0
// ??$?0V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@?$UniquePtr@VBaseCallback@bnet@@@bnet@@QEAA@$$QEAV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bne
namespace f4m_1426564b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Object* bnet_UniquePtr_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace f4m_1426564b0

// @f4 0x1426564c0
// ??$AllocateInstance@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_1426564d0 {
// impl_Memory_AllocateInstance: calls the function the global impl_Memory_s_allocator points to with 0x470.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance()
{
    impl_Memory_s_allocator(0x470);
}
}   // namespace f4m_1426564d0

// @f4 0x1426564d0
// ??$AllocateInstance@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_1426564e0 {
// impl_Memory_AllocateInstance_2: calls the function the global impl_Memory_s_allocator points to with 0xe88.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance_2()
{
    impl_Memory_s_allocator(0xe88);
}
}   // namespace f4m_1426564e0

// @f4 0x1426564e0
// ??$AllocateInstance@VBeamUserCredentialsAuthenticationRequest@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_1426564f0 {
// impl_Memory_AllocateInstance_3: calls the function the global impl_Memory_s_allocator points to with 0x22668.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance_3()
{
    impl_Memory_s_allocator(0x22668);
}
}   // namespace f4m_1426564f0

// @f4 0x1426564f0
// ??$AllocateInstance@VSessionAuthRequest@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_142656500 {
// impl_Memory_AllocateInstance_4: calls the function the global impl_Memory_s_allocator points to with 0x22670.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance_4()
{
    impl_Memory_s_allocator(0x22670);
}
}   // namespace f4m_142656500

// @f4 0x142656500
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?
namespace f4m_142656510 {
struct ScriptObject;
void impl_Memory_Deleter(ScriptObject* object);

typedef std::unique_ptr<ScriptObject, void (*)(ScriptObject*)> ScriptObjectPtr;

ScriptObjectPtr impl_UniquePtrFactory_Create(ScriptObject* object)
{
    return ScriptObjectPtr(object, impl_Memory_Deleter);
}
}   // namespace f4m_142656510

// @f4 0x142656530
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?
namespace f4m_142656540 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142656540

// @f4 0x142656560
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Ca
namespace f4m_142656570 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142656570

// @f4 0x142656590
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$
namespace f4m_1426565a0 {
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
}   // namespace f4m_1426565a0

// @f4 0x1426565c0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$
namespace f4m_1426565d0 {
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
OwnedPtr* impl_UniquePtrFactory_Create_2(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_3(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = impl_Memory_s_allocator(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor(memory, source) : nullptr;
    impl_UniquePtrFactory_Create_2(result, created);
    return result;
}
}   // namespace f4m_1426565d0

// @f4 0x142656620
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Cal
namespace f4m_142656630 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_142656630;
void bnet_Callback_ctor(BaseCb_142656630* self, const BaseCb_142656630* other);

struct __declspec(novtable) BaseCb_142656630 {
    virtual ~BaseCb_142656630();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142656630(const BaseCb_142656630& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class UserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142656630 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142656630(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::UserCredentialsAuthenticationFlow> BindT_142656630;

struct SharedPtr_142656630;
void impl_UniquePtrFactory_Create_2(SharedPtr_142656630* self, BindT_142656630* ptr);

struct SharedPtr_142656630 {
    void* p;
    SharedPtr_142656630(BindT_142656630* ptr) { impl_UniquePtrFactory_Create_2(this, ptr); }
    ~SharedPtr_142656630();
};

SharedPtr_142656630 Create_142656630(const BindT_142656630& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_142656630));
    return SharedPtr_142656630(new (mem) BindT_142656630(src));
}
}   // namespace f4m_142656630

// @f4 0x142656700
// ??$DefaultData@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_142656710 {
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
}   // namespace f4m_142656710

// @f4 0x142656750
// ??$Delete@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_142656760 {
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
}   // namespace f4m_142656760

// @f4 0x142656780
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Call
namespace f4m_142656790 {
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
}   // namespace f4m_142656790

// @f4 0x1426567b0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuth
namespace f4m_1426567c0 {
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
}   // namespace f4m_1426567c0

// @f4 0x1426567e0
// ??$Deleter@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426567f0 {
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
}   // namespace f4m_1426567f0

// @f4 0x142656810
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Cal
namespace f4m_142656820 {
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
}   // namespace f4m_142656820

// @f4 0x142656840
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAut
namespace f4m_142656850 {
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
}   // namespace f4m_142656850

// @f4 0x142656870
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2
namespace f4m_142656880 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305b670[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_142656880 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142656880 {
    uint8_t buf[0xA28];
    InnerObj_142656880() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_142656880();
};

struct SubA_142656880 {
    uint64_t f0;
    uint64_t f8;
    SubA_142656880() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142656880 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142656880() : ptr(0), flag(0) {}
};

struct CallbackBase_142656880 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142656880 inner;
    SubA_142656880 subA;
    SubBuf_142656880 subB;
    SubBuf_142656880 subC;

    CallbackBase_142656880()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142656880();
};

struct CallbackBind_142656880 : CallbackBase_142656880 {
    void* target;
    MemFnPtr_142656880 fn;

    CallbackBind_142656880(void* t, MemFnPtr_142656880 f) : CallbackBase_142656880(), target(t), fn(f) {
        vftable = DAT_14305b670;
    }
};

CallbackBind_142656880 bnet_MakeCallback(void* target, MemFnPtr_142656880 fn) {
    return CallbackBind_142656880(target, fn);
}
}   // namespace f4m_142656880

// @f4 0x142656920
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$C
namespace f4m_142656930 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305b638[];
}

struct _142656930_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142656930_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142656930_Sub1 {
    uint64_t m00;
    _142656930_Sub1() : m00((uint64_t)-1) {}
};

struct _142656930_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142656930_Sub2() : m00(0), m08(0) {}
};

struct _142656930_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142656930_Zero3 z;
    _142656930_Sub1 s1;
    uint8_t pad38[8];
    _142656930_Sub2 s2;
    uint8_t pad50[0x200];
    _142656930_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142656930_Base(const _142656930_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142656930_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142656930_CallbackBind : public _142656930_Base {
    _142656930_Tail tail;

    _142656930_CallbackBind(const _142656930_CallbackBind& o)
        : _142656930_Base(o)
    {
        vtbl = DAT_14305b638;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142656930_CallbackBind* Clone();
};

_142656930_CallbackBind* _142656930_CallbackBind::Clone() {
    return new _142656930_CallbackBind(*this);
}
}   // namespace f4m_142656930

// @f4 0x1426569d0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Call
namespace f4m_1426569e0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305b638[];
}

struct _1426569e0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426569e0_MovePair(_1426569e0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426569e0_Sub1 {
    uint64_t m00;
    _1426569e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426569e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426569e0_Sub2() : m00(0), m08(0) {}
};

struct _1426569e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426569e0_MovePair mp;
    uint64_t p28;
    _1426569e0_Sub1 s1;
    uint8_t pad38[8];
    _1426569e0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426569e0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426569e0_Base(_1426569e0_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426569e0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426569e0_CallbackBind : public _1426569e0_Base {
    _1426569e0_Tail tail;

    _1426569e0_CallbackBind(_1426569e0_CallbackBind& o)
        : _1426569e0_Base(o)
    {
        vtbl = DAT_14305b638;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426569e0_CallbackBind* MoveClone();
};

_1426569e0_CallbackBind* _1426569e0_CallbackBind::MoveClone() {
    return new _1426569e0_CallbackBind(*this);
}
}   // namespace f4m_1426569e0

// @f4 0x142656a90
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionA
namespace f4m_142656aa0 {
extern "C" __declspec(dllimport) void* __stdcall impl_Memory_s_allocator_2(int);

void bnet_CallbackBind_ctor(void*, void*);

void impl_Memory_New_3(void* apArg1)
{
    void* result = impl_Memory_s_allocator_2(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor(result, apArg1);
    }
}
}   // namespace f4m_142656aa0

// @f4 0x142656ac0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuth
namespace f4m_142656ad0 {
// Copies a bnet session-auth callback binding into a new heap block (UserCredentialsAuthenticationFlow).
// Reasoned: allocates sizeof(CallbackBind) through the bnet allocator and copy-constructs it.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
	class SessionAuthResult;
	class HttpResponseInfo;
	class __multiple_inheritance UserCredentialsAuthenticationFlow;
}

void* bnet_Callback_ctor(void* callback, const void* other);

namespace bnet
{
	template <class R, class I>
	class __declspec(novtable) Callback
	{
	public:
		Callback(const Callback& other) { bnet_Callback_ctor(this, &other); }
		virtual ~Callback();

		char m_body[0xe68];
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		CallbackBind(const CallbackBind& other) : C(other), m_listener(other.m_listener), m_fct(other.m_fct) {}

		L* m_listener;
		void (L::*m_fct)();
	};

	typedef CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>, UserCredentialsAuthenticationFlow> SessionAuthBind;
}

bnet::SessionAuthBind* impl_Memory_New_4(const bnet::SessionAuthBind& other)
{
	return new (impl_Memory_s_allocator(sizeof(bnet::SessionAuthBind))) bnet::SessionAuthBind(other);
}
}   // namespace f4m_142656ad0

// @f4 0x142656b50
// ??$New@VBeamUserCredentialsAuthenticationRequest@bnet@@AEBVGlobalInfo@2@AEAPEBDAEAPEBDAEAW4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V
namespace f4m_142656b60 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _FUN_1426c2f50 { public: _FUN_1426c2f50(void*,void*,void*,int,void*); };
_FUN_1426c2f50* impl_Memory_New_5(void* first,void* const& second,void* const& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426c2f50(first,second,third,fourth,fifth);
}
}   // namespace f4m_142656b60

// @f4 0x142656be0
// ??$New@VSessionAuthRequest@bnet@@AEBVGlobalInfo@2@AEAPEBDAEAPEBDPEBDAEAW4Platform@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2
namespace f4m_142656bf0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1426c2c90 { public: _FUN_1426c2c90(void*,void*,void*,void*,unsigned int,void*); };
_FUN_1426c2c90* impl_Memory_New_6(void* first,void* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,void* sixth) {
 return new(impl_Memory_s_allocator(0x22670)) _FUN_1426c2c90(first,second,third,fourth,fifth,sixth);
}
}   // namespace f4m_142656bf0

// @f4 0x142656c80
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCre
namespace f4m_142656c90 {
namespace bnet {

class BaseTarget_142656c90 {};
class DerivedSource_142656c90 : public BaseTarget_142656c90 {};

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
bnet::UniquePtr<bnet::BaseTarget_142656c90> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142656c90>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142656c90*))
{
    bnet::UniquePtr<bnet::DerivedSource_142656c90> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142656c90>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142656c90>(static_cast<bnet::BaseTarget_142656c90*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142656c90

// @f4 0x142656cb0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCre
namespace f4m_142656cc0 {
struct Request142656cc0;
// The completion callback.
void impl_Memory_Deleter_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142656cc0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142656cc0 {
    Request142656cc0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_3 as its callback.
Request142656cc0* Request142656cc0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_3, context, 0);
    return this;
}
}   // namespace f4m_142656cc0

// @f4 0x142656ce0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@2@@?
namespace f4m_142656cf0 {
namespace bnet {

class BaseTarget_142656cf0 {};
class DerivedSource_142656cf0 : public BaseTarget_142656cf0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142656cf0> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_142656cf0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142656cf0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142656cf0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142656cf0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142656cf0>(static_cast<bnet::BaseTarget_142656cf0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142656cf0

// @f4 0x142656d10
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@2@@U
namespace f4m_142656d20 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_142656d20

// @f4 0x142657060
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142657070 {
extern const void* const DAT_14305b670[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142657070(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305b670;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142657070

// @f4 0x1426570c0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@QEAA@AEAVUserCredentialsAuthenticationFlow@1@P821@EAAX_K$$QEAVSessionAuthR
namespace f4m_1426570d0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305b670[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _1426570d0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426570d0_Sub1 {
    uint64_t m00;
    _1426570d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426570d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426570d0_Sub2() : m00(0), m08(0) {}
};

struct _1426570d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426570d0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _1426570d0_CallbackBind : public _1426570d0_Base {
    uint64_t a40;
    _1426570d0_Sub1 s1;
    uint8_t padA50[8];
    _1426570d0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426570d0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426570d0_Pair fn;

    _1426570d0_CallbackBind(void* tgt, const _1426570d0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_1426570d0_CallbackBind::_1426570d0_CallbackBind(void* tgt, const _1426570d0_Pair* method)
    : _1426570d0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305b670;
    fn = *method;
}
}   // namespace f4m_1426570d0

// @f4 0x142657160
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_142657170 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305b670[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142657170_Sub1 {
    uint64_t m00;
    _142657170_Sub1() : m00((uint64_t)-1) {}
};

struct _142657170_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142657170_Sub2() : m00(0), m08(0) {}
};

struct _142657170_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142657170_Base(const _142657170_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142657170_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142657170_CallbackWrapper : public _142657170_Base {
    uint64_t a40;
    _142657170_Sub1 s1;
    uint8_t padA50[8];
    _142657170_Sub2 s2;
    uint8_t padA68[0x200];
    _142657170_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142657170_Tail tail;

    _142657170_CallbackWrapper(const _142657170_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142657170_CallbackWrapper::_142657170_CallbackWrapper(const _142657170_CallbackWrapper& o)
    : _142657170_Base(o)
    , a40(0)
{
    vtbl = DAT_14305b670;
    tail = o.tail;
}
}   // namespace f4m_142657170

// @f4 0x142657600
// ??1?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_142657610 {
struct CallbackBase_142657610 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142657610() {}
};

struct Callback_142657610 : public CallbackBase_142657610 {
    virtual ~Callback_142657610();
};

// src: PDB 1.10.155
Callback_142657610::~Callback_142657610() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142657610

// @f4 0x142657650
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_142657660 {
struct CallbackBase_142657660 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142657660() {}
};

struct Callback_142657660 : public CallbackBase_142657660 {
    virtual ~Callback_142657660();
};

// src: PDB 1.10.155
Callback_142657660::~Callback_142657660() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142657660

// @f4 0x1426576a0
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_1426576b0 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_1426576b0

// @f4 0x1426576e0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426576f0 {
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
}   // namespace f4m_1426576f0

// @f4 0x142657720
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142657730 {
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
}   // namespace f4m_142657730

// @f4 0x142657760
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142657770 {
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
}   // namespace f4m_142657770

// @f4 0x1426577b0
// ??4?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426577c0 {
struct CallbackOwnedPointer1426577c0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426577c0* MoveCallbackOwnedPointer_1426577c0(CallbackOwnedPointer1426577c0* destination, CallbackOwnedPointer1426577c0* source)
{
    const CallbackOwnedPointer1426577c0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426577c0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426577c0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426577c0

// @f4 0x142657820
// ??_G?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142657830 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class BeamAuthResult;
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

template class Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo>;

}
}   // namespace f4m_142657830

// @f4 0x142657890
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1426578a0 {
// src: placeholder name FUN_142657890 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426578a0)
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

void *FUN_142657890(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305b578;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426578a0

// @f4 0x142657900
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142657910 {
// src: placeholder name FUN_142657900 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_142657900(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142657910

// @f4 0x142657960
// ??_GUserCredentialsAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142657970 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142657960(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142657970

// @f4 0x142657990
// ?BaseClone@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1426579a0 {
// src: PC_PDB_2019 0x1426579a0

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

class Callback_1426579a0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426579a0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426579a0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426579a0

// @f4 0x142657a00
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_142657a10 {
// src: PDB 1.10.155

struct UniquePtr_142657a10 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142657a10() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142657a10& other)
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
    ~UniquePtr_142657a10() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142657a10 {
    uint8_t data[0x428];
};

struct BaseA_142657a10 { int a; };
struct BaseB_142657a10 { int b; };
struct TargetObj_142657a10 : BaseA_142657a10, BaseB_142657a10 {};

struct CallbackBind_142657a10 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142657a10 up;
    void* arg2;
    Arg3_142657a10 arg3;
    TargetObj_142657a10* obj;
    void (TargetObj_142657a10::*fn)(void*, UniquePtr_142657a10&, void*, const Arg3_142657a10&);

    void Call();
};

void CallbackBind_142657a10::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142657a10 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142657a10

// @f4 0x142657a90
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_142657aa0 {
extern "C" void bnet_Callback_DefaultData_2(void*);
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
void bnet_CallbackBind_Call(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData_2(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142657aa0

// @f4 0x142657af0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuth
namespace f4m_142657b00 {
class CallbackBind_142657b00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657b00Ptr
{
public:
    ~CallbackBind_142657b00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657b00* m_ptr;
    void (*m_deleter)(CallbackBind_142657b00*);
};

CallbackBind_142657b00Ptr bnet_CallbackFactory_Create(const CallbackBind_142657b00& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackBind_142657b00Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b00.
class CallbackBind_142657b00
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x142657b00
bnet_UniquePtr_dtor CallbackBind_142657b00::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142657b00

// @f4 0x142657b50
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseI
namespace f4m_142657b60 {
class CallbackBind_142657b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657b60Ptr
{
public:
    ~CallbackBind_142657b60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657b60* m_ptr;
    void (*m_deleter)(CallbackBind_142657b60*);
};

CallbackBind_142657b60Ptr bnet_CallbackFactory_Create_3(const CallbackBind_142657b60& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142657b60Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b60.
class CallbackBind_142657b60
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x142657b60
bnet_UniquePtr_dtor_4 CallbackBind_142657b60::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_142657b60

// @f4 0x142657bb0
// ?GetError@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_142657bc0 {
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* bnet_Callback_GetError(OwnedBlockI* self)
{
    return self->unk28;
}
}   // namespace f4m_142657bc0

// @f4 0x142657bc0
// ?GetOperationId@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_142657bd0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_142657bd0

// @f4 0x142657bd0
// ?GetStatus@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_142657be0 {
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
}   // namespace f4m_142657be0

// @f4 0x142657be0
// ?MakePtr@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_142657bf0 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142657bf0 {
    Result_142657bf0();
    Result_142657bf0(const Result_142657bf0& a_other);

    uint64_t unk00;  // 00
};

class Object_142657bf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142657bf0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142657bf0 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_142657bf0 Object_142657bf0::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142657bf0

// @f4 0x142657c00
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAu
namespace f4m_142657c10 {
class CallbackBind_142657c10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657c10Ptr
{
public:
    ~CallbackBind_142657c10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657c10* m_ptr;
    void (*m_deleter)(CallbackBind_142657c10*);
};

CallbackBind_142657c10Ptr bnet_CallbackFactory_Create_2(CallbackBind_142657c10& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackBind_142657c10Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c10.
class CallbackBind_142657c10
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x142657c10
bnet_UniquePtr_dtor CallbackBind_142657c10::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142657c10

// @f4 0x142657c60
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpRespons
namespace f4m_142657c70 {
class CallbackBind_142657c70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657c70Ptr
{
public:
    ~CallbackBind_142657c70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657c70* m_ptr;
    void (*m_deleter)(CallbackBind_142657c70*);
};

CallbackBind_142657c70Ptr bnet_CallbackFactory_Create_4(CallbackBind_142657c70& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_142657c70Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c70.
class CallbackBind_142657c70
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x142657c70
bnet_UniquePtr_dtor_4 CallbackBind_142657c70::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_142657c70

// @f4 0x142657cc0
// ?MoveData@?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VBeamAuthResult@bnet@@@2@XZ
namespace f4m_142657cd0 {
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
}   // namespace f4m_142657cd0

// @f4 0x142657d20
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142657d30 {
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
}   // namespace f4m_142657d30

// @f4 0x142657d60
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142657d70 {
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
}   // namespace f4m_142657d70

// @f4 0x142657da0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142657db0 {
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
}   // namespace f4m_142657db0
