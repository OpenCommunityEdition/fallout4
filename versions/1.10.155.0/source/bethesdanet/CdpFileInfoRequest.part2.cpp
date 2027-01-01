#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <utility>

// @f4 0x1426995b0
// ??$AddHeader@AEAY0O@$$CB_WV?$NetString@$0PNA@$00$00@bnet@@@BaseHttpRequest@bnet@@QEAAXAEAY0O@$$CB_W$$QEAV?$NetString@$0PNA@$00$00@1@@Z
namespace f4m_1426995c0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_Append(void* dst, const void* src) throw(...);
    void detail_FixedString_op_assign(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426995c0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426995c0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426995c0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426995c0 {
    BNetBuf_1426995c0 s0;
    BNetBuf_1426995c0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426995c0 {
    Entry2040_1426995c0* end;
    Entry2040_1426995c0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426995c0* Back() {
        Entry2040_1426995c0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426995c0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426995c0 {
    uint8_t pad00[0x1198];
    Ring_1426995c0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426995c0(Container_1426995c0* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426995c0 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    Entry2040_1426995c0* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    detail_FixedString_Append(&b1->s0, pKey);

    Entry2040_1426995c0* b2 = self->ring.Back();
    detail_FixedString_op_assign(&b2->s1, pVal);
}
}   // namespace f4m_1426995c0

// @f4 0x14269a760
// ??0CdpFileInfoRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBVCdpFileLocation@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_14269a770 {
struct CbBase_14269a500;
struct Container_1426995c0;
extern void (*DAT_1465a34c0)(void* apMemory);
extern const char DAT_1430670d8[];  // header name for the token value

size_t impl_StringUtil_CodePointLength(const char* apText);

// Heap part of a bnet fixed string; used once the text outgrows the inline storage.
template <class Char>
struct FixedStringBuffer {
    Char* pFirst;
    Char* pLast;
    Char* pEnd;

    FixedStringBuffer() : pFirst(0), pLast(0), pEnd(0) {}
    void clear() { pLast = pFirst; }
    ~FixedStringBuffer()
    {
        if (pFirst) {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Template name and arguments from the Append symbols of the 256 and 32 character forms.
template <class Char, size_t Capacity, bool B1, bool B2, class Allocator>
struct FixedString {
    FixedStringBuffer<Char> kBuffer;
    uint64_t uiSize;
    Char aStorage[Capacity];  // inline text, used while the heap buffer is empty

    const Char* c_str() const { return kBuffer.pEnd != kBuffer.pFirst ? kBuffer.pFirst : aStorage; }
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, true, true, bnet::_impl::StdAllocator<char> > UrlString;
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > IdString;

// Session text read at +0xEA8 of the session data; its inline capacity is not known, so only
// the first inline character is declared.
struct SessionString {
    FixedStringBuffer<char> kBuffer;
    uint64_t uiSize;
    char aStorage[1];

    const char* c_str() const { return kBuffer.pEnd != kBuffer.pFirst ? kBuffer.pFirst : aStorage; }
};

// Wide string with 4048 characters of inline storage (size 0x1FC0).
// The storage of an empty wide string.
struct WStringStorage {
    FixedStringBuffer<wchar_t> kBuffer;
    uint64_t uiSize;
    wchar_t aStorage[4048];

    WStringStorage() : uiSize(0)
    {
        aStorage[0] = 0;
        kBuffer.clear();
    }
};

struct FixedWString_1426287e0 : WStringStorage {

    explicit FixedWString_1426287e0(const char* apText)
    {
        AssignChar_1426287e0(apText, impl_StringUtil_CodePointLength(apText) + 1);
    }
    void AssignChar_1426287e0(const char* apText, size_t auiLength);
    size_t capacity() const { return kBuffer.pEnd - kBuffer.pFirst; }
    const wchar_t* c_str() const { return capacity() > 0 ? kBuffer.pFirst : aStorage; }
    uint64_t size() const { return uiSize; }
    void Append(const FixedWString_1426287e0& arText);
};

void detail_FixedString_Append_2(FixedWString_1426287e0* apString, const wchar_t* apText, size_t auiLength);

inline void FixedWString_1426287e0::Append(const FixedWString_1426287e0& arText)
{
    detail_FixedString_Append_2(this, arText.c_str(), arText.size());
}

void AppendKV_1426995c0(Container_1426995c0* apHeaders, const void* apKey, const void* apValue);
const SessionString& bnet_User_GetCdpAccessToken(const void* apSession);

// Names guessed from the url built from the two ids ("/cdp-user/projects/<project>/branches/<branch>").
struct CdpBranchIds {
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    IdString kProjectId;   // +0x30
    IdString kBranchId;    // +0x70
};

UrlString bnet_CdpFileInfoRequest_GetEndpoint(const IdString& arProjectId, const IdString& arBranchId);

namespace bnet {
class CdpFileInfoResult;
class HttpResponseInfo;
template <class T> class UniquePtr;
template <class T, class U> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned auiMethod, const void* apContext, const void* apUrl, unsigned auiFlags,
                const CbBase_14269a500& arCallback, bool abFlag);
    virtual ~HttpRequest();
};

typedef HttpRequest<Callback<UniquePtr<CdpFileInfoResult>, HttpResponseInfo> > CdpFileInfoHttpRequest;

class CdpFileInfoRequest : public CdpFileInfoHttpRequest {
public:
    CdpFileInfoRequest(const void* apContext, const void* apSession, const CdpBranchIds& arIds,
                       unsigned auiOption, const CbBase_14269a500& arCallback);
    virtual ~CdpFileInfoRequest();
};
}

void bnet_CdpUtil_AddCommonHeaders(bnet::CdpFileInfoRequest* apRequest, const void* apContext, unsigned auiOption);
void bnet_BaseHttpRequest_AddServiceToken(bnet::CdpFileInfoRequest* apRequest, unsigned auiValue);

namespace bnet {
// src: RTTI CdpFileInfoRequest@bnet
CdpFileInfoRequest::CdpFileInfoRequest(const void* apContext, const void* apSession, const CdpBranchIds& arIds,
                                       unsigned auiOption, const CbBase_14269a500& arCallback)
    : CdpFileInfoHttpRequest(5, apContext, bnet_CdpFileInfoRequest_GetEndpoint(arIds.kProjectId, arIds.kBranchId).c_str(), 0,
                             arCallback, false)
{
    bnet_CdpUtil_AddCommonHeaders(this, apContext, auiOption);
    bnet_BaseHttpRequest_AddServiceToken(this, 5);
    FixedWString_1426287e0 kValue("Token ");
    kValue.Append(FixedWString_1426287e0(bnet_User_GetCdpAccessToken(apSession).c_str()));
    AppendKV_1426995c0(reinterpret_cast<Container_1426995c0*>(this), DAT_1430670d8, &kValue);
}
}
}   // namespace f4m_14269a770

// @f4 0x14269af70
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14269af80 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_3(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14269af80 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14269af80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14269af80 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14269af80() : ptr(0), len(0) {}
    ~NetStringBase_14269af80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14269af80 : NetStringBase_14269af80 {
    wchar_t buf[48];

    NetString48_14269af80(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_3(this, s, l);
    }
    ~NetString48_14269af80() {}
};

NetString2000_14269af80 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14269af80& name, const NetString2000_14269af80& val);

struct HttpRequest_14269af80 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14269af80::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14269af80(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14269af80

// @f4 0x14269b050
// ?ApplyResponse@CdpFileInfoRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14269b060 {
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

    // Unescapes into a string.
    void bnet_JsonSubString_CopyTo(_impl::HeapString<0x80>* apText) const;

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
class UniquePtrTemp_FUN_1426997d0 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_FUN_1426997d0(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

// The depot's file list: a fixed vector (its element type is not needed here).
struct Unknown14269b060FileList {
    void* pFirst;                       // 00
    void* pLast;                        // 08
    void* pEnd;                         // 10
    size_t uiSize;                      // 18
    uint64_t auiFixed[0x230 / 8];       // 20 inline elements
};

// A depot's file information: where it is stored and its files.  src: f4decomp_symbols.json (ParseFileList),
// layout from its constructor
struct FileInfo {
    int iUnk00;                                     // 000
    int iUnk04;                                     // 004
    uint64_t uiUnk08;                               // 008
    bnet::_impl::HeapString<0x60> kUnk10;           // 010
    bnet::_impl::HeapString<0x80> kStorageUrl;      // 090
    bnet::_impl::HeapString<0x40> kUnk130;          // 130
    Unknown14269b060FileList kFiles;                // 190
};

// The file information, built by its out-of-line constructor.  src: f4decomp_symbols.json
struct Object_14269a960 : FileInfo {
    Object_14269a960() throw();
};

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 1, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown14269b060Nodes;

// A value that may be unset.
template <class T>
struct Unknown14269b060Optional {
    Unknown14269b060Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown14269b060Callback {
    char acHeader[0x10];
    Unknown14269b060Optional<bnet::UniquePtr<Object_14269a960> > kData;     // 10
    uint64_t uiResult;                                                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14269bca0::OnHttpError)
struct HttpResp_14269bca0 {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.  src: f4decomp_symbols.json
uint64_t HttpStatusToResult(int aiStatus, int aiError, int aiUnused);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown14269b060Callback** appCallback);

// "depot_list", "storage_url" and their "not found" messages.
extern const char DAT_14306b660[];
extern const char DAT_14306b670[];
extern const char DAT_14306b690[];
extern const char DAT_14306b6a0[];

// Parses a depot's file list; reports what is missing through its error hook.  src: f4decomp_symbols.json
class FileListParser {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);
};

// Parses the file list element into the file information.  src: f4decomp_symbols.json
uint64_t ParseFileList(FileListParser* apParser, const bnet::ElementNode* apNode, FileInfo* apInfo);

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14269bca0::OnHttpError)
class ReqHandler_14269bca0 : public FileListParser {
public:

    void OnHttpError(HttpResp_14269bca0* apResp);

    // Handles the depot reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_CdpFileInfoRequest_ApplyResponse(HttpResp_14269bca0* apResp);

    char acData[0x22640];
    Unknown14269b060Callback* m_pCallback;      // 22648
};

// Handles the depot reply: reports HTTP errors, reads the storage url and the one depot's file list into new file
// information and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_14269bca0::bnet_CdpFileInfoRequest_ApplyResponse(HttpResp_14269bca0* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = HttpStatusToResult(iStatus, apResp->bnet_HttpResponse_GetCode(), 0);
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    Unknown14269b060Nodes kNodes;
    if (apResp->bnet_HttpResponse_GetData()->GetElementNodeArray(DAT_14306b660, kNodes) != bnet::ElementNode::kOK) {
        SetError(DAT_14306b670);
        return MakeResult(0x0002000000000005ull);
    }
    if (kNodes.size() != 1) {
        return MakeResult(0x0017000000000004ull);
    }
    bnet::UniquePtrTemp_FUN_1426997d0<Object_14269a960> spInfo(new (impl_Memory_s_allocator(sizeof(Object_14269a960))) Object_14269a960);
    bnet::StringRef kStorageUrl;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetString(DAT_14306b690, &kStorageUrl) != bnet::ElementNode::kOK) {
        SetError(DAT_14306b6a0);
        return MakeResult(0x0002000000000005ull);
    }
    Object_14269a960* pInfo = spInfo.m_pObject;
    kStorageUrl.bnet_JsonSubString_CopyTo(&pInfo->kStorageUrl);
    uint64_t uiError = ParseFileList(this, *kNodes.begin(), pInfo);
    if (uiError != 0) {
        return MakeResult(uiError);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Object_14269a960>&&>(spInfo);
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_14269b060

// @f4 0x14269b680
// ?ExtractFileInfoFromDepotNode@CdpFileInfoRequest@bnet@@AEAA?AW4BNetError@2@AEBVElementNode@2@AEAVCdpFileInfoResult@2@@Z
namespace f4m_14269b690 {
extern void* (__cdecl* impl_Memory_s_allocator)(uint64_t);
extern void (__cdecl* DAT_1465a34c0)(void*);

void std_Uninit_move(const void* apFirst, const void* apLast, void* apDest);

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*); }

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    DAT_1465a34c0(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)impl_Memory_s_allocator(auiCount * sizeof(T));
                std_Uninit_move(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    DAT_1465a34c0(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

// File fields and diagnostic method named from their JSON strings.
struct FileInfo {
    uint32_t fileId;
    uint32_t propertiesId;
};

class FileListParser {
public:
    // Names of the preceding virtual methods are unknown.
    virtual void UnknownVirtual00() = 0;
    virtual void UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void ReportError(const char*) = 0;
};

bnet::ElementNode::ErrorCode bnet_ElementNode_GetInteger(const bnet::ElementNode*, const char*, uint32_t*);
uint64_t bnet_CdpFileInfoRequest_ExtractFileInfoFromFileNode(FileListParser*, const bnet::ElementNode*, FileInfo*);

// src: reasoned from "file_list" and "properties_id"
uint64_t ParseFileList(FileListParser* parser, const bnet::ElementNode* json, FileInfo* file)
{
    bnet::ElementNodeVector nodes;
    if (json->GetElementNodeArray("file_list", nodes) != bnet::ElementNode::kOk) {
        parser->ReportError("\"file_list\" not found in Json");
        return 0x2000000000005ULL;
    }
    if (bnet_ElementNode_GetInteger(json, "properties_id", &file->propertiesId) != bnet::ElementNode::kOk) {
        parser->ReportError("\"properties_id\" not found in Json");
        return 0x2000000000005ULL;
    }
    if (nodes.uiSize != 1)
        return 0x17000000000004ULL;
    return bnet_CdpFileInfoRequest_ExtractFileInfoFromFileNode(parser, *nodes.begin(), file);
}
}   // namespace f4m_14269b690

// @f4 0x14269b780
// ?ExtractFileInfoFromFileNode@CdpFileInfoRequest@bnet@@AEAA?AW4BNetError@2@AEBVElementNode@2@AEAVCdpFileInfoResult@2@@Z
namespace f4m_14269b790 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

// Inline element storage: raw bytes, or a plain array for pointers.
template <class T, int N>
struct FixedStorage {
    __declspec(align(8)) char acBytes[N * sizeof(T)];
    T* Get() { return reinterpret_cast<T*>(acBytes); }
    const T* Get() const { return reinterpret_cast<const T*>(acBytes); }
};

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

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void impl_FixedVector_resize(size_t auiCount);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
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
    T** Fixed() { return reinterpret_cast<T**>(m_acFixed); }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }
    T* const& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = static_cast<T**>(impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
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

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void detail_FixedString_Append_4(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        detail_FixedString_Append_4(apText, impl_StringUtil_CodePointLength(apText));
        return *this;
    }

    // char_traits length.
    static size_t impl_StringUtil_CodePointLength(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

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
    ErrorCode bnet_ElementNode_GetString(const char* apName, struct StringRef* apValue) const;
    // Reads the named unsigned 64-bit child.
    ErrorCode bnet_ElementNode_GetUnsignedLongLong(const char* apName, uint64_t* apValue) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};



// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into the file name.
    void bnet_JsonSubString_CopyTo_2(_impl::TextBuffer<0x110>* apName) const;
    // Copies into the hash text.
    void bnet_JsonSubString_CopyTo_3(_impl::TextBuffer<0x50>* apHash) const;

    const char* pText;
    size_t uiLength;
};

}  // namespace bnet

// One chunk of a file.
struct FileChunk {
    char acData[0x70];
};

// A file in a depot.  src: f4decomp_symbols.json (ParseFileList), layout from the code
struct FileInfo {
    int iFileId;                                // 000
    uint64_t uiFileSize;                        // 008
    bnet::_impl::TextBuffer<0x110> kName;       // 010
    bnet::_impl::TextBuffer<0x50> kSha;         // 130
    bnet::_impl::FixedVector<FileChunk, 1, 1, bnet::_impl::StdAllocator<FileChunk> > kChunks;    // 190
};

// Parses the file list of a depot; reports what is missing through its error hook.  src: f4decomp_symbols.json
class FileListParser {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void SetError(const char* apMessage);
};

typedef bnet::_impl::FixedVector<FileChunk, 1, 1, bnet::_impl::StdAllocator<FileChunk> > FileChunkArray;
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 32, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;

// Parses one chunk element.
uint64_t bnet_CdpFileInfoRequest_ExtractChunkInfoFromChunkNode(FileListParser* apParser, const bnet::ElementNode* apNode, FileChunk* apChunk);

// "file_id".
extern const char DAT_14306b760[];
// file_id message.
extern const char DAT_14306b768[];
// "name".
extern const char DAT_142d1edac[];
// name message.
extern const char DAT_143053330[];
// "sha".
extern const char DAT_14306b784[];
// sha message.
extern const char DAT_14306b788[];
// "file_size".
extern const char DAT_14306b7a0[];
// file_size message.
extern const char DAT_14306b7b0[];
// "chunk_count".
extern const char DAT_14306b7d0[];
// chunk_count message.
extern const char DAT_14306b7e0[];
// negative chunk_count message.
extern const char DAT_14306b800[];
// "chunk_list".
extern const char DAT_14306b828[];
// chunk_list message.
extern const char DAT_14306b838[];

// Parses one file element: id, name, hash, size and its chunk list.
// src: reasoned from the code (bnet SDK depot file parser)
uint64_t bnet_CdpFileInfoRequest_ExtractFileInfoFromFileNode(FileListParser* apParser, const bnet::ElementNode* apNode, FileInfo* apInfo)
{
    if (apNode->bnet_ElementNode_GetInteger(DAT_14306b760, &apInfo->iFileId) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b768);
        return 0x0002000000000005ull;
    }
    bnet::StringRef kName;
    if (apNode->bnet_ElementNode_GetString(DAT_142d1edac, &kName) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_143053330);
        return 0x0002000000000005ull;
    }
    kName.bnet_JsonSubString_CopyTo_2(&apInfo->kName);
    bnet::StringRef kSha;
    if (apNode->bnet_ElementNode_GetString(DAT_14306b784, &kSha) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b788);
        return 0x0002000000000005ull;
    }
    kSha.bnet_JsonSubString_CopyTo_3(&apInfo->kSha);
    uint64_t uiFileSize = 0;
    if (apNode->bnet_ElementNode_GetUnsignedLongLong(DAT_14306b7a0, &uiFileSize) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b7b0);
        return 0x0002000000000005ull;
    }
    apInfo->uiFileSize = uiFileSize;
    int iChunkCount = 0;
    if (apNode->bnet_ElementNode_GetInteger(DAT_14306b7d0, &iChunkCount) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b7e0);
        return 0x0002000000000005ull;
    }
    if (iChunkCount < 0) {
        apParser->SetError(DAT_14306b800);
        return 0x0002000000000006ull;
    }
    const size_t uiChunkCount = iChunkCount;
    FileChunkArray& rChunks = apInfo->kChunks;
    rChunks.impl_FixedVector_resize(uiChunkCount);
    ElementNodeArray kNodes;
    if (apNode->GetElementNodeArray(DAT_14306b828, kNodes) != bnet::ElementNode::kOK) {
        apParser->SetError(DAT_14306b838);
        return 0x0002000000000005ull;
    }
    if (kNodes.size() != uiChunkCount) {
        return 0x0002000000000006ull;
    }
    for (size_t i = 0; i < uiChunkCount; ++i) {
        uint64_t uiError = bnet_CdpFileInfoRequest_ExtractChunkInfoFromChunkNode(apParser, kNodes[i], &rChunks[i]);
        if (uiError != 0) {
            return uiError;
        }
    }
    return 0;
}
}   // namespace f4m_14269b790
