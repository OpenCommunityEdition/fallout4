#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <bitset>
#include <atomic>
#include <chrono>

// @f4 0x142649b60
// ??$?8Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@12@V312@@chrono@std@@YA_NAEBV?$time_point@Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@23@@01@0@Z
namespace f4m_142649b70 {
class NiObject {
public:
    bool std_chrono_op_equals(const NiObject* other);

    void* vtable;
};

bool NiObject::std_chrono_op_equals(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_142649b70

// @f4 0x142649b70
// ??$?8_JU?$ratio@$00$0JIJGIA@@std@@_JU01@@chrono@std@@YA_NAEBV?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@01@0@Z
namespace f4m_142649b80 {
class NiObject {
public:
    bool IsSameAs(const NiObject* other);

    void* vtable;
};

bool NiObject::IsSameAs(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_142649b80

// @f4 0x142649b80
// ??$?PUsystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@12@V312@@chrono@std@@YA_NAEBV?$time_point@Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@23@@01@0@Z
namespace f4m_142649b90 {
// A signed 64-bit value at +0x0.
struct Int64Value_142649b90
{
	__int64 m_value;  // 00

	bool std_chrono_op_at_least(const Int64Value_142649b90& a_other) const;
};

// True when this value is not below the other one.
bool Int64Value_142649b90::std_chrono_op_at_least(const Int64Value_142649b90& a_other) const
{
	return m_value >= a_other.m_value;
}
}   // namespace f4m_142649b90

// @f4 0x142649b90
// ??$AllocateInstance@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_142649ba0 {
// impl_Memory_AllocateInstance: calls the function the global impl_Memory_s_allocator points to with 0xe88.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance()
{
    impl_Memory_s_allocator(0xe88);
}
}   // namespace f4m_142649ba0

// @f4 0x142649ba0
// ??$Create@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_142649bb0 {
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
}   // namespace f4m_142649bb0

// @f4 0x142649bd0
// ??$Create@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_142649be0 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_142649be0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_142649be0)(unsigned long long a_size);
extern AllocateHook_142649be0 impl_Memory_s_allocator;

typedef std::unique_ptr<CallbackWrapper_142649be0, void (*)(CallbackWrapper_142649be0*)> CallbackPtr_142649be0;

CallbackWrapper_142649be0* bnet_CallbackWrapper_ctor(void* a_memory, const CallbackWrapper_142649be0& a_other);
CallbackPtr_142649be0 impl_UniquePtrFactory_Create(CallbackWrapper_142649be0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_142649be0 bnet_CallbackFactory_Create(const CallbackWrapper_142649be0& a_other)
{
	void* memory = impl_Memory_s_allocator(0xe88);
	return impl_UniquePtrFactory_Create(memory ? bnet_CallbackWrapper_ctor(memory, a_other) : 0);
}
}   // namespace f4m_142649be0

// @f4 0x142649c30
// ??$Create@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142649c40 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocator
	extern const void* const DAT_143058d18;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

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
	UniquePtr<SessionAuthCallbackWrapper> impl_UniquePtrFactory_Create(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			bnet_Callback_ctor(this, &other);
			m_vftable = &DAT_143058d18;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> bnet_CallbackFactory_Create_2(const SessionAuthCallbackWrapper& arg1)
	{
		return impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace f4m_142649c40

// @f4 0x142649cf0
// ??$Delete@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback
namespace f4m_142649d00 {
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
}   // namespace f4m_142649d00

// @f4 0x142649d20
// ??$Deleter@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callbac
namespace f4m_142649d30 {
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
}   // namespace f4m_142649d30

// @f4 0x142649d50
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResp
namespace f4m_142649d60 {
void bnet_CallbackWrapper_ctor_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 bnet_MakeCallback(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	bnet_CallbackWrapper_ctor_2(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace f4m_142649d60

// @f4 0x142649d70
// ??$New@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callb
namespace f4m_142649d80 {
extern "C" __declspec(dllimport) void* __stdcall impl_Memory_s_allocator_2(int);

void bnet_CallbackWrapper_ctor(void*, void*);

void impl_Memory_New(void* apArg1)
{
    void* result = impl_Memory_s_allocator_2(0xe88);
    if (result != 0)
    {
        bnet_CallbackWrapper_ctor(result, apArg1);
    }
}
}   // namespace f4m_142649d80

// @f4 0x142649da0
// ??$New@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_142649db0 {
// src: PC_PDB_2019 0x142649db0
// bnet CallbackWrapper<Callback<SessionAuthResult,HttpResponseInfo>,lambda_588386b9>::Clone

extern "C" {
    extern void* (*const impl_Memory_s_allocator)(size_t);
    void bnet_Callback_ctor(void* self, void const* src) throw(...);
    char DAT_143058d18[]; // CallbackWrapper vftable, from RTTI
}

namespace bnet {

struct CW {
    char m_pad[0xe70];
    void* f_e70;
    void* f_e78;
    void* f_e80;
    CW(const CW& src) throw(...)
    {
        bnet_Callback_ctor(this, &src);
        *(void**)this = DAT_143058d18;
        f_e70 = src.f_e70;
        f_e78 = src.f_e78;
        f_e80 = src.f_e80;
    }
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = impl_Memory_s_allocator(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

template bnet::CW* bnet::_impl::Memory::New<bnet::CW, bnet::CW const&>(bnet::CW const& arg1);
}   // namespace f4m_142649db0

// @f4 0x142649e30
// ??$SetUserSessionToken@VToken@Session@bnet@@@UserProcessor@bnet@@CAXAEAVInternalUser@1@$$QEAVToken@Session@1@@Z
namespace f4m_142649e40 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + 2000-char inline buffer. Neutral stand-in name: this
// instantiation's Append (detail_FixedString_Append) is not in the symbol map.
class FixedString_142649e40
{
public:
    FixedString_142649e40& operator=(const FixedString_142649e40& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        detail_FixedString_Append(that.c_str(), that.length());
        return *this;
    }

private:
    void detail_FixedString_Append(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[0x7d0];           // 0x20
};

struct Entry_142649e40
{
    FixedString_142649e40 name;     // 0x000
    uint64_t value0;                // 0x7f0
    uint64_t value1;                // 0x7f8
};

struct Owner_142649e40
{
    void bnet_UserProcessor_SetUserSessionToken(const Entry_142649e40& entry);

    char pad[0x578];
    Entry_142649e40 m_entry;        // 0x578
};

void Owner_142649e40::bnet_UserProcessor_SetUserSessionToken(const Entry_142649e40& entry)
{
    m_entry = entry;
}
}   // namespace f4m_142649e40

// @f4 0x142649ea0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e
namespace f4m_142649eb0 {
namespace bnet {

class BaseTarget_142649eb0 {};
class DerivedSource_142649eb0 : public BaseTarget_142649eb0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142649eb0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142649eb0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142649eb0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142649eb0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142649eb0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142649eb0>(static_cast<bnet::BaseTarget_142649eb0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142649eb0

// @f4 0x142649ed0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e
namespace f4m_142649ee0 {
struct Request142649ee0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142649ee0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142649ee0 {
    Request142649ee0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142649ee0* Request142649ee0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142649ee0

// @f4 0x142649f00
// ??$_Resetw@VInternalUser@bnet@@@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXPEAVInternalUser@bnet@@PEAV_Ref_count_base@1@@Z
namespace f4m_142649f10 {
struct RefCounted_142649f10 {
    virtual void FUN_00000000();
    virtual void FUN_00000008();
    uint32_t unk08;
    volatile long refCount;
};

struct Holder_142649f10 {
    void* ptr;
    RefCounted_142649f10* ref;
};

extern "C" void std_Ptr_base_Resetw(Holder_142649f10* self, void* ptr, RefCounted_142649f10* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted_142649f10* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            old->FUN_00000008();
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace f4m_142649f10

// @f4 0x142649ff0
// ??0?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14264a000 {
extern const void* const DAT_143058d18[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_143058d18;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14264a000

// @f4 0x14264a050
// ??0?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@QEAA@$$QEAV<lambda_588386b9a62f46a0d077492bf9f69e10>@@@Z
namespace f4m_14264a060 {
// src: PC_PDB_2019 0x14264a060 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14304e2d8[];
extern uint8_t DAT_143058d18[];
uint64_t bnet_SessionAuthResult_ctor(uint8_t*);

uint64_t bnet_CallbackWrapper_ctor_2(uint8_t* a0, uint64_t a1)
{
    *(uint64_t*)(a0 + 0x8) = 0xffffffffffffffffull;
    *(uint8_t*)(a0 + 0x10) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)DAT_14304e2d8;
    bnet_SessionAuthResult_ctor((a0 + 0x18));
    *(uint64_t*)(a0 + 0xa40) = (uint64_t)0;
    ((uint64_t*)(a0 + 0xa48))[0] = 0xffffffffffffffffull;
    *(uint64_t*)(a0 + 0xa58) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xa60) = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0xc68) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc70) = (uint8_t)0x0;
    *(uint64_t*)(a0) = (uint64_t)DAT_143058d18;
    *(uint64_t*)(a0 + 0xe70) = *(uint64_t*)((uint8_t*)(uint8_t*)a1);
    *(uint64_t*)(a0 + 0xe78) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x8);
    *(uint64_t*)(a0 + 0xe80) = *(uint64_t*)((uint8_t*)(uint8_t*)a1 + 0x10);
    return (uint64_t)a0;
}
}   // namespace f4m_14264a060

// @f4 0x14264a0f0
// ??0?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14264a100 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_143058d18[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14264a100_Sub1 {
    uint64_t m00;
    _14264a100_Sub1() : m00((uint64_t)-1) {}
};

struct _14264a100_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264a100_Sub2() : m00(0), m08(0) {}
};

struct _14264a100_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14264a100_Base(const _14264a100_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14264a100_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264a100_CallbackWrapper : public _14264a100_Base {
    uint64_t a40;
    _14264a100_Sub1 s1;
    uint8_t padA50[8];
    _14264a100_Sub2 s2;
    uint8_t padA68[0x200];
    _14264a100_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14264a100_Tail tail;

    _14264a100_CallbackWrapper(const _14264a100_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14264a100_CallbackWrapper::_14264a100_CallbackWrapper(const _14264a100_CallbackWrapper& o)
    : _14264a100_Base(o)
    , a40(0)
{
    vtbl = DAT_143058d18;
    tail = o.tail;
}
}   // namespace f4m_14264a100

// @f4 0x14264a1c0
// ??0UserProcessor@bnet@@QEAA@PEAVUser@1@AEBVOnInternalError@1@@Z
namespace f4m_14264a1d0 {
// src: PC_PDB_2019 0x14264a1d0

namespace bnet
{
	class Job
	{
	public:
		virtual ~Job();
		virtual void Run();
		unsigned long long unk08;
		unsigned long long unk10;
	};

	class IJobCollection
	{
	public:
		virtual void Add();
		virtual void Remove();
	};
}

namespace bnet_Composite_ctor
{
	class Processor : public bnet::Job, public bnet::IJobCollection
	{
	public:
		Processor(void* apOwner, void* apSource);
		unsigned long long unk20;
		unsigned long long unk28;
		unsigned long long unk30;
		unsigned long long unk38;
		unsigned long long unk40;
		unsigned long long unk48;
		unsigned long long unk50;
		unsigned long long unk58;
		unsigned long long unk60;
		unsigned long long unk68;
		unsigned long long unk70;
		unsigned long long unk78;
		unsigned long long unk80;
		unsigned long long unk88;
		unsigned long long unk90;
		unsigned long long unk98;
		unsigned long long unka0;
		unsigned long long unka8;
		unsigned long long unkb0;
		unsigned long long unkb8;
		unsigned long long unkc0;
		unsigned long long unkc8;
		unsigned long long unkd0;
		unsigned long long unkd8;
		unsigned long long unke0;
		unsigned long long unke8;
		unsigned long long unkf0;
		unsigned long long unkf8;
		unsigned long long unk100;
		unsigned long long unk108;
		unsigned long long unk110;
		unsigned long long unk118;
		unsigned long long unk120;
		unsigned long long unk128;
		unsigned long long unk130;
		unsigned long long unk138;
		unsigned long long unk140;
		unsigned long long unk148;
		unsigned long long unk150;
		unsigned long long unk158;
		unsigned long long unk160;
		unsigned long long unk168;
		unsigned long long unk170;
	};
}

namespace bnet_UserProvider_ctor
{
	struct Member178
	{
		Member178(void* apOwner);
		~Member178();
		unsigned long long unk00;
		unsigned long long unk08;
	};
}

namespace impl_WinSRWMutex_ctor
{
	struct Member188
	{
		Member188();
		~Member188();
		unsigned long long unk00;
	};
}

namespace bnet
{
	class UserProcessor : public bnet_Composite_ctor::Processor
	{
	public:
		UserProcessor(void* apOwner, void* const* apSource);
		virtual ~UserProcessor();
		virtual void Run();
		virtual void Add();
		virtual void Remove();

		bnet_UserProvider_ctor::Member178 kMember178;
		impl_WinSRWMutex_ctor::Member188 kMember188;
		unsigned long long unk190;
		unsigned char unk198;
		unsigned long long unk1a0;
		void* pSource;  // 1a8
		unsigned int unk1b0;
	};
}

// src: PC_PDB_2019 0x14264a1d0
bnet::UserProcessor::UserProcessor(void* apOwner, void* const* apSource)
	: bnet_Composite_ctor::Processor(apOwner, (void*)apSource)
	, kMember178(apOwner)
	, kMember188()
	, unk190(0)
	, unk198(0)
	, unk1a0(0)
	, pSource(*apSource)
	, unk1b0(0)
{
}
}   // namespace f4m_14264a1d0

// @f4 0x14264a260
// ??1?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@UEAA@XZ
namespace f4m_14264a270 {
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

void bnet_CallbackWrapper_dtor(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace f4m_14264a270

// @f4 0x14264a2a0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14264a2b0 {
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
}   // namespace f4m_14264a2b0

// @f4 0x14264a2e0
// ??1UserProcessor@bnet@@UEAA@XZ
namespace f4m_14264a2f0 {
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* apSlot);

namespace bnet {
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    virtual void Destroy();

    char unk08[0x0c - 0x08];
    volatile long lRefCount;
};

// A counted pointer behind one unused word.
template <class T>
class RefPtr {
public:
    ~RefPtr()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->lRefCount) == 0)
            pOld->Destroy();
    }

    void* unk00;
    T* pObject;
};

class Job;
class UserProcessor_FUN_14264a2f0;
void bnet_UserProcessor_ReleaseUser(UserProcessor_FUN_14264a2f0* apThis);
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08, field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20[25]; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
template <class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue() {} unsigned __int64 head; };
struct JobQueueSlot { char Storage[0x40]; };
struct JobQueue {
    IProducerConsumerQueue<Job> Interface;
    JobQueueSlot Slots[2];

    ~JobQueue() { eh_vector_destructor_iterator(Slots, sizeof(JobQueueSlot), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor); }
};
// Never the final class, so it has no tables of its own.
struct __declspec(novtable) JobHolder : JobBase_FUN_1425ec3a0 { virtual ~JobHolder() {} };
struct __declspec(novtable) QueueJobBase : JobHolder {
    JobQueue Jobs;

    virtual ~QueueJobBase() {}
};

class UserProcessor_FUN_14264a2f0 : public QueueJobBase {
public:
    virtual ~UserProcessor_FUN_14264a2f0();

    RefPtr<RefCountedObject> spObject;
};

// src: RTTI 0x14264a2f0 (vtables in the code)
// src: RTTI (a ref-counted object released through its second virtual)
// src: RTTI (an intrusive reference to it)
// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
// src: RTTI (the fixed two-slot producer/consumer job queue)
// src: RTTI (bnet::UserProcessor's base part, destroyed out of line)
// src: RTTI (bnet::UserProcessor)
UserProcessor_FUN_14264a2f0::~UserProcessor_FUN_14264a2f0()
{
    bnet_UserProcessor_ReleaseUser(this);
}
}
}   // namespace f4m_14264a2f0

// @f4 0x14264a5e0
// ??_G?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@UEAAPEAXI@Z
namespace f4m_14264a5f0 {
// src: placeholder name FUN_14264a5e0 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14264a5e0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14264a5f0

// @f4 0x14264a640
// ??_GUserProcessor@bnet@@UEAAPEAXI@Z
namespace f4m_14264a650 {
void bnet_UserProcessor_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14264a640(void* apArg1, int apArg2)
{
    bnet_UserProcessor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14264a650

// @f4 0x14264a670
// ?Call@?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@UEAAXXZ
namespace f4m_14264a680 {
extern "C" void bnet_Callback_DefaultData(void* self);
extern "C" void FUN_14264a390(void* a, void* b, void* c, void* d, void* e);

struct Cls_14264a680 {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0xa30];
    void* f0a40;
    uint8_t unk0a48[0x428];
    uint8_t f0e70;
};

extern "C" void bnet_CallbackWrapper_Call(Cls_14264a680* self)
{
    void* rdi = self->f0a40;
    if (self->unk10[0] == 0) {
        bnet_Callback_DefaultData(self);
    }
    FUN_14264a390(&self->f0e70, self->f08, &self->unk10[8], rdi, &self->unk0a48[0]);
}
}   // namespace f4m_14264a680

// @f4 0x14264a6c0
// ?Clone@?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHtt
namespace f4m_14264a6d0 {
class CallbackWrapper_14264a6d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14264a6d0Ptr
{
public:
    ~CallbackWrapper_14264a6d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14264a6d0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14264a6d0*);
};

CallbackWrapper_14264a6d0Ptr bnet_CallbackFactory_Create(const CallbackWrapper_14264a6d0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackWrapper_14264a6d0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14264a6d0.
class CallbackWrapper_14264a6d0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14264a6d0
bnet_UniquePtr_dtor_2 CallbackWrapper_14264a6d0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14264a6d0

// @f4 0x14264a720
// ?DoAbort@UserProcessor@bnet@@MEAAXXZ
namespace f4m_14264a730 {
struct Holder_14264a730
{
    void* p;
    Holder_14264a730(void* self);
    ~Holder_14264a730() { if (p) impl_WinSRWMutex_unlock(p); }
    static void impl_WinSRWMutex_unlock(void* p) throw();
};

void detail_implComposite_JobLock(void* self, Holder_14264a730* out);
inline Holder_14264a730::Holder_14264a730(void* self) { detail_implComposite_JobLock(self, this); }
void detail_Composite_DoAbort(void* self);
void bnet_UserProcessor_ReleaseUser(void* self);

void bnet_UserProcessor_DoAbort(void* self)
{
    {
        Holder_14264a730 h(self);
        detail_Composite_DoAbort(self);
    }
    bnet_UserProcessor_ReleaseUser(self);
}
}   // namespace f4m_14264a730

// @f4 0x14264a770
// ?DoIsCompleted@UserProcessor@bnet@@MEBA_NXZ
namespace f4m_14264a780 {
struct _RTL_SRWLOCK;

// ReleaseSRWLockShared thunk
void impl_WinSRWMutex_unlock_shared(_RTL_SRWLOCK* apLock);

namespace bnet
{
    // src: reasoned (a shared hold on an SRW lock, released when it goes out of scope)
    class ReadLockGuard
    {
    public:
        ~ReadLockGuard()
        {
            if (pLock)
                impl_WinSRWMutex_unlock_shared(pLock);
        }

        _RTL_SRWLOCK* pLock;
    };

    class User;

    // src: RTTI (bnet::UserProcessor, reduced)
    class UserProcessor
    {
    public:
        virtual bool bnet_UserProcessor_DoIsCompleted();

        ReadLockGuard detail_implComposite_JobSharedLock();              // shared lock on the processor state
        bool detail_Composite_DoIsCompleted();                       // whether the processor is running
        std::shared_ptr<User> bnet_UserProcessor_GetUser();      // the current user

        char unk08[0x1b0 - 0x08];
        int iPendingRequests;   // 1b0
    };

    // src: RTTI (vtable slot 5 of bnet::UserProcessor): true when the processor runs, has nothing pending and no
    // user yet
    bool UserProcessor::bnet_UserProcessor_DoIsCompleted()
    {
        bool bRunning;
        {
            ReadLockGuard kLock = detail_implComposite_JobSharedLock();
            bRunning = detail_Composite_DoIsCompleted();
        }
        if (bRunning && iPendingRequests == 0)
            return bnet_UserProcessor_GetUser().get() == 0;
        return false;
    }
}
}   // namespace f4m_14264a780

// @f4 0x14264a820
// ?DoIsCompleted@UserProcessorCollection@bnet@@MEBA_NXZ
namespace f4m_14264a830 {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void detail_implComposite_JobSharedLock(Record*,Guard*);
extern bool detail_Composite_DoIsCompleted(Record*);
extern void impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { detail_implComposite_JobSharedLock(object,this); } ~Guard() { if(lock) impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_14264a830

// @f4 0x14264a890
// ?DoPump@UserProcessor@bnet@@MEAAXXZ
namespace f4m_14264a8a0 {
namespace bnet {
class InternalUser;
class BaseCallback;
class NetworkLoop;

template<class T> struct UniquePtr {
    T* object;
    void (*destroy)(void*);
};

class Job {
public:
    virtual ~Job();
    virtual void bnet_Job_DoStart(); // Called once before the first update.
    virtual void Tick(); // guessed name for Job slot 2
    // Field names are guesses from the Job dispatch at 0x142642890.
    std::atomic<uint64_t> error;
    std::atomic<uint32_t> started;
    std::atomic<uint32_t> errorReported;
};
class IJobCollection {
public:
    virtual void Submit(UniquePtr<Job> job); // guessed name
};

namespace ta { struct ThreadSafe; }
namespace _impl {
template<class T> class StdAllocator {};
template <class T, unsigned N, bool B, class A>
class FixedVector
{
public:
    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
template <unsigned N, bool B1, bool B2, class A>
class FixedString
{
public:
    uint64_t uiUnknown00; // meaning unknown
    size_t length;
    char text[N]; // inline character storage
};
}

template<class T, class Policy> class ProducerConsumerQueue {
    virtual void SwapBuffers(); // guessed name
    unsigned readIndex;
    struct Buffer {
        CRITICAL_SECTION lock;
        std::vector<T> items;
    };
    Buffer buffers[2]; // Producer and consumer each use one buffer.
};

template<class Policy> class Composite : public Job, public IJobCollection {
    typedef UniquePtr<Job> JobPtr;
    _impl::FixedVector<JobPtr, 10, true, _impl::StdAllocator<JobPtr> > jobs;
    SRWLOCK lock;
    ProducerConsumerQueue<JobPtr, Policy> pending;
};

// Field names in the network and session layouts are inferred.
struct SessionRefreshState {
    int64_t deadline;
    bool expired;
};
class UserProcessor : public Composite<ta::ThreadSafe> {
    std::weak_ptr<InternalUser> user;
    SRWLOCK userLock;
    SessionRefreshState refreshState;
public:
    void bnet_Parallel_DoPump();
    std::shared_ptr<InternalUser> bnet_UserProcessor_GetUser();
    virtual void Tick() override;
};

}

template<class C, size_t N> struct InlineString { // guessed name
    C* first;
    C* last;
    C* limit;
    size_t length;
    C text[N]; // Character storage includes the terminator.
};

struct ServerConnectionInfo {
    InlineString<wchar_t, 128> host;
    InlineString<wchar_t, 128> uiUnknown120; // meaning unknown
    uint16_t port;
    bool secure;
    uint32_t uiUnknown244; // meaning unknown
    InlineString<char, 2048> path;
};
class ConnectionInfo {
    ServerConnectionInfo servers[20]; // Indexed by BNetServer in SetServer.
    uint64_t uiUnknownD020; // meaning unknown; the record copy at 0x142643d80 does not touch it
};

namespace bnet {
struct NetworkSettings {
    ConnectionInfo connections;
    std::bitset<20> enabledServers;
    int loopSleepMilliseconds;
    class Network* uiUnknownD030; // meaning unknown
    class Network* uiUnknownD038; // meaning unknown
    class Network* uiUnknownD040; // meaning unknown
};
struct NetworkLoops {
    NetworkSettings settings;
    size_t count;
    NetworkLoop* loops;
};

struct NetworkError { // guessed name for the queued code and message
    uint64_t code;
    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > message;
};
template<class T> class IDispenser { virtual UniquePtr<T> Dispense(); }; // guessed name
class IHttpConnectionProvider { virtual bool CanConnect(uint32_t id); }; // guessed name
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection {
    _impl::FixedVector<NetworkError, 3, true, _impl::StdAllocator<NetworkError> > errors;
    CRITICAL_SECTION errorLock;
    bool wsaInitialized;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
    uint64_t transportOption;
    bool hasTransportOption;
    ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe> jobs;
    size_t nextJob;
    CRITICAL_SECTION jobsLock;
    NetworkSettings settings;
    NetworkLoops loops;
    UniquePtr<BaseCallback> callback;
    uint64_t uiUnknown1A5C0; // meaning unknown
    long uiUnknown1A5C8; // meaning unknown
public:
    long uiUnknown1A5CC; // meaning unknown
};
class InternalBNet : public Network {};
}

extern bnet::InternalBNet* bnet_g_bnet;
void UserProcessor_SessionProcessor_OnPump(bnet::SessionRefreshState*, bnet::UserProcessor*, bnet::InternalUser*, int64_t);

// src: reasoned from the Job dispatch at 0x142642890 and the UserProcessor vtable, slot 2
void bnet::UserProcessor::Tick()
{
    bnet_Parallel_DoPump();
    std::shared_ptr<InternalUser> currentUser = bnet_UserProcessor_GetUser();
    if (currentUser && _InterlockedOr(&bnet_g_bnet->uiUnknown1A5CC, 0) == 0)
    {
        const std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
        UserProcessor_SessionProcessor_OnPump(&refreshState, this, currentUser.get(), now.time_since_epoch().count());
    }
}
}   // namespace f4m_14264a8a0

// @f4 0x14264a970
// ?MakePtr@?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VH
namespace f4m_14264a980 {
class CallbackWrapper_14264a980;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14264a980Ptr
{
public:
    ~CallbackWrapper_14264a980Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14264a980* m_ptr;
    void (*m_deleter)(CallbackWrapper_14264a980*);
};

CallbackWrapper_14264a980Ptr bnet_CallbackFactory_Create_2(CallbackWrapper_14264a980& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackWrapper_14264a980Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14264a980.
class CallbackWrapper_14264a980
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14264a980
bnet_UniquePtr_dtor_2 CallbackWrapper_14264a980::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14264a980

// @f4 0x14264ab30
// ?Release@UserProvider@bnet@@QEAAXXZ
namespace f4m_14264ab40 {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void bnet_UserProvider_Release(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace f4m_14264ab40

// @f4 0x14264ab60
// ?ReleaseUser@UserProcessor@bnet@@AEAAXXZ
namespace f4m_14264ab70 {
struct RefObject
{
    virtual void vf0();
    virtual void vf1();
    uint32_t pad8; // +0x8
    long refCount; // +0xc
};

struct Processor
{
    uint8_t pad0[0x178]; // +0x0
    void* previous; // +0x178
    RefObject* current; // +0x180
    void* lock; // +0x188
};

void impl_WinSRWMutex_lock(void*);
void impl_WinSRWMutex_unlock(void*);

struct ScopedLock
{
    void* lock; // +0x0
    ScopedLock(void* p) : lock(p) { if (p) impl_WinSRWMutex_lock(p); }
    ~ScopedLock() { if (lock) impl_WinSRWMutex_unlock(lock); }
};

void bnet_UserProcessor_ReleaseUser(Processor* self)
{
    ScopedLock guard((uint8_t*)self + 0x188);
    RefObject* user = self->current;
    if (user != nullptr)
    {
        if (_InterlockedDecrement(&user->refCount) == 0)
        {
            user->vf1();
        }
    }
    self->current = nullptr;
    self->previous = nullptr;
}
}   // namespace f4m_14264ab70

// @f4 0x14264ac00
// ?_Resetw@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXXZ
namespace f4m_14264ac10 {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void std_Ptr_base_Resetw_2(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace f4m_14264ac10

// @f4 0x14264ac30
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V<lambda_588386b9a62f46a0d077492bf9f69e10>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14264ac40 {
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
}   // namespace f4m_14264ac40

// @f4 0x14264ac70
// ?reset@?$weak_ptr@VInternalUser@bnet@@@std@@QEAAXXZ
namespace f4m_14264ac80 {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void std_weak_ptr_reset(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace f4m_14264ac80
