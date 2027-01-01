#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <vector>
#include <cstdint>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x1425fd250
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425fd260 {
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
}   // namespace f4m_1425fd260

// @f4 0x1425fd280
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425fd290 {
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304e348[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(DAT_14303b2f8), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = DAT_14304e348;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void impl_UniquePtrFactory_Create(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    impl_UniquePtrFactory_Create(handler, callback);
    return handler;
}
}   // namespace f4m_1425fd290

// @f4 0x1425fd330
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1425fd340 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void* DAT_14304e348[];
void impl_UniquePtrFactory_Create(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = DAT_14304e348;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return impl_Memory_s_allocator(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: reasoned name 0x1425fd340
CallbackHandle CloneHttpResponseCallback(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    impl_UniquePtrFactory_Create(&out, copy);
    return out;
}
}   // namespace f4m_1425fd340

// @f4 0x1425fd3e0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425fd3f0 {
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
}   // namespace f4m_1425fd3f0

// @f4 0x1425fd410
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425fd420 {
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304e380[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(DAT_14303b2f8), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = DAT_14304e380;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void impl_UniquePtrFactory_Create_2(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_2(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    impl_UniquePtrFactory_Create_2(handler, callback);
    return handler;
}
}   // namespace f4m_1425fd420

// @f4 0x1425fd4c0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1425fd4d0 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<void_t, HttpResponseInfo>, lambda>, const CallbackWrapper&>:
// heap-copies a callback wrapper (vtables from the RTTI names in the exe) and hands it to UniquePtrFactory::Create.
// The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // allocator
extern const void* const DAT_14303b2f8[];               // ??_7?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@6B@
extern const void* const DAT_14304e380[];               // ??_7?$CallbackWrapper@...<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@6B@

namespace bnet_std
{
    struct void_t
    {
        __int64 m_value;
    };
}

namespace bnet
{

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo()
        {
            m_statusCode = -1;
            m_headersLength = 0;
            m_headers[0] = 0;
            m_bodyLength = 0;
            m_body[0] = 0;
        }

        __int64 m_statusCode;               // 000
        __int64 m_contentLength;            // 008
        unsigned __int64 m_headersLength;   // 010
        char m_headers[0x208];              // 018
        unsigned __int64 m_bodyLength;      // 220
        char m_body[0x200];                 // 228
    };

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr()
        {
            if (m_ptr)
                m_deleter(m_ptr);
        }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    struct VoidHttpCallback
    {
        VoidHttpCallback(const VoidHttpCallback& other)
            : m_vtable(DAT_14303b2f8), m_context(other.m_context), m_dataSet(other.m_dataSet), m_result(other.m_result)
        {
        }

        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        bnet_std::void_t m_result;          // 018
        HttpResponseInfo m_info;            // 020
    };

    struct HttpResponseLambda
    {
        void* m_capture;
    };

    struct VoidHttpCallbackWrapper : public VoidHttpCallback
    {
        VoidHttpCallbackWrapper(const VoidHttpCallbackWrapper& other) : VoidHttpCallback(other)
        {
            m_vtable = DAT_14304e380;
            m_lambda = other.m_lambda;
        }

        HttpResponseLambda m_lambda;        // 448
    };

    UniquePtr<VoidHttpCallbackWrapper> impl_UniquePtrFactory_Create_2(VoidHttpCallbackWrapper* ptr);   // _impl::UniquePtrFactory::Create<T>

    UniquePtr<VoidHttpCallbackWrapper> bnet_CallbackFactory_Create_3(const VoidHttpCallbackWrapper& arg1)
    {
        return impl_UniquePtrFactory_Create_2(new (impl_Memory_s_allocator(sizeof(VoidHttpCallbackWrapper))) VoidHttpCallbackWrapper(arg1));
    }
}
}   // namespace f4m_1425fd4d0

// @f4 0x1425fd570
// ??$Create@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_1425fd580 {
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
}   // namespace f4m_1425fd580

// @f4 0x1425fd5a0
// ??$Create@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_1425fd5b0 {
// bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda> (vtable names from RTTI), as far as used here.
struct CallbackWrapper_1425fd5b0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_1425fd5b0)(unsigned long long a_size);
extern AllocateHook_1425fd5b0 impl_Memory_s_allocator;

typedef std::unique_ptr<CallbackWrapper_1425fd5b0, void (*)(CallbackWrapper_1425fd5b0*)> CallbackPtr_1425fd5b0;

CallbackWrapper_1425fd5b0* bnet_CallbackWrapper_ctor(void* a_memory, const CallbackWrapper_1425fd5b0& a_other);
CallbackPtr_1425fd5b0 impl_UniquePtrFactory_Create_3(CallbackWrapper_1425fd5b0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_1425fd5b0 bnet_CallbackFactory_Create_4(const CallbackWrapper_1425fd5b0& a_other)
{
	void* memory = impl_Memory_s_allocator(0xe88);
	return impl_UniquePtrFactory_Create_3(memory ? bnet_CallbackWrapper_ctor(memory, a_other) : 0);
}
}   // namespace f4m_1425fd5b0

