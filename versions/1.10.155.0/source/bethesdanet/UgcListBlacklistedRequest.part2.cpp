#include "f4_common.h"
#include <algorithm>
#include <vector>
#include <new>

// @f4 0x142639c80
// ??$_Insertion_sort1@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00@Z
namespace f4m_142639c90 {
extern void (*DAT_1465a34c0)(void*);

int impl_StringUtil_Compare(const char* left, const char* right, size_t count);

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator // src: allocator type in the vector move assignment symbol
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}

    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    void deallocate(T* memory, size_t)
    {
        DAT_1465a34c0(memory);
    }

    T* allocate(size_t count);
    size_t max_size() const { return size_t(-1) / sizeof(T); }

    template <class U>
    bool operator==(const StdAllocator<U>&) const { return true; }

    template <class U>
    bool operator!=(const StdAllocator<U>&) const { return false; }
};

namespace _detail {

template <class Char, size_t Capacity, bool Terminated, bool CanGrow, class Allocator>
class FixedString // src: type in the Append symbol
{
public:
    FixedString(FixedString&& source)
    {
        Clear();
        MoveFrom(source);
    }

    FixedString& operator=(FixedString&& source)
    {
        Clear();
        MoveFrom(source);
        return *this;
    }

    bool operator<(const FixedString& right) const
    {
        return impl_StringUtil_Compare(Data(), right.Data(), (std::min)(length + 1, right.length + 1)) < 0;
    }

private:
    void Append(const Char* text, size_t count); // src: Append symbol

    const Char* Data() const
    {
        return UsesHeap() ? storage.data() : inlineText;
    }

    bool UsesHeap() const
    {
        return storage.capacity() != 0;
    }

    void Clear()
    {
        length = 0;
        inlineText[0] = Char();
        storage.clear();
    }

    void MoveFrom(FixedString& source)
    {
        if (source.UsesHeap())
        {
            storage = std::move(source.storage);
            length = source.length;
        }
        else
        {
            Append(source.Data(), source.length);
        }
        source.Clear();
    }

    std::vector<Char, Allocator> storage;
    size_t length;
    Char inlineText[Capacity];
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

// src: specialization in the Append symbol
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;

String* std_Move_backward(String* first, String* last, String* result, std::bidirectional_iterator_tag);

// src: reasoned insertion sort over a range of fixed strings
void std_Insertion_sort1(String* first, String* last)
{
    if (first == last)
        return;

    for (String* next = first; ++next != last;)
    {
        String* hole = next;
        String value = std::move(*next);
        if (value < *first)
        {
            std_Move_backward(first, next, ++hole, std::bidirectional_iterator_tag());
            *first = std::move(value);
        }
        else
        {
            for (String* previous = hole; value < *--previous; hole = previous)
                *hole = std::move(*previous);
            *hole = std::move(value);
        }
    }
}
}   // namespace f4m_142639c90

// @f4 0x14263a010
// ??$_Make_heap@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0PEA_J0@Z
namespace f4m_14263a020 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<C, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
    C m_buffer[N];

    FixedString(FixedString&& arOther) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (arOther.UsesDynamicBuffer()) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else if (arOther.UsesInlineBuffer()) {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        Clear();
        if (arOther.UsesDynamicBuffer()) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else if (arOther.UsesInlineBuffer()) {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
        return *this;
    }

    bool UsesDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }
    bool UsesInlineBuffer() const { return m_dynamicBuffer.capacity() == 0; }

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};
}
}

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > FixedStringT;

void std_Adjust_heap(FixedStringT* apFirst, __int64 aiHole, __int64 aiBottom, FixedStringT&& arValue);

void std_Make_heap(FixedStringT* apFirst, FixedStringT* apLast, __int64* apDiff, FixedStringT* apValue)
{
    __int64 iBottom = apLast - apFirst;
    for (__int64 iHole = iBottom / 2; 0 < iHole;) {
        --iHole;
        FixedStringT kValue(std::move(*(apFirst + iHole)));
        std_Adjust_heap(apFirst, iHole, iBottom, std::move(kValue));
    }
}
}   // namespace f4m_14263a020

// @f4 0x14263a550
// ??$_Pop_heap_0@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00@Z
namespace f4m_14263a560 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<C, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
    C m_buffer[N];

    FixedString(FixedString&& arOther) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (arOther.m_dynamicBuffer.capacity() != 0) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        Clear();
        if (arOther.m_dynamicBuffer.capacity() != 0) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
        return *this;
    }

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};
}
}

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > FixedStringT;

void std_Adjust_heap(FixedStringT* apFirst, __int64 aiHole, __int64 aiBottom, FixedStringT&& arValue);

