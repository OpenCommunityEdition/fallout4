#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmemory>
#include <xutility>
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425db520
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>,bnet::CallbackBind<bnet::Call   memory.h:571
namespace f4m_1425db530 {
// src: PC_PDB_2019 0x1425db530
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*impl_Memory_s_allocator)(unsigned int size);
extern void *DAT_1430495d8;
void bnet_Callback_ctor(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor(this, &source);
		vtable = &DAT_1430495d8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *impl_Memory_New(const BoundCallback *source)
{
	void *memory = impl_Memory_s_allocator(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425db530

// @f4 0x1425db5a0
// bnet::_impl::Memory::New<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager>,bnet::CallbackBind<bnet::Call   memory.h:571
namespace f4m_1425db5b0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_1430495a0[];
    extern void* DAT_1430495d8[];
}

struct _1425db5b0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425db5b0_MovePair(_1425db5b0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425db5b0_Sub1 {
    uint64_t m00;
    _1425db5b0_Sub1() : m00((uint64_t)-1) {}
};

struct _1425db5b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425db5b0_Sub2() : m00(0), m08(0) {}
};

struct _1425db5b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425db5b0_MovePair mp;
    uint64_t p28;
    _1425db5b0_Sub1 s1;
    uint8_t pad38[8];
    _1425db5b0_Sub2 s2;
    uint8_t pad50[0x200];
    _1425db5b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1425db5b0_Base(_1425db5b0_Base& o)
        : vtbl(DAT_1430495a0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425db5b0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425db5b0_CallbackWrapper : public _1425db5b0_Base {
    _1425db5b0_Tail tail;

    _1425db5b0_CallbackWrapper(_1425db5b0_CallbackWrapper& o)
        : _1425db5b0_Base(o)
    {
        vtbl = DAT_1430495d8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425db5b0_CallbackWrapper* MoveClone();
};

_1425db5b0_CallbackWrapper* _1425db5b0_CallbackWrapper::MoveClone() {
    return new _1425db5b0_CallbackWrapper(*this);
}
}   // namespace f4m_1425db5b0

// @f4 0x1425db650
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,BSPlatform::   uniqueptr.h:221
namespace f4m_1425db660 {
// src: PC_PDB_2019 0x1425db660
namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

namespace CMS {
class Message;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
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

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<CMS::Message, 5, 1, _impl::StdAllocator<CMS::Message> > MessageVector;
typedef Callback<UniquePtr<MessageVector>, HttpResponseInfo> MessageCallback;
typedef CallbackBind<MessageCallback, BSPlatform::BSCoreServicesManager> MessageCallbackBind;

template UniquePtr<MessageCallback> UniquePtr<MessageCallbackBind>::StaticCast<MessageCallback, MessageCallbackBind>(
    UniquePtr<MessageCallbackBind>&& ptr,
    void (*newDeleter)(MessageCallback*));

} // namespace bnet
}   // namespace f4m_1425db660

// @f4 0x1425db680
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message,5,1,bnet::_impl::StdAllocator<bnet::CMS::Message> > >,bnet::HttpResponseInfo>,bnet:   uniqueptrfactory.h:81
namespace f4m_1425db690 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_1425db690

// @f4 0x1425db6b0
// bnet::UniquePtr<bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,BSPlatform::BSCoreServicesManager> >::StaticCast<bnet::Callback<bnet::Uni   uniqueptr.h:221
namespace f4m_1425db6c0 {
// src: PC_PDB_2019 0x1425db6c0
namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

namespace Status {
class ExtServerStatusResult;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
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

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<Status::ExtServerStatusResult>, HttpResponseInfo> ExtServerStatusCallback;
typedef CallbackBind<ExtServerStatusCallback, BSPlatform::BSCoreServicesManager> ExtServerStatusCallbackBind;

template UniquePtr<ExtServerStatusCallback> UniquePtr<ExtServerStatusCallbackBind>::StaticCast<ExtServerStatusCallback, ExtServerStatusCallbackBind>(
    UniquePtr<ExtServerStatusCallbackBind>&& ptr,
    void (*newDeleter)(ExtServerStatusCallback*));

} // namespace bnet
}   // namespace f4m_1425db6c0

// @f4 0x1425db6e0
// bnet::_impl::UniquePtrFactory::StaticCast<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>,bnet::HttpResponseInfo>,bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::Status::Ex   uniqueptrfactory.h:81
namespace f4m_1425db6f0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_1425db6f0

// @f4 0x1425db710
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_b868380e375d6a4b1a942c4a999c5d04>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,char const *,std::_Nil,   xmemory0:22
namespace f4m_1425db720 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425db720

// @f4 0x1425db780
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,0>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalS   xmemory0:22
namespace f4m_1425db790 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* std_Allocate_2(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425db790