// @f4 0x1425fd600
// ??$Create@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425fd610 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocator
	extern const void* const DAT_14304e310;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void bnet_Callback_ctor(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> impl_UniquePtrFactory_Create_3(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			bnet_Callback_ctor(this, &other);
			m_vftable = &DAT_14304e310;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> bnet_CallbackFactory_Create_5(const SessionAuthCallbackWrapper& arg1)
	{
		return impl_UniquePtrFactory_Create_3(new (impl_Memory_s_allocator(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace f4m_1425fd610

// @f4 0x1425fd760
// ??$Delete@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425fd770 {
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
}   // namespace f4m_1425fd770

// @f4 0x1425fd790
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425fd7a0 {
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
}   // namespace f4m_1425fd7a0

// @f4 0x1425fd7c0
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425fd7d0 {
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
}   // namespace f4m_1425fd7d0

// @f4 0x1425fd7f0
// ??$Delete@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425fd800 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd800

// @f4 0x1425fd820
// ??$Deleter@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425fd830 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fd830

// @f4 0x1425fd850
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1425fd860 {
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
}   // namespace f4m_1425fd860

// @f4 0x1425fd880
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1425fd890 {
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
}   // namespace f4m_1425fd890

// @f4 0x1425fd8b0
// ??$Deleter@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callbac
namespace f4m_1425fd8c0 {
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
}   // namespace f4m_1425fd8c0

// @f4 0x1425fd8e0
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1425fd8f0 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* DAT_14304e348[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_14304e348;
    self->field448 = *source;
    return self;
}
}   // namespace f4m_1425fd8f0

// @f4 0x1425fd930
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1425fd940 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* DAT_14304e380[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_2(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_14304e380;
    self->field448 = *source;
    return self;
}
}   // namespace f4m_1425fd940

// @f4 0x1425fd980
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResp
namespace f4m_1425fd990 {
void bnet_CallbackWrapper_ctor_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 bnet_MakeCallback_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	bnet_CallbackWrapper_ctor_2(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace f4m_1425fd990

// @f4 0x1425fd9a0
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425fd9b0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e348[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e348;
        lambda = other.lambda;
    }

    CallbackWrapper* impl_Memory_New() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::impl_Memory_New() const
{
    return new (impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fd9b0

// @f4 0x1425fda20
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425fda30 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e348[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e348;
        lambda = other.lambda;
    }

    CallbackWrapper* impl_Memory_New_2() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::impl_Memory_New_2() const
{
    return new (impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fda30

// @f4 0x1425fdab0
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425fdac0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e380[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e380;
        lambda = other.lambda;
    }

    CallbackWrapper* impl_Memory_New_3() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::impl_Memory_New_3() const
{
    return new (impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fdac0

// @f4 0x1425fdb30
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425fdb40 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_14304e380[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_14304e380;
        lambda = other.lambda;
    }

    CallbackWrapper* impl_Memory_New_4() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::impl_Memory_New_4() const
{
    return new (impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1425fdb40

// @f4 0x1425fdbc0
// ??$New@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callb
namespace f4m_1425fdbd0 {
extern void* (*impl_Memory_s_allocator)(uint32_t);

void bnet_CallbackWrapper_ctor(void* buffer, void* object);

void impl_Memory_New_5(void* object)
{
    void* buffer = impl_Memory_s_allocator(0xe88);
    if (buffer != NULL)
        bnet_CallbackWrapper_ctor(buffer, object);
}
}   // namespace f4m_1425fdbd0

// @f4 0x1425fdbf0
// ??$New@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425fdc00 {
// bnet callback factory instance for CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>: heap-copies
// the wrapper. The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
extern const void* const DAT_14304e310[];               // ??_7?$CallbackWrapper@...<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@6B@

namespace bnet
{
    // Callback<SessionAuthResult, HttpResponseInfo>: vtable, context, result flag, result, response info.
    struct SessionAuthCallback
    {
        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        char m_payload[0xE70 - 0x18];       // 018
    };

    // Callback<SessionAuthResult, HttpResponseInfo> copy constructor
    SessionAuthCallback* bnet_Callback_ctor(SessionAuthCallback* apThis, const SessionAuthCallback* apOther);

    // The captures of the lambda.
    struct SessionAuthLambda
    {
        void* m_capture0;
        void* m_capture1;
        void* m_capture2;
    };

    struct SessionAuthCallbackWrapper : public SessionAuthCallback
    {
        SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
        {
            bnet_Callback_ctor(this, &other);
            m_vtable = DAT_14304e310;
            m_lambda = other.m_lambda;
        }

        SessionAuthLambda m_lambda;         // E70
    };

    SessionAuthCallbackWrapper* impl_Memory_New_6(const SessionAuthCallbackWrapper& arOther)
    {
        return new (impl_Memory_s_allocator(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arOther);
    }
}
}   // namespace f4m_1425fdc00

// @f4 0x1425fdc90
// ??$SetSessionToken@VToken@Session@bnet@@@InternalUser@bnet@@QEAAX$$QEAVToken@Session@1@@Z
namespace f4m_1425fdca0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x578];
    unsigned char m578; // +0x578
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7cf];
    void* m7f0; // +0x7f0
    void* m7f8; // +0x7f8
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7cf];
    void* m7f0; // +0x7f0
    void* m7f8; // +0x7f8
};

void detail_FixedString_Append(Object2*, void*, void*);

void bnet_InternalUser_SetSessionToken(Object* apArg1, Object3* apArg2)
{
    Object2* sub = (Object2*)&apArg1->m578;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* value2 = apArg2->m0;
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value2 = &apArg2->m20;
    }
    detail_FixedString_Append(sub, value2, apArg2->m18);
    sub->m7f0 = apArg2->m7f0;
    sub->m7f8 = apArg2->m7f8;
}
}   // namespace f4m_1425fdca0

// @f4 0x1425fdd00
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@
namespace f4m_1425fdd10 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425fdd10 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425fdd10;

Owner bnet_UniquePtr_StaticCast(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace f4m_1425fdd10

// @f4 0x1425fdd30
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@
namespace f4m_1425fdd40 {
extern const char impl_Memory_Deleter_5[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_5, key, 0);
    return self;
}
}   // namespace f4m_1425fdd40

// @f4 0x1425fdd60
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@
namespace f4m_1425fdd70 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425fdd70 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425fdd70;

Owner bnet_UniquePtr_StaticCast_2(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace f4m_1425fdd70

// @f4 0x1425fdd90
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@
namespace f4m_1425fdda0 {
struct Request1425fdda0;
// The completion callback.
void impl_Memory_Deleter_6(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request1425fdda0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425fdda0 {
    Request1425fdda0* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_6 as its callback.
Request1425fdda0* Request1425fdda0::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_6, context, 0);
    return this;
}
}   // namespace f4m_1425fdda0

// @f4 0x1425fddc0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec093095206
namespace f4m_1425fddd0 {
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

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_3(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1425fddd0

// @f4 0x1425fddf0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec093095206
namespace f4m_1425fde00 {
extern const char impl_Memory_Deleter_7[];
void bnet_UniquePtr_StaticCast_3(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_3(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_3(self, input, impl_Memory_Deleter_7, key, 0);
    return self;
}
}   // namespace f4m_1425fde00

// @f4 0x1425fdfe0
// ??0?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1425fdff0 {
namespace bnet
{
    // only names the callback's result type (it appears in the vtable's name)
    class SessionAuthResult;

    // the stored session result; its out-of-line copy constructor (0x1425fe900) has no map name
    class SessionAuthResult_FUN_1425fe900
    {
    public:
        SessionAuthResult_FUN_1425fe900(const SessionAuthResult_FUN_1425fe900& rhs);
        ~SessionAuthResult_FUN_1425fe900();

        void* pAlign;
        char data[0xa20];
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }
        ~TextBuffer() {}

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x208> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();
    };

    template <class Result>
    struct CallbackResult;

    template <>
    struct CallbackResult<SessionAuthResult>
    {
        typedef SessionAuthResult_FUN_1425fe900 Type;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        Callback(const Callback& rhs);
        virtual void Invoke();

        void* pOwner;
        bool bActive;
        typename CallbackResult<Result>::Type kResult;
        void* pUserData;
        Response kResponse;
    };
}

// 0x1425fdff0: Callback<SessionAuthResult, HttpResponseInfo> copy constructor
template <>
bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::Callback(const Callback& rhs)
    : pOwner(rhs.pOwner), bActive(rhs.bActive), kResult(rhs.kResult), pUserData(rhs.pUserData)
{
}
}   // namespace f4m_1425fdff0

// @f4 0x1425fe070
// ??0?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425fe080 {
// vftable of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>.  src: RTTI
extern const void* const DAT_14304e2d8[];

struct PendingResult1425fe080 {
    void Reset()
    {
        result = NULL;
        id = -1;
    }

    void* result;  // 00
    int64_t id;    // 08
};

struct Request1425fe080 {
    char data[0xa28];
};
// The request's constructor.
void bnet_SessionAuthResult_ctor(Request1425fe080* request);

// Stand-in for bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>.
struct AuthCallback1425fe080 {
    const void* const* vftable;  // 000
    void* context;               // 008
    bool enabled;                // 010
    char pad011[7];
    Request1425fe080 request;    // 018
    PendingResult1425fe080 pending;  // A40
    char padA50[8];
    void* bufferA58;             // A58
    bool flagA60;                // A60
    char padA61[0x207];
    void* bufferC68;             // C68
    bool flagC70;                // C70

    AuthCallback1425fe080* bnet_Callback_ctor_2(const AuthCallback1425fe080& other);
};

// Constructor from another callback's target (context and enabled flag); the request and results start empty.
AuthCallback1425fe080* AuthCallback1425fe080::bnet_Callback_ctor_2(const AuthCallback1425fe080& other)
{
    vftable = DAT_14304e2d8;
    context = other.context;
    enabled = other.enabled;
    bnet_SessionAuthResult_ctor(&request);
    pending.Reset();
    bufferA58 = NULL;
    flagA60 = false;
    bufferC68 = NULL;
    flagC70 = false;
    return this;
}
}   // namespace f4m_1425fe080

// @f4 0x1425fe0e0
// ??0?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEAA@XZ
namespace f4m_1425fe0f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
};

extern unsigned char DAT_14304e2d8[];
void bnet_SessionAuthResult_ctor(void*);

void* bnet_Callback_ctor_3(Object* apArg1)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_14304e2d8;
    bnet_SessionAuthResult_ctor(&apArg1->m18);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    return apArg1;
}
}   // namespace f4m_1425fe0f0

// @f4 0x1425fe360
// ??0?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1425fe370 {
extern "C" void bnet_Callback_ctor(void* self);
extern "C" void* DAT_14304e310;

struct CallbackWrapper_1425fe370 {
    uint64_t unk00;
    uint8_t unk08[0xe68];
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
};

extern "C" CallbackWrapper_1425fe370* bnet_CallbackWrapper_ctor_3(CallbackWrapper_1425fe370* self, CallbackWrapper_1425fe370* other)
{
    bnet_Callback_ctor(self);
    *(void**)self = &DAT_14304e310;
    self->unkE70 = other->unkE70;
    self->unkE78 = other->unkE78;
    self->unkE80 = other->unkE80;
    return self;
}
}   // namespace f4m_1425fe370

// @f4 0x1425fe3c0
// ??0?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@QEAA@$$QEAV<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@Z
namespace f4m_1425fe3d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
    uint8_t padc71[0x1ff];
    void* me70; // +0xe70
    void* me78; // +0xe78
    void* me80; // +0xe80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char DAT_14304e2d8[];
extern unsigned char DAT_14304e310[];
void bnet_SessionAuthResult_ctor(void*, void*);

void* bnet_CallbackWrapper_ctor_2(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_14304e2d8;
    bnet_SessionAuthResult_ctor(&apArg1->m18, apArg2);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    apArg1->m0 = DAT_14304e310;
    apArg1->me70 = apArg2->m0;
    apArg1->me78 = apArg2->m8;
    apArg1->me80 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1425fe3d0

// @f4 0x1425fe460
// ??0?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425fe470 {
struct AuthenticationFlow;

struct CallbackHeader
{
    const void* vtable;
    int64_t requestId;
    bool cancelled;
};

struct ResponseState
{
    uint8_t storage[0xa28];
};

template <size_t Capacity>
struct InlineText
{
    uint64_t length;
    char text[Capacity];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct ResponseMetadata
{
    uint64_t completionTime;
    int64_t responseId;
    uint64_t responseFlags;

    void Reset()
    {
        memset(&completionTime, 0, sizeof(completionTime));
        responseId = -1;
    }
};

struct CallbackMethod
{
    void* function;
    intptr_t thisAdjustment;
};

struct AuthenticationCallback
{
    CallbackHeader header;
    ResponseState response;
    ResponseMetadata metadata;
    InlineText<0x208> responseText;
    InlineText<0x200> diagnosticText;
    AuthenticationFlow* receiver;
    CallbackMethod method;
};

extern const void* DAT_14304e2d8[];
extern const void* DAT_14304e310[];
void bnet_SessionAuthResult_ctor(ResponseState* response);

AuthenticationCallback* bnet_CallbackWrapper_ctor(AuthenticationCallback* callback, const AuthenticationCallback& source)
{
    callback->header.vtable = DAT_14304e2d8;
    callback->header.requestId = source.header.requestId;
    callback->header.cancelled = source.header.cancelled;
    bnet_SessionAuthResult_ctor(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->header.vtable = DAT_14304e310;
    callback->receiver = source.receiver;
    callback->method = source.method;
    return callback;
}
}   // namespace f4m_1425fe470

// @f4 0x1425fe510
// ??0?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425fe520 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, int Capacity, int Grow, int Terminate, class Allocator>
class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[Capacity];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
    void copyFrom(const FixedString& other) { Append(other.data(), other.size()); }
private:
    void Append(const C*, size_t);
};
} } }

class InlineStringValue32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringValue32(const InlineStringValue32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue32::InlineStringValue32(const InlineStringValue32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace f4m_1425fe520

// @f4 0x1425fe570
// ??0?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425fe580 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append_2(const char*, size_t);
    InlineString40(const InlineString40& other);
};

// src: reasoned from inline character capacity and string append
InlineString40::InlineString40(const InlineString40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append_2(other.data(), other.size());
}
}   // namespace f4m_1425fe580

// @f4 0x1425fe5d0
// ??0?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425fe5e0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append(const char*, size_t);
    InlineString2000(const InlineString2000& other);
};

// src: reasoned from inline character capacity and string append
InlineString2000::InlineString2000(const InlineString2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append(other.data(), other.size());
}
}   // namespace f4m_1425fe5e0

// @f4 0x1425fe630
// ??0?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425fe640 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, int Capacity, int Grow, int Terminate, class Allocator>
class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[Capacity];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
    void copyFrom(const FixedString& other) { Append(other.data(), other.size()); }
private:
    void Append(const C*, size_t);
};
} } }

