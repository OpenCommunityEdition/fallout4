#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425d11f0
// BSTArray<enum bnet::VCCS::Fulfillment::EntitlementId,BSTArrayHeapAllocator>::BSTArray<enum bnet::VCCS::Fulfillment::EntitlementId,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1425d1200 {
namespace bnet { namespace VCCS { namespace Fulfillment {
enum EntitlementId : unsigned long long
{
    EntitlementId_Invalid = -1,
    EntitlementId_None = 0,
};
}}}

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_dtor(BSTArrayBase& base);
bool BSTArrayBase_InitialReserve(BSTArrayBase& base,
    const BSTArrayBase::IAllocatorFunctor& functor, unsigned int reserveSize,
    unsigned int itemSize);

// Delegate base construction and cleanup to the engine using the shared layouts.
class BSTArrayHeapStorage : public BSTArrayHeapAllocator
{
protected:
    BSTArrayHeapStorage() { BSTArrayHeapAllocator_ctor(*this); }
    ~BSTArrayHeapStorage() { BSTArrayHeapAllocator_dtor(*this); }
};

class BSTArrayStorageBase : public BSTArrayBase
{
protected:
    BSTArrayStorageBase() { BSTArrayBase_ctor(*this); }
    ~BSTArrayStorageBase() { BSTArrayBase_dtor(*this); }

    bool InitialReserve(const IAllocatorFunctor& functor, unsigned int reserveSize, unsigned int itemSize)
    {
        return BSTArrayBase_InitialReserve(*this, functor, reserveSize, itemSize);
    }
};

// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

template <class T, class Allocator>
class BSTArray;

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapStorage, public BSTArrayStorageBase
{
public:
    explicit BSTArray(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x1425d1200
template <>
BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
{
    FunctorScope<BSTArrayHeapAllocator> scope(this);
    InitialReserve(scope.functor, aiReserveSize, sizeof(bnet::VCCS::Fulfillment::EntitlementId));
}
}   // namespace f4m_1425d1200

// @f4 0x1425d12c0
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::Balance>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::Balance>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_1425d12d0 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

namespace VCCS { namespace Wallet { class Balance; } }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x1425d12d0
template <>
Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_1425d12d0

// @f4 0x1425d1410
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Catalog::Item>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::VCCS::Catalog::Item>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_1425d1420 {
extern const char DAT_143038800[];
extern const char DAT_1430387b0[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

namespace VCCS { namespace Catalog { class Item; } }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x1425d1420
template <>
Callback<UniquePtr<VCCS::Catalog::Item>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", DAT_143038800, DAT_1430387b0, 0x48))
        __debugbreak();
}

}
}   // namespace f4m_1425d1420

// @f4 0x1425d1560
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>   callback.h:71
namespace f4m_1425d1570 {
// src: PC_PDB_2019 0x1425d1570
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143048460;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425d1570 {
	__forceinline CallbackBase_1425d1570() {}
	virtual ~CallbackBase_1425d1570();
};

struct OwnedPtr_1425d1570 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425d1570() : ptr(0), deleter(0) {}
	~OwnedPtr_1425d1570();
};

struct Http_1425d1570 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425d1570()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425d1570 : CallbackBase_1425d1570 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425d1570 owned;
	void *field_28;
	Http_1425d1570 http;

	CallbackStub_1425d1570(const CallbackStub_1425d1570 &other);
};

CallbackStub_1425d1570::CallbackStub_1425d1570(const CallbackStub_1425d1570 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_1425d1570
