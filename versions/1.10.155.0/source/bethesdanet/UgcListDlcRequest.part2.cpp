#include "f4_common.h"
#include <new>

// @f4 0x142631a90
// ??0UgcListDlcRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@
namespace f4m_142631aa0 {

struct CbBase_142631970;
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
RequestString FUN_1426323c0(const void*);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace _impl { template<unsigned N, bool Expand, bool Terminate, class A> class FixedString; }
typedef _impl::FixedString<32, true, true, _impl::StdAllocator<char> > DlcName;
typedef _impl::FixedVector<DlcName, 16, true, _impl::StdAllocator<DlcName> > DlcNames;
typedef UniquePtr<DlcNames> DlcNamesCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<DlcNamesCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142631970&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
};
typedef HttpRequest<Callback<DlcNamesCallbackValue,HttpResponseInfo> > DlcNamesRequestBase;
class UgcListDlcRequest : public DlcNamesRequestBase {
public:
    UgcListDlcRequest(const void* service, const CbBase_142631970& callback);
};

// src: bnet::UgcListDlcRequest RTTI and the bound HTTP base constructor.
UgcListDlcRequest::UgcListDlcRequest(const void* service, const CbBase_142631970& callback)
    : DlcNamesRequestBase(6, service, FUN_1426323c0(service).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
}
}
}   // namespace f4m_142631aa0

// @f4 0x142632080
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdA
namespace f4m_142632090 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142632090 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142632090() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142632090 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142632090() : ptr(0), len(0) {}
    ~NetStringBase_142632090() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142632090 : NetStringBase_142632090 {
    wchar_t buf[48];

    NetString48_142632090(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142632090() {}
};

NetString2000_142632090 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142632090& name, const NetString2000_142632090& val);

struct HttpRequest_142632090 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142632090::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142632090(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142632090

// @f4 0x142632160
// ?ApplyResponse@UgcListDlcRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142632170 {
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
    T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }
    const T& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void impl_FixedVector_resize(size_t auiCount);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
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

    // Reads the named array of strings.
    __declspec(noalias) ErrorCode bnet_ElementNode_GetSubStringArray(const char* apName, StringRefArray& arStrings) const;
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
class UniquePtrTemp_FUN_142630fe0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142630fe0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<bnet::_impl::TextBuffer<0x30>, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::TextBuffer<0x30> > > Unknown142632170Dlcs;

// A value that may be unset.
template <class T>
struct Unknown142632170Optional {
    Unknown142632170Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142632170Callback {
    char acHeader[0x10];
    Unknown142632170Optional<bnet::UniquePtr<Unknown142632170Dlcs> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142632780::OnHttpError)
struct HttpResp_142632780 {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// A position in the names (an unchecked iterator).
struct Unknown142632170NameIter {
    explicit Unknown142632170NameIter(const bnet::StringRef* apName) : pName(apName) {}

    const bnet::StringRef* pName;
};

// Unescapes a reply string into a short text (UnescapeString, here given the name through its iterator).
__declspec(noalias) void bnet_JsonSubString_CopyTo(Unknown142632170NameIter aName, void* apText);

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown142632170Callback** appCallback);

// DAT_1430552e8 and its "not found" message.
extern const char DAT_1430552e8[];
extern const char DAT_143055300[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142632780::OnHttpError)
class ReqHandler_142632780 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142632780* apResp);

    // Handles the DLC reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_UgcListDlcRequest_ApplyResponse(HttpResp_142632780* apResp);

    char acData[0x22640];
    Unknown142632170Callback* m_pCallback;      // 22648
};

// Handles the DLC reply: reports HTTP errors, unescapes the DLC names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142632780::bnet_UgcListDlcRequest_ApplyResponse(HttpResp_142632780* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    bnet::StringRefArray kNames;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetSubStringArray(DAT_1430552e8, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_143055300);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142630fe0<Unknown142632170Dlcs> spDlcs(
        new (impl_Memory_s_allocator(sizeof(Unknown142632170Dlcs))) Unknown142632170Dlcs);
    size_t uiCount = kNames.size();
    Unknown142632170Dlcs* pDlcs = spDlcs.m_pObject;
    pDlcs->impl_FixedVector_resize(uiCount);
    for (size_t i = 0; i < uiCount; ++i) {
        bnet_JsonSubString_CopyTo(Unknown142632170NameIter(&kNames[i]), &(*pDlcs)[i]);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown142632170Dlcs>&&>(spDlcs);
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_142632170