class InlineStringViewCopy32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringViewCopy32(const InlineStringViewCopy32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringViewCopy32::InlineStringViewCopy32(const InlineStringViewCopy32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace f4m_1425fe640

// @f4 0x1425fe690
// ??0?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425fe6a0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineStringValue40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append_2(const char*, size_t);
    InlineStringValue40(const InlineStringValue40& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue40::InlineStringValue40(const InlineStringValue40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append_2(other.data(), other.size());
}
}   // namespace f4m_1425fe6a0

// @f4 0x1425fe6f0
// ??0?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425fe700 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineStringValue2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append(const char*, size_t);
    InlineStringValue2000(const InlineStringValue2000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2000::InlineStringValue2000(const InlineStringValue2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append(other.data(), other.size());
}
}   // namespace f4m_1425fe700

// @f4 0x1425fe810
// ??0ResumeFlow@bnet@@QEAA@AEBVGlobalInfo@1@AEBVOnOperationCompleted@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_1425fe820 {
// bnet::ResumeFlow constructor (class and vtable names from RTTI): a Sequence<NonThreadSafe, ErrorPropagation> job
// with a second polymorphic base at +0x120, a cloned callback, a copied 8-byte value and an atomic flag.

// vtables  src: RTTI
extern const void* const DAT_14304dbf8[];   // Sequence<NonThreadSafe, ErrorPropagation>, Job part
extern const void* const DAT_14304dc48[];   // Sequence<NonThreadSafe, ErrorPropagation>, IJobCollection part
extern const void* const DAT_14304e258[];   // ResumeFlow, Job part
extern const void* const DAT_14304e2a8[];   // ResumeFlow, IJobCollection part
extern const void* const DAT_14304e2b8[];   // ResumeFlow, base at +0x120

void bnet_Composite_ctor(void* job);
void impl_Observable_ctor(void* base);
void bnet_ResumeFlow_PushResumeSteps(void* flow, void* context);

// The job collection the sequence builds on (constructed out of line).
struct ResumeFlowJobBase
{
    ResumeFlowJobBase() { bnet_Composite_ctor(this); }
    ~ResumeFlowJobBase();

    const void* const* vftableJob;             // 00
    char m_unk08[0x10];
    const void* const* vftableJobCollection;   // 18
    char m_unk20[0x100];
};

// bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>
struct ResumeFlowSequence : ResumeFlowJobBase
{
    ResumeFlowSequence()
    {
        vftableJob = DAT_14304dbf8;
        vftableJobCollection = DAT_14304dc48;
    }
};

// The second base at +0x120 (constructed out of line).
struct ResumeFlowSecondBase
{
    ResumeFlowSecondBase() { impl_Observable_ctor(this); }
    ~ResumeFlowSecondBase();

    const void* const* vftable;   // 00
    void* owner;                  // 08
    char m_unk10[0x18];
};

struct ResumeFlowCallback
{
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void CloneInto(ResumeFlowCallback** apDest) const;   // slot 4

    void* owner;   // 08
};

// Holds a clone of the callback it is built from.
struct ResumeFlowCallbackHolder
{
    ResumeFlowCallbackHolder(const ResumeFlowCallback& aCallback) { aCallback.CloneInto(&pCallback); }
    ~ResumeFlowCallbackHolder();

    ResumeFlowCallback* pCallback;   // 00
    void* pStorage;                  // 08
};

// bnet::ResumeFlow
struct ResumeFlow : ResumeFlowSequence, ResumeFlowSecondBase
{
    // Installs ResumeFlow's vtables once its bases are built; returns the callback to clone.
    const ResumeFlowCallback& InstallVtables(const ResumeFlowCallback& aCallback)
    {
        vftableJob = DAT_14304e258;
        vftableJobCollection = DAT_14304e2a8;
        vftable = DAT_14304e2b8;
        return aCallback;
    }

    ResumeFlow(void* apContext, const unsigned __int64& aValue, const ResumeFlowCallback& aCallback);

    ResumeFlowCallbackHolder callback;   // 148
    unsigned __int64 value;              // 158
    unsigned __int64 pending;            // 160
    volatile long state;                 // 168
};

ResumeFlow::ResumeFlow(void* apContext, const unsigned __int64& aValue, const ResumeFlowCallback& aCallback)
    : callback(InstallVtables(aCallback)), value(aValue), pending(0)
{
    _InterlockedExchange(&state, 0);
    void* pOwner = owner;
    callback.pCallback->owner = pOwner;
    bnet_ResumeFlow_PushResumeSteps(this, apContext);
}
}   // namespace f4m_1425fe820

// @f4 0x1425fe8f0
// ??0SessionAuthResult@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425fe900 {
class StringBuffer
{
public:
    StringBuffer(const StringBuffer& other);
    ~StringBuffer();

private:
    char storage[0x800];
};

namespace bnet
{
namespace bnet_SessionExternalAccountInfo_ctor
{
class SessionExternalAccountInfo
{
public:
    SessionExternalAccountInfo(const SessionExternalAccountInfo& other);
    ~SessionExternalAccountInfo();

private:
    char storage[0x130];
};
}

using bnet_SessionExternalAccountInfo_ctor::SessionExternalAccountInfo;

namespace _impl
{
template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind { typedef StdAllocator<Other> other; };

    Char* allocate(size_t count);
    void deallocate(Char* data, size_t count);
};

namespace _detail
{
template <class Char, int Capacity, bool Fixed, bool Grow, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& other) : length(0)
    {
        buffer[0] = '\0';
        overflow.clear();
        Copy(other);
    }

private:
    const char* Data() const
    {
        return overflow.capacity() ? overflow.data() : buffer;
    }

    void Copy(const FixedString& other)
    {
        detail_FixedString_Append_2(other.Data(), other.length);
    }

    void detail_FixedString_Append_2(const char* data, uint64_t size);
    void Append(const char* data, uint64_t size);

    std::vector<Char, Allocator> overflow;
    uint64_t length;
    Char buffer[Capacity];
};

template <>
inline void FixedString<char, 64, true, true, StdAllocator<char> >::Copy(
    const FixedString& other)
{
    const uint64_t size = other.length;
    Append(other.Data(), size);
}

typedef FixedString<char, 40, true, true, StdAllocator<char> > SmallString;
typedef FixedString<char, 64, true, true, StdAllocator<char> > AccountString;
}
}

