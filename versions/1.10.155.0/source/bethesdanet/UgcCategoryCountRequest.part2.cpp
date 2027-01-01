#include "f4_common.h"
#include <new>

// @f4 0x142625a60
// ??0UgcCategoryCountRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUgcFilterInfo@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bne
namespace f4m_142625a70 {
struct CbBase_142625850;
namespace bnet {
    namespace _impl {
        template<class T> class StdAllocator;
        template<unsigned N, bool Expand, bool NullTerminate, class A> class FixedString;
        template<class T, unsigned N, bool Expand, class A> class FixedVector;
    }
    template<class T> class Count;
    template<class T> class UniquePtr;
    template<class T, class Info> class Callback;
    class HttpResponseInfo;
    template<class C> class HttpRequest {
    public:
        HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
        virtual ~HttpRequest();
        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddLanguage();
    };
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > CategoryName;
    typedef Count<CategoryName> CategoryCount;
    typedef _impl::FixedVector<CategoryCount, 40, true, _impl::StdAllocator<CategoryCount> > CategoryCounts;
    typedef HttpRequest<Callback<UniquePtr<CategoryCounts>, HttpResponseInfo> > CountRequestBase;
}
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
struct RequestOptions {
    unsigned char prefix[0x1258];
    char field[1];
};
extern const char* bnet_UgcCategoryCountRequest_ENDPOINT;
RequestString bnet_UgcUtil_GenerateFilterUrl(const char*, const RequestOptions*, const char*);

namespace bnet {
    class UgcCategoryCountRequest : public CountRequestBase {
    public:
        UgcCategoryCountRequest(const void*, const RequestOptions*, const CbBase_142625850&);
    };

    // src: RTTI for bnet::UgcCategoryCountRequest
    UgcCategoryCountRequest::UgcCategoryCountRequest(const void* service, const RequestOptions* options,
        const CbBase_142625850& callback)
        : CountRequestBase(6, service, bnet_UgcUtil_GenerateFilterUrl(bnet_UgcCategoryCountRequest_ENDPOINT, options,
            options ? options->field : nullptr).Data(), 0, callback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey();
        bnet_BaseHttpRequest_AddFingerprint();
        bnet_BaseHttpRequest_AddLanguage();
    }
}
}   // namespace f4m_142625a70

// @f4 0x142625fe0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@$0CI@$00V?$StdAllocator@V?$Count@V?$Fixed
namespace f4m_142625ff0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142625ff0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142625ff0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142625ff0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142625ff0() : ptr(0), len(0) {}
    ~NetStringBase_142625ff0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142625ff0 : NetStringBase_142625ff0 {
    wchar_t buf[48];

    NetString48_142625ff0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142625ff0() {}
};

NetString2000_142625ff0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142625ff0& name, const NetString2000_142625ff0& val);

struct HttpRequest_142625ff0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142625ff0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142625ff0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142625ff0

// @f4 0x1426260c0
// ?ApplyResponse@UgcCategoryCountRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426260d0 {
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
    __forceinline T& back() { return !UsesFixed() ? m_pFirst[m_uiSize - 1] : Fixed()[m_uiSize - 1]; }

    // Appends a copy.
    void impl_FixedVector_push_back(const T& arValue);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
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
    StringRef() : pText(0), uiLength(0) {}

    // Copies into a short string.
    void bnet_JsonSubString_CopyTo(_impl::HeapString<0x40>* apText) const;

    const char* pText;
    size_t uiLength;
};


// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named int child.
    ErrorCode bnet_ElementNode_GetInteger(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode bnet_ElementNode_GetString(const char* apName, StringRef* apValue) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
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
class UniquePtrTemp_FUN_142624cb0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142624cb0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

// A category: its name and how many items it holds.
struct Unknown1426260d0Category {
    Unknown1426260d0Category() : iCount(-1) {}

    bnet::_impl::HeapString<0x40> kName;    // 00
    int iCount;                             // 60
};

typedef bnet::_impl::FixedVector<Unknown1426260d0Category, 40, 1, bnet::_impl::StdAllocator<Unknown1426260d0Category> > Unknown1426260d0Categories;
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 64, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown1426260d0Nodes;

// A value that may be unset.
template <class T>
struct Unknown1426260d0Optional {
    Unknown1426260d0Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown1426260d0Callback {
    char acHeader[0x10];
    Unknown1426260d0Optional<bnet::UniquePtr<Unknown1426260d0Categories> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142626830::OnHttpError)
struct HttpResp_142626830 {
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
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown1426260d0Callback** appCallback);

// "platform.response.categories", "count", "name" and their "not found" messages.
extern const char DAT_1430532b8[];
extern const char DAT_1430532d8[];
extern const char DAT_142d1a3a4[];
extern const char DAT_143053310[];
extern const char DAT_142d1edac[];
extern const char DAT_143053330[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142626830::OnHttpError)
class ReqHandler_142626830 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142626830* apResp);

    // Handles the categories reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_UgcCategoryCountRequest_ApplyResponse(HttpResp_142626830* apResp);

    char acData[0x22640];
    Unknown1426260d0Callback* m_pCallback;      // 22648
};

// Handles the categories reply: reports HTTP errors, reads each category's count and name into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142626830::bnet_UgcCategoryCountRequest_ApplyResponse(HttpResp_142626830* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    Unknown1426260d0Nodes kNodes;
    if (apResp->bnet_HttpResponse_GetData()->GetElementNodeArray(DAT_1430532b8, kNodes) != bnet::ElementNode::kOK) {
        SetError(DAT_1430532d8);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142624cb0<Unknown1426260d0Categories> spCategories(
        new (impl_Memory_s_allocator(sizeof(Unknown1426260d0Categories))) Unknown1426260d0Categories);
    Unknown1426260d0Categories* pCategories = spCategories.m_pObject;
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        pCategories->impl_FixedVector_push_back(Unknown1426260d0Category());
        int iCount = 0;
        if ((*pNode)->bnet_ElementNode_GetInteger(DAT_142d1a3a4, &iCount) != bnet::ElementNode::kOK) {
            SetError(DAT_143053310);
            return MakeResult(0x0002000000000005ull);
        }
        pCategories->back().iCount = iCount;
        bnet::StringRef kName;
        if ((*pNode)->bnet_ElementNode_GetString(DAT_142d1edac, &kName) != bnet::ElementNode::kOK) {
            SetError(DAT_143053330);
            return MakeResult(0x0002000000000005ull);
        }
        kName.bnet_JsonSubString_CopyTo(&pCategories->back().kName);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown1426260d0Categories>&&>(spCategories);
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_1426260d0
