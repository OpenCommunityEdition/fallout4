#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <intrin.h>

// @f4 0x14266efa0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@b
namespace f4m_14266efb0 {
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
}   // namespace f4m_14266efb0

// @f4 0x14266efd0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@b
namespace f4m_14266efe0 {
// The base and bound vtables of the callback, and the engine callback allocator.
// src: RTTI, and the allocator is shared by every bnet callback clone
extern "C" char DAT_14303b2f8[];
extern "C" char DAT_14305f838[];
extern "C" void* (*impl_Memory_s_allocator)(size_t size);

// The stack scratch the callback factory keeps while it builds the clone.
// src: reasoned name
struct CallbackAllocState {
    volatile int32_t state;   // 0x00
    uint8_t pad04[12];        // 0x04
};

// The base half of the callback object: its vtable, the handler it copies from
// the source and the fields a fresh clone clears.  src: RTTI (bnet::Callback)
struct CallbackBase {
    void* vptr;                        // 0x000
    void* field008;                    // 0x008
    bool field010;                     // 0x010
    uint8_t pad011[7];                 // 0x011
    void* field018;                    // 0x018
    uint64_t field020;                 // 0x020
    uint8_t pad028[8];                 // 0x028
    void* field030;                    // 0x030
    bool field038;                     // 0x038
    uint8_t pad039[0x240 - 0x039];     // 0x039
    void* field240;                    // 0x240
    bool field248;                     // 0x248
    uint8_t pad249[0x448 - 0x249];     // 0x249

    CallbackBase(const CallbackBase& source)
        : vptr(DAT_14303b2f8)
        , field008(source.field008)
        , field010(source.field010)
        , field018(0)
        , field020(0xFFFFFFFFFFFFFFFFull)
        , field030(0)
        , field038(0)
        , field240(0)
        , field248(0)
    {
    }
};

// The bound callback: the base half plus the three pointers that bind it to the
// flow object.  src: RTTI (bnet::CallbackBind)
struct CallbackBind : CallbackBase {
    void* field448;   // 0x448
    void* field450;   // 0x450
    void* field458;   // 0x458

    CallbackBind(const CallbackBind& source)
        : CallbackBase(source)
    {
        vptr = DAT_14305f838;
        field448 = source.field448;
        field450 = source.field450;
        field458 = source.field458;
    }

    // The clone is taken from the engine's callback allocator.  src: reasoned name
    static void* operator new(size_t size) { return impl_Memory_s_allocator(size); }
};

// Installs a callback object into the holder.  src: reasoned name
extern "C" void* impl_UniquePtrFactory_Create(void* holder, void* object);

// Clones the source callback and installs the clone in the holder.
// src: reasoned name
void* bnet_CallbackFactory_Create(void* self, const CallbackBind* source)
{
    CallbackAllocState state;
    state.state = 0;

    CallbackBind* copy = new CallbackBind(*source);

    impl_UniquePtrFactory_Create(self, copy);
    return self;
}
}   // namespace f4m_14266efe0

// @f4 0x14266f090
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet
namespace f4m_14266f0a0 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_14266f0a0

// @f4 0x14266f0d0
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_14266f0e0 {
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
}   // namespace f4m_14266f0e0

// @f4 0x14266f100
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespon
namespace f4m_14266f110 {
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
}   // namespace f4m_14266f110

// @f4 0x14266f130
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessi
namespace f4m_14266f140 {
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

	class NewGameSessionFlow;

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

	class __multiple_inheritance NewGameSessionFlow;
}

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::NewGameSessionFlow> NewGameSessionFlowCallback;

// Builds the bound HTTP-response callback for NewGameSessionFlow and returns it by value
// (the caller's return slot is constructed in place; the dead [rsp] dword is its constructed flag).
NewGameSessionFlowCallback bnet_MakeCallback(bnet::NewGameSessionFlow* a_object, NewGameSessionFlowCallback::Method a_method)
{
	return NewGameSessionFlowCallback(a_object, a_method);
}
}   // namespace f4m_14266f140