struct OptionalAccountValue
{
    unsigned int value;
    bool present;

    OptionalAccountValue(const OptionalAccountValue& other) : present(other.present)
    {
        if (other.present)
            value = other.value;
    }
    ~OptionalAccountValue();
};

class SessionAuthResult
{
public:
    SessionAuthResult(const SessionAuthResult& other);

private:
    StringBuffer response;
    SessionExternalAccountInfo externalAccount;
    OptionalAccountValue accountValue;
    _impl::_detail::SmallString accountName;
    _impl::_detail::SmallString accountRegion;
    _impl::_detail::AccountString accountToken;
};

// src: reasoned from the session account record and string copies
SessionAuthResult::SessionAuthResult(const SessionAuthResult& other)
    : response(other.response), externalAccount(other.externalAccount),
      accountValue(other.accountValue), accountName(other.accountName),
      accountRegion(other.accountRegion), accountToken(other.accountToken)
{
}
}
}   // namespace f4m_1425fe900

// @f4 0x1425fea50
// ??0SessionAuthResult@bnet@@QEAA@XZ
namespace f4m_1425fea60 {
// bnet::SessionAuthResult  // src: PDB 1.10.155
struct SessionAuthResult
{
    volatile __int64 m_status;
    volatile __int64 m_statusEnd;
    volatile __int64 m_code;
    volatile __int64 m_codeEnd;
    volatile char m_hasError;
    volatile char m_gap0[0x7f0 - 0x21];

    volatile __int64 m_account0;
    volatile __int64 m_account1;
    volatile __int64 m_account2;
    volatile __int64 m_account3;
    volatile __int64 m_account4;
    volatile __int64 m_account5;
    volatile char m_accountValid;
    volatile char m_gap1[0x860 - 0x821];

    volatile __int64 m_persona0;
    volatile __int64 m_persona1;
    volatile __int64 m_persona2;
    volatile __int64 m_persona3;
    volatile char m_personaValid;
    volatile char m_gap2[0x8a0 - 0x881];

    volatile __int64 m_session0;
    volatile __int64 m_session1;
    volatile __int64 m_session2;
    volatile __int64 m_session3;
    volatile char m_sessionValid;
    volatile char m_gap3[0x8e8 - 0x8c1];

    volatile __int64 m_token0;
    volatile __int64 m_token1;
    volatile __int64 m_token2;
    volatile __int64 m_token3;
    volatile char m_tokenValid;
    volatile char m_gap4[0x934 - 0x909];

    volatile char m_resumeValid;
    volatile char m_gap5[3];
    volatile __int64 m_resume0;
    volatile __int64 m_resume1;
    volatile __int64 m_resume2;
    volatile __int64 m_resume3;
    volatile char m_resumeEnd;
    volatile char m_gap6[0x980 - 0x959];

    volatile __int64 m_result0;
    volatile __int64 m_result1;
    volatile __int64 m_result2;
    volatile __int64 m_result3;
    volatile char m_resultValid;
    volatile char m_gap7[0x9c8 - 0x9a1];

    volatile __int64 m_detail0;
    volatile __int64 m_detail1;
    volatile __int64 m_detail2;
    volatile __int64 m_detail3;
    volatile char m_detailValid;

    SessionAuthResult* bnet_SessionAuthResult_ctor();
};

SessionAuthResult* SessionAuthResult::bnet_SessionAuthResult_ctor()
{
    m_status = 0;
    m_statusEnd = 0;
    m_code = 0;
    m_codeEnd = 0;
    m_hasError = 0;
    m_statusEnd = m_status;

    m_account0 = 0;
    m_account1 = 0;
    m_account2 = 0;
    m_account3 = 0;
    m_account4 = 0;
    m_account5 = 0;
    m_accountValid = 0;
    m_account3 = m_account2;

    m_persona0 = 0;
    m_persona1 = 0;
    m_persona2 = 0;
    m_persona3 = 0;
    m_personaValid = 0;
    m_persona1 = m_persona0;

    m_session0 = 0;
    m_session1 = 0;
    m_session2 = 0;
    m_session3 = 0;
    m_sessionValid = 0;
    m_session1 = m_session0;

    m_token0 = 0;
    m_token1 = 0;
    m_token2 = 0;
    m_token3 = 0;
    m_tokenValid = 0;
    m_token1 = m_token0;

    m_resumeValid = 0;
    m_resume0 = 0;
    m_resume1 = 0;
    m_resume2 = 0;
    m_resume3 = 0;
    m_resumeEnd = 0;
    m_resume1 = m_resume0;

    m_result0 = 0;
    m_result1 = 0;
    m_result2 = 0;
    m_result3 = 0;
    m_resultValid = 0;
    m_result1 = m_result0;

    m_detail0 = 0;
    m_detail1 = 0;
    m_detail2 = 0;
    m_detail3 = 0;
    m_detailValid = 0;
    m_detail1 = m_detail0;

    return this;
}
}   // namespace f4m_1425fea60

// @f4 0x1425febe0
// ??0SessionExternalAccountInfo@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425febf0 {
void detail_FixedString_Append_3(void* self, const char* data, unsigned __int64 length);
void detail_FixedString_Append_4(void* self, const char* data, unsigned __int64 length);
void detail_FixedString_Append_2(void* self, const char* data, unsigned __int64 length);

template <int K>
struct Callee;

template <>
struct Callee<0>
{
	static void call(void* self, const char* data, unsigned __int64 length) { detail_FixedString_Append_3(self, data, length); }
};

template <>
struct Callee<1>
{
	static void call(void* self, const char* data, unsigned __int64 length) { detail_FixedString_Append_4(self, data, length); }
};

template <>
struct Callee<2>
{
	static void call(void* self, const char* data, unsigned __int64 length) { detail_FixedString_Append_2(self, data, length); }
};

// The heap block of a string, freed when copying the text fails.
struct HeapBlock
{
	char* volatile data;
	char* volatile end;
	char* cap;