void std_Pop_heap_0(FixedStringT* apFirst, FixedStringT* apLast, FixedStringT* apValue)
{
    FixedStringT kValue(std::move(*(apLast - 1)));
    *(apLast - 1) = std::move(*apFirst);
    std_Adjust_heap(apFirst, 0, (apLast - 1) - apFirst, std::move(kValue));
}
}   // namespace f4m_14263a560

// @f4 0x14263b130
// ??$swap@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXAEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0@Z
namespace f4m_14263b140 {
extern void (*DAT_1465a34c0)(void*);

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
    void Append(const T* text, unsigned __int64 count);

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

typedef bnet::_impl::_detail::FixedString<char, 10, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace f4m_14263b140

// @f4 0x14263b380
// ??0UgcListBlacklistedRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBV?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$Fi
namespace f4m_14263b390 {
// src: RTTI (??_7UgcListBlacklistedRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<const FixedVector<FixedString<10>,16>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list blacklisted" query URL for the current platform into a temporary,
// hands it to the HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class BlacklistCallback;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int bnet_GetCurrentPlatform();
    QueryString FUN_14263bc30(const Session* apSession, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestBlacklist_FUN_14263b280;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<const FixedVector<FixedString<10>,16>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestBlacklist_FUN_14263b280 : public BaseHttpRequest
    {
    public:
        HttpRequestBlacklist_FUN_14263b280(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const BlacklistCallback& akCallback, bool abFlag);
    };

    class UgcListBlacklistedRequest : public HttpRequestBlacklist_FUN_14263b280
    {
    public:
        UgcListBlacklistedRequest(const Session* apSession, const BlacklistCallback& akCallback);
        virtual ~UgcListBlacklistedRequest();
    };

    UgcListBlacklistedRequest::UgcListBlacklistedRequest(const Session* apSession, const BlacklistCallback& akCallback) :
        HttpRequestBlacklist_FUN_14263b280(6, apSession, FUN_14263bc30(apSession, bnet_GetCurrentPlatform()).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
    }
}
}   // namespace f4m_14263b390

// @f4 0x14263b840
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdA
namespace f4m_14263b850 {
// bnet_HttpRequest_AddUserAgentHeader: HttpRequest::AddUserAgentHeader(GlobalInfo const&).
// Adds the "User-Agent" header, built from the client global info, to the request.

struct GlobalInfo;

extern char DAT_143050698[];              // header name text
extern void (*DAT_1465a34c0)(void*);      // operator delete

extern unsigned long long impl_StringUtil_CodePointLength(const wchar_t* text);
extern void detail_FixedString_Append(void* string, const wchar_t* text, unsigned long long length);

// Fixed-capacity wide string with inline storage, as used by the HTTP layer.
struct HttpHeaderValue
{
    void* mData;                 // +0x00
    wchar_t mBuffer[4058];       // +0x08

    ~HttpHeaderValue()
    {
        if (mData)
            DAT_1465a34c0(mData);
    }
};

extern HttpHeaderValue bnet_MakeUserAgentValue(const GlobalInfo& info);

// The heap block of the header's name.
struct WideBlock
{
    void* mFirst;
    void* mLast;
    void* mEnd;

    WideBlock() : mFirst(0), mLast(0), mEnd(0) {}
    ~WideBlock()
    {
        if (mFirst)
            DAT_1465a34c0(mFirst);
    }
};

struct HttpHeaderName
{
    WideBlock mData;
    unsigned long long mLength;
    wchar_t mBuffer[48];

    explicit HttpHeaderName(const wchar_t* text) : mLength(0)
    {
        mBuffer[0] = 0;
        mData.mLast = mData.mFirst;
        detail_FixedString_Append(this, text, impl_StringUtil_CodePointLength(text));
    }
};

extern void bnet_BaseHttpRequest_AddHeader(void* request, HttpHeaderName&& key, HttpHeaderValue&& value);

void bnet_HttpRequest_AddUserAgentHeader(void* self, const GlobalInfo& info)
{
    bnet_BaseHttpRequest_AddHeader(self, HttpHeaderName((const wchar_t*)DAT_143050698), bnet_MakeUserAgentValue(info));
}
}   // namespace f4m_14263b850

// @f4 0x14263b920
// ?ApplyResponse@UgcListBlacklistedRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263b930 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    const T* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    ~FixedString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    // Unescapes the text.
    __declspec(noalias) _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > bnet_JsonSubString_str() const;

    const char* pText;
    size_t uiLength;
};