// @f4 0x14266f190
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResp
namespace f4m_14266f1a0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
extern const void* DAT_14303b2f8[];
extern const void* DAT_14305f838[];

class NewGameSessionFlow;

struct ResponseId
{
    int64_t value;

    ResponseId() : value(-1) {}
};

// Fixed-capacity text buffer: an empty string on construction.
struct ResponseBody
{
    uint64_t length;
    char text[0x208];

    ResponseBody() : length(0) { text[0] = 0; }
};

struct ResponseHeader
{
    uint64_t length;
    char text[0x200];

    ResponseHeader() : length(0) { text[0] = 0; }
};

// Response details handed to the callback: starts out empty on every copy.
struct ResponseInfo
{
    uint64_t unk00;
    ResponseId unk08;
    uint64_t unk10;
    ResponseBody body;
    ResponseHeader header;

    ResponseInfo() : unk00(0) {}
};

struct ResponseCallback
{
    const void* const* vtable;
    void* context;
    bool enabled;
    ResponseInfo info;

    ResponseCallback(const ResponseCallback& other) : vtable(DAT_14303b2f8), context(other.context), enabled(other.enabled) {}

    static void* operator new(size_t size) { return impl_Memory_s_allocator(size); }
    static void operator delete(void* block);
};

// Bound callback: the response callback plus the flow object and member function to call.
struct SessionCallbackBind : ResponseCallback
{
    NewGameSessionFlow* flow;
    void* method;
    uint64_t methodAdjust;

    SessionCallbackBind(const SessionCallbackBind& other) : ResponseCallback(other)
    {
        vtable = DAT_14305f838;
        flow = other.flow;
        method = other.method;
        methodAdjust = other.methodAdjust;
    }

    SessionCallbackBind* impl_Memory_New_2() const;
};

// Copies the bound callback into a new heap block.
SessionCallbackBind* SessionCallbackBind::impl_Memory_New_2() const
{
    return new SessionCallbackBind(*this);
}
}   // namespace f4m_14266f1a0

// @f4 0x14266f230
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_14266f240 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305f838[];
}

struct _14266f240_Sub1 {
    uint64_t m00;
    _14266f240_Sub1() : m00((uint64_t)-1) {}
};

struct _14266f240_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266f240_Sub2() : m00(0), m08(0) {}
};