	HeapBlock() { data = 0; end = 0; cap = 0; }
	~HeapBlock();
};

template <int N, int K>
struct FS
{
	HeapBlock heap;
	unsigned __int64 len;
	char bytes[N];

	~FS();
	FS(const FS& other) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, other.len);
	}
	FS(const FS& other, bool) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		unsigned __int64 n = other.len;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, n);
	}
};

namespace bnet {

class SessionExternalAccountInfo
{
public:
	FS<64, 0> a;
	FS<32, 1> b;
	FS<40, 2> c;
	FS<40, 2> d;

	SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int unused = 0);
};

// src: PC_PDB_2019 0x1425febf0
SessionExternalAccountInfo::SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int)
	: a(other.a), b(other.b), c(other.c), d(other.d, false)
{
}

} // namespace bnet
}   // namespace f4m_1425febf0

// @f4 0x1425fed20
// ??0Token@Session@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425fed30 {
struct CharVector {
    char* first;
    char* last;
    char* end;

    CharVector() : first(0), last(0), end(0) {}
    ~CharVector();

    void Clear() { last = first; }
};

class FixedString {
public:
    FixedString(const FixedString& source);

private:
    const char* CStr() const {
        return heap.end != heap.first ? heap.first : inlineBuffer;
    }

    void detail_FixedString_Append(const char* text, size_t size);

    CharVector heap;
    size_t length;
    char inlineBuffer[2000];
};

inline FixedString::FixedString(const FixedString& source) : heap(), length(0)
{
    inlineBuffer[0] = 0;
    heap.Clear();
    detail_FixedString_Append(source.CStr(), source.length);
}

class StringBuffer {
public:
    StringBuffer(const StringBuffer& source);

private:
    FixedString text;
    size_t readPosition;
    size_t writePosition;
};

// src: reasoned name (string buffer copy constructor)
StringBuffer::StringBuffer(const StringBuffer& source)
    : text(source.text), readPosition(source.readPosition), writePosition(source.writePosition)
{
}
}   // namespace f4m_1425fed30

// @f4 0x1425feda0
// ??1?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_1425fedb0 {
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void bnet_SessionAuthResult_dtor();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.bnet_SessionAuthResult_dtor(); }
    Result m_result;
};

}

void bnet_Callback_dtor(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_1425fedb0

// @f4 0x1425fede0
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@UEAA@XZ
namespace f4m_1425fedf0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425fedf0

// @f4 0x1425fedf0
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@UEAA@XZ
namespace f4m_1425fee00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor_2(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425fee00

// @f4 0x1425fee00
// ??1?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@UEAA@XZ
namespace f4m_1425fee10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void bnet_SessionAuthResult_dtor();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.bnet_SessionAuthResult_dtor(); }
    Result m_result;
};

}

void bnet_CallbackWrapper_dtor_3(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_1425fee10

// @f4 0x1425fee40
// ??1?$Optional@W4SessionAuthType@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_1425fee50 {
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
}   // namespace f4m_1425fee50

// @f4 0x1425fee50
// ??1?$Optional@W4SessionAuthType@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_1425fee60 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void detail_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425fee60

// @f4 0x1425fee60
// ??1?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425fee70 {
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
}   // namespace f4m_1425fee70

// @f4 0x1425feea0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425feeb0 {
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
}   // namespace f4m_1425feeb0

// @f4 0x1425feee0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425feef0 {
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
}   // namespace f4m_1425feef0

// @f4 0x1425fef20
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425fef30 {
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
}   // namespace f4m_1425fef30

