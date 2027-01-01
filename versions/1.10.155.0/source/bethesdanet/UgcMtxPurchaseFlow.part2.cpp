#include "f4_common.h"
#include <new>

// @f4 0x142688150
// ??$swap@V?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXAEAV?$FixedString@$0CA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0@Z
namespace f4m_142688160 {
extern void (*DAT_1465a34c0)(void*);

// the 32-character fixed string's append helper (its template name is not bound)
class DynFixedString_142689220
{
public:
    void Append(const char* text, unsigned __int64 count);
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            DAT_1465a34c0(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count)
    {
        reinterpret_cast<DynFixedString_142689220*>(this)->Append(text, count);
    }

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 32, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_142688160

// @f4 0x1426887f0
// ??0UgcMtxPurchaseFlow@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Id@Price@VCCS@1@V?$ArrayView@PEBD@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttp
namespace f4m_142688800 {

extern void* (*impl_Memory_s_allocator)(unsigned int size);   // bnet::_impl::Memory::s_allocator

namespace bnet
{
typedef void (*Deleter)(void*);

class User;
class GlobalInfo;

namespace VCCS
{
namespace Wallet
{
class PurchaseResult;
}
namespace Price
{
enum Id
{
    kIdUnknown
};
}
}

namespace ta
{
struct NonThreadSafe;
struct ErrorPropagation;
}

enum BNetError
{
    kBNetErrorNone
};

template <class T>
class ArrayView
{
public:
    const T* begin() const { return m_data; }
    const T* end() const { return m_data + m_size; }

    const T* m_data;
    unsigned __int64 m_size;
};

class OnOperationCompleted
{
public:
    void* m_handler;
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    T* operator->() const { return m_ptr; }

    T* m_ptr;
    Deleter m_deleter;
};

class HttpResponseInfo
{
public:
    __int64 m_code;
};

struct ShortText
{
    ShortText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x208];
};

struct LongText
{
    LongText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x200];
};

class CallbackBase
{
public:
    virtual ~CallbackBase() {}
};

template <class R, class I>
class Callback : public CallbackBase
{
public:
    typedef R Result;
    Callback() : m_operationId(-1), m_hasResult(false), m_error(0), m_status(-1) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;
    virtual void Cancel() const = 0;
    virtual void Fail() const = 0;
    virtual UniquePtr<Callback> Clone() const = 0;

    __int64 m_operationId;
    bool m_hasResult;
    R m_result;
    __int64 m_error;
    __int64 m_status;
    __int64 m_unk38;
    ShortText m_message;
    LongText m_details;
};

template <class C, class O>
class CallbackBind : public C
{
public:
    typedef typename C::Result R;
    typedef void (O::*Method)(R& result, HttpResponseInfo info);

    CallbackBind(O* obj, Method method) : m_obj(obj), m_method(method) {}
    virtual void Invoke(R& result, HttpResponseInfo info) {}
    virtual void Cancel() const {}
    virtual void Fail() const {}
    virtual UniquePtr<C> Clone() const;

    O* m_obj;
    Method m_method;
};

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseCallback;

namespace Wallet_PurchaseRequest_ctor
{
class PurchaseRequest
{
public:
    PurchaseRequest(const User& user, const GlobalInfo& globalInfo, VCCS::Price::Id priceId,
                    const PurchaseCallback& callback);
};
}
using Wallet_PurchaseRequest_ctor::PurchaseRequest;

namespace impl_UniquePtrFactory_Create
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(PurchaseRequest* ptr);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using impl_UniquePtrFactory_Create::RequestOwner;

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

namespace bnet_TransportFactory_Create
{
class HttpOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    HttpOwner(RequestOwner&& other, ConvertTag tag = ConvertTag());
    ~HttpOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using bnet_TransportFactory_Create::HttpOwner;

namespace impl_UniquePtrFactory_StaticCast
{
class RequestPtr
{
public:
    void* m_ptr;
    Deleter m_deleter;
    RequestPtr(HttpOwner&& other);
    RequestPtr(const RequestPtr& other);
    ~RequestPtr();
};
}
using impl_UniquePtrFactory_StaticCast::RequestPtr;

namespace bnet_UserProvider_ctor
{
class UserContext
{
public:
    UserContext(const User& user);
    ~UserContext();

    void* m_user;
    void* m_session;
    void* m_token;
};
}
using bnet_UserProvider_ctor::UserContext;

class Job
{
public:
    virtual ~Job();
    __int64 m_unk08;
    __int64 m_unk10;
};

class IJobCollection
{
public:
    virtual void Add(RequestPtr job);
    void detail_Composite_Push(RequestPtr job);
};

template <class TA>
class Composite_FUN_1425fbc10 : public Job, public IJobCollection
{
public:
    Composite_FUN_1425fbc10();
    __int64 m_unk20, m_unk28, m_unk30, m_unk38, m_unk40, m_unk48, m_unk50, m_unk58;
    __int64 m_unk60, m_unk68, m_unk70, m_unk78, m_unk80, m_unk88, m_unk90, m_unk98;
    __int64 m_unkA0, m_unkA8, m_unkB0, m_unkB8, m_unkC0, m_unkC8, m_unkD0, m_unkD8;
    __int64 m_unkE0, m_unkE8, m_unkF0, m_unkF8, m_unk100, m_unk108, m_unk110, m_unk118;
};

template <class TA, class EP>
class Sequence : public Composite_FUN_1425fbc10<TA>
{
public:
    Sequence() {}
    virtual void Tick();
};

namespace _impl
{
class AsyncOperation;

template <class T, class E>
class Observable
{
public:
    Observable();
    virtual ~Observable();
    __int64 m_operationId;
    __int64 m_unk10;
    __int64 m_unk18;
    __int64 m_unk20;
};

class Memory
{
public:
    template <class T, unsigned int Size, class A1, class A2, class A3, class A4>
    static T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4)
    {
        return new (impl_Memory_s_allocator(Size)) T(a1, a2, a3, a4);
    }
};
}

struct SmallString
{
    const char* c_str() const
    {
        const char* text = m_begin;
        if (m_end == text)
            text = m_inline;
        return text;
    }