typedef _impl::FixedVector<StringRef, 16, 1, _impl::StdAllocator<StringRef> > StringRefArray;

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode bnet_ElementNode_GetNode(const char* apName, const ElementNode** appChild) const;
    // Reads the named array of strings.
    __declspec(noalias) ErrorCode bnet_ElementNode_GetSubStringArray(const char* apName, StringRefArray& arStrings) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~UniquePtr() throw()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_FUN_1426397a0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_1426397a0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > ContentId;

// A list of content ids with room for sixteen inline.  src: f4decomp_symbols.json (DynArray_14263bd30::push_back)
class DynArray_14263bd30 {
public:
    DynArray_14263bd30() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    ContentId* Fixed() { return reinterpret_cast<ContentId*>(m_auiFixed); }
    ContentId* begin() { return !UsesFixed() ? m_pFirst : Fixed(); }
    ContentId* end() { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void push_back(ContentId&& arId);

    ContentId* m_pFirst;        // 00
    ContentId* m_pLast;         // 08
    ContentId* m_pEnd;          // 10
    size_t m_uiSize;            // 18
    uint64_t m_auiFixed[16 * sizeof(ContentId) / 8];    // 20
};

// Sorts the ids (std::_Sort).
void std_Sort(ContentId* apFirst, ContentId* apLast, ptrdiff_t aiCount);

// std::sort.
inline void Sort(ContentId* apFirst, ContentId* apLast)
{
    std_Sort(apFirst, apLast, apLast - apFirst);
}

// A value that may be unset.
template <class T>
struct Unknown14263b930Optional {
    Unknown14263b930Optional& operator=(T&& arValue)
    {
        bSet = true;
        T kValue(static_cast<T&&>(arValue));
        tValue = static_cast<T&&>(kValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown14263b930Callback {
    char acHeader[0x10];
    Unknown14263b930Optional<bnet::UniquePtr<DynArray_14263bd30> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14263bf30::OnHttpError)
struct HttpResp_14263bf30 {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown14263b930Callback** appCallback);

// "platform.response", "content" and their "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_142eda128[];
extern const char DAT_1430567f8[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14263bf30::OnHttpError)
class ReqHandler_14263bf30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_14263bf30* apResp);

    // Handles the content reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_UgcListBlacklistedRequest_ApplyResponse(HttpResp_14263bf30* apResp);

    char acData[0x22640];
    Unknown14263b930Callback* m_pCallback;      // 22648
};

// Handles the content reply: reports HTTP errors, unescapes the content ids into a new sorted list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_14263bf30::bnet_UgcListBlacklistedRequest_ApplyResponse(HttpResp_14263bf30* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    const bnet::ElementNode* pResponse;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetNode(DAT_143052be8, &pResponse) != bnet::ElementNode::kOK) {
        SetError(DAT_143052c00);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_1426397a0<DynArray_14263bd30> spContent(
        new (impl_Memory_s_allocator(sizeof(DynArray_14263bd30))) DynArray_14263bd30);
    bnet::StringRefArray kNames;
    if (pResponse->bnet_ElementNode_GetSubStringArray(DAT_142eda128, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_1430567f8);
        return MakeResult(0x0002000000000005ull);
    }
    DynArray_14263bd30* pContent = spContent.m_pObject;
    for (const bnet::StringRef* __restrict pName = kNames.begin(), * pEnd = kNames.end(); pName != pEnd; ++pName) {
        pContent->push_back(pName->bnet_JsonSubString_str());
    }
    Sort(pContent->begin(), pContent->end());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<DynArray_14263bd30>&&>(spContent);
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_14263b930

// @f4 0x14263bf20
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllo
namespace f4m_14263bf30 {
struct FixedStr_14263bf30;
extern "C" void detail_FixedString_Append_2(FixedStr_14263bf30* dst, const char* src, size_t len);

struct FixedStr_14263bf30 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14263bf30& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14263bf30 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14263bf30 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14263bf30 msg;
    FixedStr_14263bf30 detail;
};

struct ResultObj_14263bf30 {
    uint8_t pad[0x30];
    ErrorBlock_14263bf30 err;
};

struct HttpResp_14263bf30 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14263bf30 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14263bf30* result;

    void OnHttpError(HttpResp_14263bf30* resp);
};

extern "C" RawBody_14263bf30* bnet_HttpResponse_GetErrorMessage(HttpResp_14263bf30* resp, RawBody_14263bf30* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14263bf30* body, FixedStr_14263bf30* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14263bf30* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14263bf30::OnHttpError(HttpResp_14263bf30* resp) {
    RawBody_14263bf30 rawBody;
    RawBody_14263bf30* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14263bf30 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14263bf30 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14263bf30* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14263bf30* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14263bf30* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14263bf30*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14263bf30*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14263bf30