// @f4 0x1425fef60
// ??1ResumeFlow@bnet@@UEAA@XZ
namespace f4m_1425fef70 {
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
class bnet_ResumeFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_ResumeFlow_dtor(); };
// src: RTTI ResumeFlow destructor and its Job, IJobCollection and operation vtables, 0x1425fef70
bnet_ResumeFlow_dtor::~bnet_ResumeFlow_dtor(){impl_Observable_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_1425fef70

// @f4 0x1425ff030
// ??1SessionAuthResult@bnet@@QEAA@XZ
namespace f4m_1425ff040 {
struct Block_1425ff040 {
    void* data;
    void* end;
    void* capacity;
};

struct Holder_1425ff040 {
    Block_1425ff040 blockA;           // 0x00
    uint8_t unk18[0x7e8];
    uint8_t unk800[0x134];
    uint8_t flag;                     // 0x934
    Block_1425ff040 blockB;           // 0x938
    uint8_t unk950[0x30];
    Block_1425ff040 blockC;           // 0x980
    uint8_t unk998[0x30];
    Block_1425ff040 blockD;           // 0x9c8
};

extern void (*DAT_1465a34c0)(void*);
void bnet_SessionExternalAccountInfo_dtor(void* part);

static inline void Release_1425ff040(Block_1425ff040* block)
{
    if (block->data != 0) {
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void bnet_SessionAuthResult_dtor(Holder_1425ff040* holder)
{
    Release_1425ff040(&holder->blockD);
    Release_1425ff040(&holder->blockC);
    Release_1425ff040(&holder->blockB);
    if (holder->flag != 0)
        holder->flag = 0;
    bnet_SessionExternalAccountInfo_dtor(holder->unk800);
    Release_1425ff040(&holder->blockA);
}
}   // namespace f4m_1425ff040

// @f4 0x1425ff100
// ??4?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425ff110 {
struct BnetBuffer_1425ff110;
void detail_FixedString_Append_4(BnetBuffer_1425ff110* self, const char* data, size_t size);
struct BnetBuffer_1425ff110 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1425ff110& Assign(const BnetBuffer_1425ff110& o);
};
BnetBuffer_1425ff110& BnetBuffer_1425ff110::Assign(const BnetBuffer_1425ff110& o) { Clear(); size_t n = o.size; detail_FixedString_Append_4(this, o.Data(), n); return *this; }
}   // namespace f4m_1425ff110

// @f4 0x1425ff150
// ??4?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425ff160 {
void detail_FixedString_Append_5(void*, void*, void*);

void* impl_FixedString_op_assign(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_5(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425ff160

// @f4 0x1425ff180
// ??4?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425ff190 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff190
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_2(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff190* impl_FixedString_op_assign_2(const TextBuffer_1425ff190& a_other);
};

TextBuffer_1425ff190* TextBuffer_1425ff190::impl_FixedString_op_assign_2(const TextBuffer_1425ff190& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff190

// @f4 0x1425ff1d0
// ??4?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425ff1e0 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff1e0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_3(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff1e0* impl_FixedString_op_assign_3(const TextBuffer_1425ff1e0& a_other);
};

TextBuffer_1425ff1e0* TextBuffer_1425ff1e0::impl_FixedString_op_assign_3(const TextBuffer_1425ff1e0& a_other)
{
	Clear();
	detail_FixedString_Append_3(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff1e0

// @f4 0x1425ff220
// ??4?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425ff230 {
struct StringBuffer
{
    char* first;
    char* current;
    char* limit;
    uint64_t length;
    char buf[0x7d0];

    void Clear() { length = 0; buf[0] = 0; current = first; }
    bool IsHeap() const { return (limit - first) != 0; }
    const char* Data() const { return IsHeap() ? first : buf; }
    StringBuffer* impl_FixedString_op_assign_4(const StringBuffer& other);
    void detail_FixedString_Append(const char* data, uint64_t length);
};



StringBuffer* StringBuffer::impl_FixedString_op_assign_4(const StringBuffer& other)
{
    Clear();
    uint64_t len = other.length;
    detail_FixedString_Append(other.Data(), len);
    return this;
}
}   // namespace f4m_1425ff230

// @f4 0x1425ff270
// ??4?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1425ff280 {
// A text buffer with 32 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff280
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[32];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_4(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff280* detail_FixedString_op_assign(const TextBuffer_1425ff280& a_other);
};

TextBuffer_1425ff280* TextBuffer_1425ff280::detail_FixedString_op_assign(const TextBuffer_1425ff280& a_other)
{
	Clear();
	detail_FixedString_Append_4(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff280

// @f4 0x1425ff2c0
// ??4?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1425ff2d0 {
void detail_FixedString_Append_5(void*, void*, void*);

void* detail_FixedString_op_assign_2(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_5(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425ff2d0

// @f4 0x1425ff2f0
// ??4?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1425ff300 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff300
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_2(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff300* detail_FixedString_op_assign_3(const TextBuffer_1425ff300& a_other);
};

TextBuffer_1425ff300* TextBuffer_1425ff300::detail_FixedString_op_assign_3(const TextBuffer_1425ff300& a_other)
{
	Clear();
	detail_FixedString_Append_2(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff300

// @f4 0x1425ff340
// ??4?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1425ff350 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1425ff350
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append_3(const char* a_text, unsigned long long a_length);
	TextBuffer_1425ff350* detail_FixedString_op_assign_4(const TextBuffer_1425ff350& a_other);
};

TextBuffer_1425ff350* TextBuffer_1425ff350::detail_FixedString_op_assign_4(const TextBuffer_1425ff350& a_other)
{
	Clear();
	detail_FixedString_Append_3(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff350

// @f4 0x1425ff390
// ??4?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1425ff3a0 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append(const char* a_text, unsigned long long a_length);
	TextBuffer* detail_FixedString_op_assign_5(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::detail_FixedString_op_assign_5(const TextBuffer& a_other)
{
	Clear();
	detail_FixedString_Append(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1425ff3a0

// @f4 0x1425ff440
// ??4HttpResponseInfo@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1425ff450 {
extern "C" void detail_FixedString_Append_5(void* self, void* src, void* r8);

struct Cls_1425ff450 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x210];
    uint8_t unk218[0x10];
};

extern "C" Cls_1425ff450* bnet_HttpResponseInfo_op_assign(Cls_1425ff450* self, uint8_t* src)
{
    self->unk00 = *reinterpret_cast<uint32_t*>(src);
    self->unk04 = *reinterpret_cast<uint32_t*>(src + 4);
    uint8_t* dst = reinterpret_cast<uint8_t*>(self) + 8;
    *reinterpret_cast<void**>(dst + 8) = nullptr;
    dst[0x10] = 0;
    void* r8 = *reinterpret_cast<void**>(src + 0x10);
    detail_FixedString_Append_5(dst, src + 0x18, r8);
    uint8_t* dst2 = reinterpret_cast<uint8_t*>(self) + 0x218;
    *reinterpret_cast<void**>(dst2 + 8) = nullptr;
    dst2[0x10] = 0;
    void* r8b = *reinterpret_cast<void**>(src + 0x220);
    detail_FixedString_Append_5(dst2, src + 0x228, r8b);
    return self;
}
}   // namespace f4m_1425ff450

// @f4 0x1425ff4b0
// ??4SessionAuthResult@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1425ff4c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x7cf];
    void* m7f0;
    void* m7f8;
    unsigned char m800;
    uint8_t pad801[0x12f];
    int m930;
    unsigned char m934;
    uint8_t pad935[0x3];
    unsigned char m938;
    uint8_t pad939[0x47];
    unsigned char m980;
    uint8_t pad981[0x47];
    unsigned char m9c8;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x7cf];
    void* m7f0;
    void* m7f8;
    unsigned char m800;
    uint8_t pad801[0x12f];
    int m930;
    unsigned char m934;
    uint8_t pad935[0x3];
    void* m938;
    uint8_t pad940[0x8];
    void* m948;
    void* m950;
    unsigned char m958;
    uint8_t pad959[0x27];
    void* m980;
    uint8_t pad988[0x8];
    void* m990;
    void* m998;
    unsigned char m9a0;
    uint8_t pad9a1[0x27];
    void* m9c8;
    uint8_t pad9d0[0x8];
    void* m9d8;
    void* volatile m9e0;
    unsigned char m9e8;
};

struct Object3
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object4
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object5
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

extern "C" void* detail_FixedString_Append_3(Object5*, void*, void*);
extern "C" void* detail_FixedString_Append_2(void*, void*, void*);
extern "C" void* bnet_SessionExternalAccountInfo_op_assign(void*, void*);
extern "C" void* detail_FixedString_Append(Object*, void*, void*);

void* bnet_SessionAuthResult_op_assign(Object* apArg1, Object2* apArg2)
{
    void* value;
    void* result;
    void* result2;
    int value4;
    Object3* sub;
    void* value6;
    void* result3;
    Object4* sub2;
    void* value9;
    void* result4;
    Object5* sub3;
    void* value12;
    void* value13;
    void* result5;

    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    value = (&apArg2->m0)[0];
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value = &apArg2->m20;
    }
    result = detail_FixedString_Append(apArg1, value, apArg2->m18);
    apArg1->m7f0 = apArg2->m7f0;
    apArg1->m7f8 = apArg2->m7f8;
    result2 = bnet_SessionExternalAccountInfo_op_assign(&apArg1->m800, &apArg2->m800);
    if (apArg1->m934 != 0)
    {
        if (apArg2->m934 != 0)
        {
            apArg1->m930 = apArg2->m930;
            goto L_b0;
        }
        apArg1->m934 = 0;
    }
    else
    {
        if (apArg2->m934 != 0)
        {
            (&apArg1->m930)[0] = apArg2->m930;
            value4 = apArg2->m930;
            apArg1->m934 = 1;
        }
    }
L_b0:
    sub = (Object3*)&apArg1->m938;
    sub->m18 = 0;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    value6 = apArg2->m938;
    if ((void*)apArg2->m948 == (void*)apArg2->m938)
    {
        value6 = &apArg2->m958;
    }
    result3 = detail_FixedString_Append_2(sub, value6, apArg2->m950);
    sub2 = (Object4*)&apArg1->m980;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    value9 = apArg2->m980;
    if ((void*)apArg2->m990 == (void*)apArg2->m980)
    {
        value9 = &apArg2->m9a0;
    }
    result4 = detail_FixedString_Append_2(sub2, value9, apArg2->m998);
    sub3 = (Object5*)&apArg1->m9c8;
    sub3->m18 = 0;
    sub3->m20 = 0;
    (&sub3->m8)[0] = (&sub3->m0)[0];
    value12 = apArg2->m9c8;
    value13 = apArg2->m9e0;
    if ((void*)apArg2->m9d8 == (void*)value12)
    {
        value12 = &apArg2->m9e8;
    }
    result5 = detail_FixedString_Append_3(sub3, value12, value13);
    return apArg1;
}
}   // namespace f4m_1425ff4c0

// @f4 0x1425ff620
// ??4SessionExternalAccountInfo@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1425ff630 {
struct Object_1425ff630;
struct Object2_1425ff630;
struct Object3_1425ff630;
struct Object4_1425ff630;
struct Object5_1425ff630;

struct Object_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x8];
    void* m18; 
    unsigned char m20; 
    uint8_t pad21[0x3f];
    unsigned char m60; 
    uint8_t pad61[0x17];
    void* m78; 
    uint8_t pad80[0x20];
    unsigned char ma0; 
    uint8_t pada1[0x47];
    unsigned char me8; 
};

struct Object2_1425ff630
{
    void* m0; 
    uint8_t pad8[0x8];
    void* m10; 
    void* m18; 
    unsigned char m20; 
    uint8_t pad21[0x3f];
    void* m60; 
    uint8_t pad68[0x8];
    void* m70; 
    void* m78; 
    unsigned char m80; 
    uint8_t pad81[0x1f];
    void* ma0; 
    uint8_t pada8[0x8];
    void* mb0; 
    void* mb8; 
    unsigned char mc0; 
    uint8_t padc1[0x27];
    void* me8; 
    uint8_t padf0[0x8];
    void* mf8; 
    void* m100; 
    unsigned char m108; 
};

struct Object3_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x10];
    unsigned char m20; 
};

struct Object4_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x8];
    void* m18; 
    unsigned char m20; 
};

struct Object5_1425ff630
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x8];
    void* m18; 
    unsigned char m20; 
};

void detail_FixedString_Append_3(Object_1425ff630*, void*, void*);
void detail_FixedString_Append_2(void*, void*, void*);
void detail_FixedString_Append_4(Object3_1425ff630*, void*, void*);