    const char* m_begin;
    const char* m_last;
    const char* m_end;
    unsigned __int64 m_length;
    char m_inline[0x20];
};

template <class T>
class Vector
{
public:
    Vector() : m_first(0), m_last(0), m_end(0) {}
    ~Vector();

    T* m_first;
    T* m_last;
    T* m_end;
};

template <class T, int N>
class FixedVector : public Vector<T>
{
public:
    FixedVector() : m_size(0) {}
    template <class It>
    FixedVector(It first, It last) : m_size(0)
    {
        impl_FixedVector_assign(first, last);
    }
    ~FixedVector();

    T* begin() { return this->m_first != this->m_last ? this->m_first : m_static; }
    T* end() { return this->m_first != this->m_last ? this->m_first + m_size : m_static + m_size; }

    static void Construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    bool Inside(const T* ptr) const { return ptr < m_last && m_first <= ptr; }

    void PushBackHeap(const T& value)
    {
        if (!(Inside(&value))) {
            if (this->m_last == this->m_end)
                std_vector_Reserve(1);
            auto t1 = this->m_last;
            Construct(t1, value);
            ++this->m_last;
        } else {
            unsigned __int64 index = &value - this->m_first;
            if (this->m_last == this->m_end)
                std_vector_Reserve(1);
            Construct(this->m_last, this->m_first[index]);
            ++this->m_last;
        }
        auto t2 = this->m_last;
        auto t3 = this->m_first;
        m_size = t2 - t3;
    }

    void push_back(const T& value)
    {
        unsigned __int64 count;
        if (this->m_first != this->m_last)
        {
            PushBackHeap(value);
        }
        else if ((count = m_size + 1) > N)
        {
            impl_FixedVector_CopyStaticToDynamic(count);
            PushBackHeap(value);
        }
        else
        {
            ::new (&m_static[count - 1]) T(value);
            ++m_size;
        }
    }

    void impl_FixedVector_assign(const char* const* first, const char* const* last);
    void impl_FixedVector_CopyStaticToDynamic(unsigned __int64 count);
    void std_vector_Reserve(unsigned __int64 count);

    unsigned __int64 m_size;
    T m_static[N];
};

class UgcMtxPurchaseFlow : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    UgcMtxPurchaseFlow(const User& user, const GlobalInfo& globalInfo, VCCS::Price::Id priceId,
                       ArrayView<const char*> items, const OnOperationCompleted& onCompleted,
                       const PurchaseCallback& callback);
    virtual ~UgcMtxPurchaseFlow();

    void bnet_UgcMtxPurchaseFlow_OnPurchaseCompleted(UniquePtr<VCCS::Wallet::PurchaseResult>& result, HttpResponseInfo info);

    OnOperationCompleted m_onCompleted;
    UniquePtr<PurchaseCallback> m_callback;
    UserContext m_user;
    FixedVector<SmallString, 4> m_items;
    FixedVector<const char*, 4> m_purchasedItems;
    bool m_done;
    int32_t m_state;
};

typedef CallbackBind<PurchaseCallback, UgcMtxPurchaseFlow> PurchaseCallbackBind;

// src: PDB 1.10.155
UgcMtxPurchaseFlow::UgcMtxPurchaseFlow(const User& user, const GlobalInfo& globalInfo, VCCS::Price::Id priceId,
                                       ArrayView<const char*> items, const OnOperationCompleted& onCompleted,
                                       const PurchaseCallback& callback)
    : m_onCompleted(onCompleted), m_callback(callback.Clone()), m_user(user), m_items(items.begin(), items.end()),
      m_done(false), m_state(0)
{
    __int64 operationId = m_operationId;
    m_callback->m_operationId = operationId;
    detail_Composite_Push(RequestPtr(HttpOwner(RequestOwner(_impl::Memory::New<PurchaseRequest, 0x22668>(
        user, globalInfo, priceId, PurchaseCallbackBind(this, &UgcMtxPurchaseFlow::bnet_UgcMtxPurchaseFlow_OnPurchaseCompleted))))));
    for (const SmallString& item : m_items) {
        const char* str;
        if (item.m_end == item.m_begin)
            str = item.c_str();
        else
            str = item.m_begin;
        m_purchasedItems.push_back(str);
    }
}
}
}   // namespace f4m_142688800
