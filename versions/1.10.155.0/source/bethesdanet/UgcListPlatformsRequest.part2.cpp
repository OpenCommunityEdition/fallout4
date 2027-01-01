#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142633710
// ??$_Transform@PEAVJsonSubString@bnet@@PEAW4Platform@2@V<lambda_30ad536352c3d08415553de9a09d2ed2>@@@std@@YAPEAW4Platform@bnet@@PEAVJsonSubString@2@0PEAW412@V<lambda_30ad536352c3d08415553de9a09d2ed2>@@@
namespace f4m_142633720 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Template name and arguments from Append. Field names are inferred.
template <class Char, size_t Capacity, int, int, class Allocator>
class FixedString
{
public:
    Char* pBegin;
    Char* pEnd;
    Char* pCapacityEnd;
    size_t length;
    Char inlineText[Capacity]; // Character storage used when there is no heap capacity.

    ~FixedString()
    {
        if (pBegin)
            DAT_1465a34c0(pBegin);
    }

    const Char* c_str() const
    {
        return pCapacityEnd == pBegin ? inlineText : pBegin;
    }
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > PlatformString;

// Inferred from the pointer and length forwarded to Append.
struct TextRange
{
    const char* data;
    size_t length;
    TextRange(const TextRange& other) : data(other.data), length(other.length) {}
    PlatformString bnet_JsonSubString_str() const;
};

int bnet_PlatformStringToEnum(const char* name);

struct ParsePlatformName
{
    int operator()(TextRange name) const
    {
        return bnet_PlatformStringToEnum(name.bnet_JsonSubString_str().c_str());
    }
};

// src: reasoned from the platform-name conversion loop
int* TransformPlatformNames(const TextRange* first, const TextRange* last,
                            int* output, ParsePlatformName parse)
{
    for (; first != last; ++first, ++output)
        *output = parse(*first);
    return output;
}
}   // namespace f4m_142633720

// @f4 0x142633ef0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAE
namespace f4m_142633f00 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142633f00 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142633f00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142633f00 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142633f00() : ptr(0), len(0) {}
    ~NetStringBase_142633f00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142633f00 : NetStringBase_142633f00 {
    wchar_t buf[48];

    NetString48_142633f00(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142633f00() {}
};

NetString2000_142633f00 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142633f00& name, const NetString2000_142633f00& val);

struct HttpRequest_142633f00 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142633f00::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142633f00(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142633f00

// @f4 0x142633fd0
// ?ApplyResponse@ListPlatformsRequest@Ugc@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_142633fe0 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

// A view of a string in a reply.  src: f4decomp_symbols.json (TransformPlatformNames)
struct TextRange {
    const char* pText;
    size_t uiLength;
};

// Turns a platform name into its code.  src: f4decomp_symbols.json (TransformPlatformNames)
struct ParsePlatformName {
};

// A position in the names (an unchecked iterator).
struct Unknown142633fe0NameIter {
    const TextRange* pName;
};

// Parses every platform name into the output (std::_Transform1).
__declspec(noalias) int* std_Transform(Unknown142633fe0NameIter aFirst, Unknown142633fe0NameIter aLast, int* apOut, ParsePlatformName aParse);

// std::transform: parses the names in the range, when there are any.
inline int* Transform(const TextRange* apFirst, const TextRange* apLast, int* apOut, ParsePlatformName aParse)
{
    if (apFirst != apLast) {
        Unknown142633fe0NameIter kFirst = {apFirst};
        Unknown142633fe0NameIter kLast = {apLast};
        return std_Transform(kFirst, kLast, apOut, aParse);
    }
    return apOut;
}

// A vector of ints with room for ten inline.  src: f4decomp_symbols.json (SmallUIntArray::Resize)
class SmallUIntArray {
public:
    SmallUIntArray() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    int* data() { return !UsesFixed() ? m_pFirst : m_aiFixed; }

    __declspec(noalias) void Resize(size_t auiCount);

    int* m_pFirst;      // 00
    int* m_pLast;       // 08
    int* m_pEnd;        // 10
    size_t m_uiSize;    // 18
    int m_aiFixed[10];  // 20
};

namespace bnet {

// A vector of text ranges with room for eight inline.
struct Unknown142633fe0Names {
    Unknown142633fe0Names() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~Unknown142633fe0Names()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    const TextRange* Fixed() const { return reinterpret_cast<const TextRange*>(m_acFixed); }
    const TextRange* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const TextRange* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    TextRange* m_pFirst;        // 00
    TextRange* m_pLast;         // 08
    TextRange* m_pEnd;          // 10
    size_t m_uiSize;            // 18
    char m_acFixed[8 * sizeof(TextRange)];   // 20
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode bnet_ElementNode_GetNode(const char* apName, const ElementNode** appChild) const;
    // Reads the named array of strings.
    __declspec(noalias) ErrorCode bnet_ElementNode_GetSubStringArray(const char* apName, Unknown142633fe0Names& arNames) const;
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
class UniquePtrTemp_FUN_142633310 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_142633310(T* apObject);
};

}  // namespace bnet

// A value that may be unset.
template <class T>
struct Unknown142633fe0Optional {
    Unknown142633fe0Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142633fe0Callback {
    char acHeader[0x10];
    Unknown142633fe0Optional<bnet::UniquePtr<SmallUIntArray> > kData;     // 10
    uint64_t uiResult;                                                  // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142634650::OnHttpError)
struct HttpResp_142634650 {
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
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown142633fe0Callback** appCallback);

// "platform.response", "platforms" and their "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_1430543c0[];
extern const char DAT_143055748[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142634650::OnHttpError)
class ReqHandler_142634650 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142634650* apResp);

    // Handles the platforms reply.
    bnet::UniquePtr<bnet::BaseCallback> Ugc_ListPlatformsRequest_ApplyResponse(HttpResp_142634650* apResp);

    char acData[0x22640];
    Unknown142633fe0Callback* m_pCallback;      // 22648
};

// Handles the platforms reply: reports HTTP errors, parses the platform names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142634650::Ugc_ListPlatformsRequest_ApplyResponse(HttpResp_142634650* apResp)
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
    bnet::Unknown142633fe0Names kNames;
    if (pResponse->bnet_ElementNode_GetSubStringArray(DAT_1430543c0, kNames) != bnet::ElementNode::kOK) {
        SetError(DAT_143055748);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_FUN_142633310<SmallUIntArray> spPlatforms(
        new (impl_Memory_s_allocator(sizeof(SmallUIntArray))) SmallUIntArray);
    SmallUIntArray* pPlatforms = spPlatforms.m_pObject;
    pPlatforms->Resize(kNames.m_uiSize);
    Transform(kNames.begin(), kNames.end(), pPlatforms->data(), ParsePlatformName());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<SmallUIntArray>&&>(spPlatforms);
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_142633fe0