void* bnet_SessionExternalAccountInfo_op_assign(Object_1425ff630* apArg1, Object2_1425ff630* apArg2)
{
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    void* value = (&apArg2->m0)[0];
    if ((void*)apArg2->m10 == (void*)apArg2->m0)
    {
        value = &apArg2->m20;
    }
    detail_FixedString_Append_3(apArg1, value, apArg2->m18);
    apArg1->m78 = 0;
    Object3_1425ff630* sub = (Object3_1425ff630*)&apArg1->m60;
    sub->m20 = 0;
    sub->m8 = (&sub->m0)[0];
    void* value3 = apArg2->m60;
    if ((void*)apArg2->m70 == (void*)apArg2->m60)
    {
        value3 = &apArg2->m80;
    }
    detail_FixedString_Append_4(sub, value3, apArg2->m78);
    Object4_1425ff630* sub2 = (Object4_1425ff630*)&apArg1->ma0;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->ma0;
    if ((void*)apArg2->mb0 == (void*)apArg2->ma0)
    {
        value5 = &apArg2->mc0;
    }
    detail_FixedString_Append_2(sub2, value5, apArg2->mb8);
    Object5_1425ff630* sub3 = (Object5_1425ff630*)&apArg1->me8;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value7 = apArg2->me8;
    void* arg7;
    if ((void*)apArg2->mf8 == (void*)apArg2->me8)
    {
        arg7 = apArg2->m100;
        value7 = &apArg2->m108;
    }
    else
    {
        arg7 = apArg2->m100;
    }
    detail_FixedString_Append_2(sub3, value7, arg7);
    return apArg1;
}
}   // namespace f4m_1425ff630

// @f4 0x1425ff710
// ??4Token@Session@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1425ff720 {
struct Buffer_1425ff720
{
	char* first;            // 0x00
	char* current;          // 0x08
	char* limit;            // 0x10
	uint64_t length;        // 0x18
	char buf[0x7f0 - 0x20]; // 0x20
	uint64_t extra0;        // 0x7f0
	uint64_t extra1;        // 0x7f8

	void Clear() { length = 0; buf[0] = 0; current = first; }
	const char* Data() const { return limit == first ? buf : first; }
	Buffer_1425ff720& Session_Token_op_assign(const Buffer_1425ff720& other);
};

void detail_FixedString_Append(Buffer_1425ff720* self, const char* data, uint64_t length) throw();
Buffer_1425ff720& Buffer_1425ff720::Session_Token_op_assign(const Buffer_1425ff720& other)
{
	Clear();
	detail_FixedString_Append(this, other.Data(), other.length);
	extra0 = other.extra0;
	extra1 = other.extra1;
	return *this;
}
}   // namespace f4m_1425ff720

// @f4 0x1425ff950
// ??_G?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1425ff960 {
// src: placeholder name FUN_1425ff950 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_1425ff950(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1425ff960