struct _14266f240_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14266f240_Sub1 s1;
    uint8_t pad28[8];
    _14266f240_Sub2 s2;
    uint8_t pad40[0x200];
    _14266f240_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14266f240_Base(_14266f240_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14266f240_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266f240_CallbackBind : public _14266f240_Base {
    _14266f240_Tail tail;

    _14266f240_CallbackBind(_14266f240_CallbackBind& o)
        : _14266f240_Base(o)
    {
        vtbl = DAT_14305f838;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266f240_CallbackBind* Clone_14266f240();
};

_14266f240_CallbackBind* _14266f240_CallbackBind::Clone_14266f240() {
    return new _14266f240_CallbackBind(*this);
}
}   // namespace f4m_14266f240

// @f4 0x14266f2e0
// ??$New@VLogEventRequest@EventLog@bnet@@AEBVGlobalInfo@3@AEB_KAEBQEBDW4EventType@EventLogType@3@_KV?$time_point@Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@23@@chrono@std@@PEBDA
namespace f4m_14266f2f0 {
extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet { namespace EventLog {
struct EventTime {
    int64_t ticks;
};

struct LogEventRequest_FUN_142676b30 {
    LogEventRequest_FUN_142676b30(const void* context, uint64_t productId, const char* path,
                                 uint64_t eventType, uint64_t reason, EventTime timestamp,
                                 const char* persistentUuid, const char* buid, const void* callback);
};
} }

bnet::EventLog::LogEventRequest_FUN_142676b30* impl_Memory_New_3(
    const void* context, const uint64_t& productId, const char* const& path,
    const uint64_t& eventType, const uint64_t& reason, const bnet::EventLog::EventTime& timestamp,
    const char* const& persistentUuid, const char* const& buid, const void* callback)
{
    return new (impl_Memory_s_allocator(0x23628)) bnet::EventLog::LogEventRequest_FUN_142676b30(
        context, productId, path, eventType, reason, timestamp, persistentUuid, buid, callback);
}
}   // namespace f4m_14266f2f0

// @f4 0x14266f3b0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@2@@?$UniquePtr@V?$Callbac
namespace f4m_14266f3c0 {
namespace bnet {

class BaseTarget_14266f3c0 {};
class DerivedSource_14266f3c0 : public BaseTarget_14266f3c0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266f3c0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14266f3c0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266f3c0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266f3c0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266f3c0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266f3c0>(static_cast<bnet::BaseTarget_14266f3c0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266f3c0

// @f4 0x14266f3e0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@2@@UniquePtrFactory@_impl
namespace f4m_14266f3f0 {
struct Request14266f3f0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14266f3f0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266f3f0 {
    Request14266f3f0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request14266f3f0* Request14266f3f0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_14266f3f0

// @f4 0x14266f950
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266f960 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14266f960

// @f4 0x14266f960
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266f970 {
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
}   // namespace f4m_14266f970

// @f4 0x14266f9a0
// ??1NewGameSessionFlow@bnet@@UEAA@XZ
namespace f4m_14266f9b0 {
extern void impl_Observable_Destroy(void*);
extern void ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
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
class bnet_NewGameSessionFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_NewGameSessionFlow_dtor(); };
// src: RTTI SuspendFlow destructor and its Job, IJobCollection and operation vtables, 0x14266f9b0
// src: RTTI 0x14266f9b0 (vtables in the code)
// The destructor of bnet::NewGameSessionFlow: removes its observers, releases its result, destroys the
// Observable<AsyncOperation, BNetError> base and the job queue, then runs the base destructor.
bnet_NewGameSessionFlow_dtor::~bnet_NewGameSessionFlow_dtor(){impl_Observable_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_14266f9b0

// @f4 0x14266faa0
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266fab0 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetNewGameSessionFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetNewGameSessionFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14266fab0

// @f4 0x14266fad0
// ??_GNewGameSessionFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266fae0 {
void bnet_NewGameSessionFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266fad0(void* apArg1, int apArg2)
{
    bnet_NewGameSessionFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266fae0

// @f4 0x14266fb00
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266fb10 {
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
}   // namespace f4m_14266fb10

// @f4 0x14266fb40
// ?Cancel@NewGameSessionFlow@bnet@@UEAAXXZ
namespace f4m_14266fb50 {
// The record that holds this part at 0x120 (virtual 0x20).
class FUN_14266fb50_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_14266fb50_Inner
{
    void bnet_NewGameSessionFlow_Cancel();
};

// Sends message 0x3000000000008 to the record.
void FUN_14266fb50_Inner::bnet_NewGameSessionFlow_Cancel()
{
    reinterpret_cast<FUN_14266fb50_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace f4m_14266fb50

// @f4 0x14266fb60
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_14266fb70 {
class CallbackBind_14266fb70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266fb70Ptr
{
public:
    ~CallbackBind_14266fb70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266fb70* m_ptr;
    void (*m_deleter)(CallbackBind_14266fb70*);
};

CallbackBind_14266fb70Ptr bnet_CallbackFactory_Create(const CallbackBind_14266fb70& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266fb70Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266fb70.
class CallbackBind_14266fb70
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14266fb70
bnet_UniquePtr_dtor_2 CallbackBind_14266fb70::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266fb70

// @f4 0x14266fbc0
// ?DoIsCompleted@NewGameSessionFlow@bnet@@EEBA_NXZ
namespace f4m_14266fbd0 {
extern "C" {
    bool detail_Composite_DoIsCompleted(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool bnet_NewGameSessionFlow_DoIsCompleted(TargetObject* self) {
    if (detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14266fbd0

// @f4 0x14266fbf0
// ?DoPump@NewGameSessionFlow@bnet@@EEAAXXZ
namespace f4m_14266fc00 {
struct SourceObject_14266fc00;
struct ListenerObject_14266fc00;
struct ResolvedHandle_14266fc00;
struct Cleanup_14266fc00;

struct ResolvedHandle_14266fc00
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
};

struct Cleanup_14266fc00
{
    ResolvedHandle_14266fc00* context;
    void (*callback)(void*);

    ~Cleanup_14266fc00()
    {
        if (callback != nullptr)
            callback(context);
    }
};

struct SourceObject_14266fc00
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;

    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
};

struct ListenerObject_14266fc00
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(const Cleanup_14266fc00& resolved) = 0;
};

struct NewGameSessionFlow
{
    uint64_t unk00;
    volatile long long refFlag;
    uint8_t unk10[0x130];
    void* cachedResult;
    SourceObject_14266fc00* source;
    uint64_t unk150;
    ListenerObject_14266fc00* listener;
    uint32_t unk160;
    volatile long state;

    void bnet_NewGameSessionFlow_DoPump();
};

void bnet_Sequence_DoPump(NewGameSessionFlow* owner);
Cleanup_14266fc00 impl_UniquePtrFactory_StaticCast_2(SourceObject_14266fc00** src);

static inline void DispatchResolved(ListenerObject_14266fc00* listener, const Cleanup_14266fc00& resolved)
{
    if (listener) {
        listener->unk18(resolved);
    } else {
        resolved.context->unk08();
    }
}

void NewGameSessionFlow::bnet_NewGameSessionFlow_DoPump()
{
    bnet_Sequence_DoPump(this);

    if ((_InterlockedOr(&this->state, 0)) != 0)
        return;

    if (this->source == 0)
        return;

    long long oldRef = _InterlockedOr64(&this->refFlag, 0);
    if (0x3000000000008i64 == oldRef)
        this->source->unk18Data = 0x3000000000008i64;

    this->cachedResult = this->source->unk18();

    DispatchResolved(this->listener, impl_UniquePtrFactory_StaticCast_2(&this->source));
}
}   // namespace f4m_14266fc00

// @f4 0x14266fce0
// ?GetProgress@NewGameSessionFlow@bnet@@UEBAMXZ
namespace f4m_14266fcf0 {
extern "C" float DAT_142c5bf74;
extern "C" float DAT_142c48d60;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float bnet_NewGameSessionFlow_GetProgress(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_14266fcf0

// @f4 0x14266fd00
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_14266fd10 {
class CallbackBind_14266fd10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266fd10Ptr
{
public:
    ~CallbackBind_14266fd10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266fd10* m_ptr;
    void (*m_deleter)(CallbackBind_14266fd10*);
};

CallbackBind_14266fd10Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266fd10& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266fd10Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266fd10.
class CallbackBind_14266fd10
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14266fd10
bnet_UniquePtr_dtor_2 CallbackBind_14266fd10::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266fd10

// @f4 0x14266fd60
// ?OnEventLogged@NewGameSessionFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14266fd70 {
namespace bnet {

class NewGameSessionFlow
{
public:
    void bnet_NewGameSessionFlow_OnEventLogged();

private:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    float progress;                   // 0x160
    volatile long pendingRequests;    // 0x164
};

// Completion of one of the flow's two first requests: half of the work is done and one request less is pending.
void NewGameSessionFlow::bnet_NewGameSessionFlow_OnEventLogged()
{
    progress += 0.5;
    _InterlockedExchangeAdd(&pendingRequests, -1);
}

}
}   // namespace f4m_14266fd70

// @f4 0x14266fd90
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VNewGameSessionFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266fda0 {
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
}   // namespace f4m_14266fda0