// @f4 0x1425ff9b0
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425ff9c0 {
struct DispatchReleaser1425ff9c0 { const void* dispatch; };
extern const char DAT_143038348[];
void op_delete(DispatchReleaser1425ff9c0* self);

DispatchReleaser1425ff9c0* FUN_1425ff9b0(DispatchReleaser1425ff9c0* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425ff9c0

// @f4 0x1425ff9e0
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425ff9f0 {
struct DispatchReleaser1425ff9f0 { const void* dispatch; };
extern const char DAT_143038348[];
void op_delete(DispatchReleaser1425ff9f0* self);

DispatchReleaser1425ff9f0* FUN_1425ff9e0(DispatchReleaser1425ff9f0* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425ff9f0

// @f4 0x1425ffa10
// ??_G?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425ffa20 {
// src: placeholder name FUN_1425ffa10 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_1425ffa10(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1425ffa20

// @f4 0x1425ffa70
// ??_GResumeFlow@bnet@@UEAAPEAXI@Z
namespace f4m_1425ffa80 {
void bnet_ResumeFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425ffa70(void* apArg1, int apArg2)
{
    bnet_ResumeFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425ffa80

// @f4 0x1425ffcd0
// ?BaseClone@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1425ffce0 {
// src: PC_PDB_2019 0x1425ffce0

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

class Callback_1425ffce0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425ffce0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425ffce0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425ffce0

// @f4 0x1425ffd40
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@UEAAXXZ
namespace f4m_1425ffd50 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long bnet_CallbackWrapper_Call(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace f4m_1425ffd50

// @f4 0x1425ffd80
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@UEAAXXZ
namespace f4m_1425ffd90 {
struct Value
{
    uint8_t unknown000[0x160];
    float unknown160;
    float unknown164;
    long unknown168;
};

struct Holder
{
    uint8_t unknown000[0x448];
    Value* unknown448;
};

long bnet_CallbackWrapper_Call_2(Holder* object)
{
    object->unknown448->unknown160 = object->unknown448->unknown164 + object->unknown448->unknown160;
    return _InterlockedExchangeAdd(&object->unknown448->unknown168, -1);
}
}   // namespace f4m_1425ffd90

// @f4 0x1425ffdc0
// ?Call@?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@UEAAXXZ
namespace f4m_1425ffdd0 {
struct SessionAuthResult {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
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
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
};

struct HttpResponseInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};

// The stored function of a callback wrapper.
struct StoredCallback {
    void FUN_1425ff93c(void* context, SessionAuthResult* result, void* owner, HttpResponseInfo* response);
};

// A callback together with the arguments it is to be called with.
struct CallbackWrapper {
    virtual ~CallbackWrapper();
    virtual void bnet_CallbackWrapper_Call_3();

    void bnet_Callback_DefaultData();

    void* context;
    bool prepared;
    SessionAuthResult result;
    void* owner;
    HttpResponseInfo response;
    StoredCallback callback;
};

// Calls the stored callback with the stored arguments, preparing them first if that has not been done.
void CallbackWrapper::bnet_CallbackWrapper_Call_3()
{
    void* callbackOwner = owner;
    if (!prepared) {
        bnet_Callback_DefaultData();
    }
    callback.FUN_1425ff93c(context, &result, callbackOwner, &response);
}
}   // namespace f4m_1425ffdd0

// @f4 0x1425ffe10
// ?Cancel@ResumeFlow@bnet@@UEAAXXZ
namespace f4m_1425ffe20 {
// The record that holds this part at 0x120 (virtual 0x20).
class FUN_1425ffe20_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_1425ffe20_Inner
{
    void bnet_ResumeFlow_Cancel();
};

// Sends message 0x3000000000008 to the record.
void FUN_1425ffe20_Inner::bnet_ResumeFlow_Cancel()
{
    reinterpret_cast<FUN_1425ffe20_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace f4m_1425ffe20

// @f4 0x1425ffe30
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_1425ffe40 {
class CallbackWrapper_1425ffe40;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425ffe40Ptr
{
public:
    ~CallbackWrapper_1425ffe40Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425ffe40* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425ffe40*);
};

CallbackWrapper_1425ffe40Ptr bnet_CallbackFactory_Create(const CallbackWrapper_1425ffe40& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425ffe40Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffe40.
class CallbackWrapper_1425ffe40
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PDB 1.10.155 0x1425ffe40
bnet_UniquePtr_dtor_5 CallbackWrapper_1425ffe40::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425ffe40

// @f4 0x1425ffe90
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_1425ffea0 {
class CallbackWrapper_1425ffea0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425ffea0Ptr
{
public:
    ~CallbackWrapper_1425ffea0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425ffea0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425ffea0*);
};

CallbackWrapper_1425ffea0Ptr bnet_CallbackFactory_Create_2(const CallbackWrapper_1425ffea0& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_1425ffea0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425ffea0.
class CallbackWrapper_1425ffea0
{
public:
    virtual bnet_UniquePtr_dtor_5 Clone() const;
};

// src: PDB 1.10.155 0x1425ffea0
bnet_UniquePtr_dtor_5 CallbackWrapper_1425ffea0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425ffea0

// @f4 0x1425ffef0
// ?Clone@?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHtt
namespace f4m_1425fff00 {
class CallbackWrapper_1425fff00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425fff00Ptr
{
public:
    ~CallbackWrapper_1425fff00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425fff00* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425fff00*);
};

CallbackWrapper_1425fff00Ptr bnet_CallbackFactory_Create_4(const CallbackWrapper_1425fff00& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_3(CallbackWrapper_1425fff00Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425fff00.
class CallbackWrapper_1425fff00
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425fff00
bnet_UniquePtr_dtor CallbackWrapper_1425fff00::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_1425fff00

// @f4 0x1425fff60
// ?DoIsCompleted@ResumeFlow@bnet@@EEBA_NXZ
namespace f4m_1425fff70 {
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

bool bnet_ResumeFlow_DoIsCompleted(TargetObject* self) {
    if (detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425fff70

// @f4 0x1425fff90
// ?DoPump@ResumeFlow@bnet@@EEAAXXZ
namespace f4m_1425fffa0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void bnet_Sequence_DoPump(void* self);
LogoutGuard impl_UniquePtrFactory_StaticCast_4(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update_1425fffa0();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update_1425fffa0() {
    bnet_Sequence_DoPump(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(impl_UniquePtrFactory_StaticCast_4(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace f4m_1425fffa0

// @f4 0x142600080
// ?GetError@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_142600090 {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void* bnet_Callback_GetError(Obj* self) { return self->m_value; }
}   // namespace f4m_142600090

// @f4 0x142600090
// ?GetOperationId@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_1426000a0 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_1426000a0

// @f4 0x1426000a0
// ?GetProgress@ResumeFlow@bnet@@UEBAMXZ
namespace f4m_1426000b0 {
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

extern "C" float bnet_ResumeFlow_GetProgress(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_1426000b0

// @f4 0x1426000c0
// ?GetRefData@?$Optional@W4SessionAuthType@bnet@@@detail@bnet@@AEAAAEAW4SessionAuthType@3@XZ
namespace f4m_1426000d0 {
void* detail_Optional_GetRefData(void* value)
{
    return value;
}
}   // namespace f4m_1426000d0

// @f4 0x1426000d0
// ?GetRefData@?$Optional@W4SessionAuthType@bnet@@@detail@bnet@@AEBAAEBW4SessionAuthType@3@XZ
namespace f4m_1426000e0 {
// Returns its argument unchanged.
void* detail_Optional_GetRefData_2(void* object)
{
    return object;
}
}   // namespace f4m_1426000e0

// @f4 0x1426000e0
// ?GetStatus@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_1426000f0 {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_GetStatus(Obj* self) { return (Obj*)((char*)self + 0xa48); }
}   // namespace f4m_1426000f0

// @f4 0x1426000f0
// ?HasData@?$Optional@W4SessionAuthType@bnet@@@detail@bnet@@QEBA_NXZ
namespace f4m_142600100 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int detail_Optional_HasData(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_142600100

// @f4 0x142600200
// ?MakePtr@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_142600210 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142600210 {
    Result_142600210();
    Result_142600210(const Result_142600210& a_other);

    uint64_t unk00;  // 00
};

class Object_142600210 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142600210 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142600210 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_142600210 Object_142600210::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142600210

// @f4 0x142600220
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_142600230 {
class CallbackWrapper_142600230;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142600230Ptr
{
public:
    ~CallbackWrapper_142600230Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142600230* m_ptr;
    void (*m_deleter)(CallbackWrapper_142600230*);
};

CallbackWrapper_142600230Ptr bnet_CallbackFactory_Create_6(CallbackWrapper_142600230& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast(CallbackWrapper_142600230Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600230.
class CallbackWrapper_142600230
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PDB 1.10.155 0x142600230
bnet_UniquePtr_dtor_5 CallbackWrapper_142600230::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_142600230

// @f4 0x142600280
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_142600290 {
class CallbackWrapper_142600290;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_5
{
public:
    ~bnet_UniquePtr_dtor_5();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142600290Ptr
{
public:
    ~CallbackWrapper_142600290Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142600290* m_ptr;
    void (*m_deleter)(CallbackWrapper_142600290*);
};

CallbackWrapper_142600290Ptr bnet_CallbackFactory_Create_3(CallbackWrapper_142600290& source);
bnet_UniquePtr_dtor_5 impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_142600290Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600290.
class CallbackWrapper_142600290
{
public:
    virtual bnet_UniquePtr_dtor_5 MakePtr();
};

// src: PDB 1.10.155 0x142600290
bnet_UniquePtr_dtor_5 CallbackWrapper_142600290::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_142600290

// @f4 0x1426002e0
// ?MakePtr@?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VH
namespace f4m_1426002f0 {
class CallbackWrapper_1426002f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1426002f0Ptr
{
public:
    ~CallbackWrapper_1426002f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1426002f0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426002f0*);
};

CallbackWrapper_1426002f0Ptr bnet_CallbackFactory_Create_5(CallbackWrapper_1426002f0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_3(CallbackWrapper_1426002f0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426002f0.
class CallbackWrapper_1426002f0
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x1426002f0
bnet_UniquePtr_dtor CallbackWrapper_1426002f0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_1426002f0

// @f4 0x142600340
// ?MoveData@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAVSessionAuthResult@2@XZ
namespace f4m_142600350 {
extern "C" {
    void bnet_Callback_DefaultData(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk_field_18;
};

void* bnet_Callback_MoveData(TargetObject* self) {
    if (self->flag_10 == 0) {
        bnet_Callback_DefaultData(self);
        return (void*)((uint8_t*)self + 0x18);
    }
    return (void*)((uint8_t*)self + 0x18);
}
}   // namespace f4m_142600350

// @f4 0x1426005e0
// ?SetStatus@?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@QEAAXAEBVHttpResponseInfo@2@@Z
namespace f4m_1426005f0 {
// The copied block: {meta-ish f00, f08 zeroed, f10 byte zeroed} (0x18 bytes).
struct Sub1426005f0 {
    uint64_t f00;
    uint64_t f08;
    uint8_t f10;
};

// Source side: two blocks with a qword meta just before each.
struct Src1426005f0 {
    uint32_t f00;           // +0x00
    uint32_t f04;           // +0x04
    char pad1[8];           // Q4 debt
    uint64_t f10;           // +0x10 meta1
    Sub1426005f0 f18;       // +0x18 block1
    char pad2[0x1F0];       // Q4 debt (0x30..0x21F)
    uint64_t f220;          // +0x220 meta2
    Sub1426005f0 f228;      // +0x228 block2
};

// Destination stand-in (Q5 flagged).
class Cls1426005f0 {
public:
    char pad1[0x20];        // Q4 debt
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    Sub1426005f0 f28;       // +0x28
    char pad2[0x1F8];       // Q4 debt (0x40..0x237)
    Sub1426005f0 f238;      // +0x238

    void bnet_Callback_SetStatus(Src1426005f0* p2);
};

extern void detail_FixedString_Append_5(Sub1426005f0*, Sub1426005f0*, uint64_t);

void Cls1426005f0::bnet_Callback_SetStatus(Src1426005f0* p2)
{
    f20 = p2->f00;
    uint32_t v24 = p2->f04;
    Sub1426005f0* d = &f28;
    *((int*)d - 1) = v24;
    d->f08 = 0;
    d->f10 = 0;
    detail_FixedString_Append_5(d, &p2->f18, p2->f10);
    Sub1426005f0* d2 = &f238;
    Sub1426005f0* s2 = &p2->f228;
    d2->f08 = 0;
    d2->f10 = 0;
    detail_FixedString_Append_5(d2, s2, p2->f220);
}
}   // namespace f4m_1426005f0

// @f4 0x142600690
// ?reset@?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426006a0 {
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
}   // namespace f4m_1426006a0

// @f4 0x1426006d0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_4a6a5efa89cc01e0bddd7eed4a328cc4>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426006e0 {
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
}   // namespace f4m_1426006e0

// @f4 0x142600710
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142600720 {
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
}   // namespace f4m_142600720

// @f4 0x142600750
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142600760 {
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
}   // namespace f4m_142600760
