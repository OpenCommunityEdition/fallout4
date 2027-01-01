#include "f4_common.h"
#include <new>
#include <utility>

// @f4 0x142692840
// ??$?RV?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVMessage@CMS@2@AEAW4BNetEr
namespace f4m_142692850 {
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

    __forceinline void reserve(size_t auiCount)
    {
        if (auiCount > capacity()) {
            std_vector_reserve(auiCount);
        }
    }

    // Moves to the heap (when needed) and reserves the count.
    void std_vector_reserve(size_t auiCount);
    // Appends a default element.
    void impl_FixedVector_emplace_back();
    // The last element (LastSlotAddress).
    T* impl_FixedVector_back();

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
    void detail_FixedString_Append(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        detail_FixedString_Append(apText, impl_StringUtil_CodePointLength(apText));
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

    // Finds the named child element of the given kind.
    ErrorCode bnet_ElementNode_GetNodeReference(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};



// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// One parsed element of the reply (layout opaque here: built by its parser).
struct Unknown142692850Item {
    char acData[0x448];
};

}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown142692850ErrorText;

// What a reply parser carries: the reply's name, its root, the error and its text.
struct Unknown142692850Context {
    const char* pName;
    const bnet::ElementNode* pRoot;
    bnet::BNetError* pError;
    Unknown142692850ErrorText* pErrorText;
};

// "%s: \"%s\" not found in JSON".
extern const char DAT_14306a278[];

// Formats into the error text.
void detail_FixedString_format(Unknown142692850ErrorText* apText, const char* apFormat, ...);

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > ElementNodeArray;
typedef bnet::_impl::FixedVector<bnet::Unknown142692850Item, 5, 1, bnet::_impl::StdAllocator<bnet::Unknown142692850Item> > Unknown142692850Array;
typedef bool (*Unknown142692850Parser)(const bnet::ElementNode* apNode, bnet::Unknown142692850Item* apItem,
    bnet::BNetError* apError, Unknown142692850ErrorText* apErrorText);

// Parses the named array of the reply with the given element parser; a missing array is an error unless optional.
// src: reasoned from the code (bnet SDK reply array parser)
bool ConversionUtil_ConvertArrayT_operator(const Unknown142692850Context& arContext, const char* apName, Unknown142692850Parser apParse,
    Unknown142692850Array& arItems, bool abOptional)
{
    ElementNodeArray kNodes;
    if (arContext.pRoot->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOK) {
        arItems.reserve(kNodes.size());
        for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
            arItems.impl_FixedVector_emplace_back();
            if (!apParse(*pNode, arItems.impl_FixedVector_back(), arContext.pError, arContext.pErrorText)) {
                return false;
            }
        }
    } else if (!abOptional) {
        detail_FixedString_format(arContext.pErrorText, DAT_14306a278, arContext.pName, apName);
        *arContext.pError = static_cast<bnet::BNetError>(0x0002000000000005ull);
        return false;
    }
    return true;
}
}   // namespace f4m_142692850

// @f4 0x142693c90
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VMessage@CMS@bnet@@$04$00V?$StdAllocator@VMessage@CMS@bnet@@@_impl@3@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEA
namespace f4m_142693ca0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_2(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142693ca0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142693ca0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142693ca0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142693ca0() : ptr(0), len(0) {}
    ~NetStringBase_142693ca0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142693ca0 : NetStringBase_142693ca0 {
    wchar_t buf[48];

    NetString48_142693ca0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_2(this, s, l);
    }
    ~NetString48_142693ca0() {}
};

NetString2000_142693ca0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142693ca0& name, const NetString2000_142693ca0& val);

struct HttpRequest_142693ca0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142693ca0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142693ca0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142693ca0

// @f4 0x142693d70
// ?ApplyResponse@ListMessagesRequest@CMS@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_142693d80 {
struct BNetResponseData_142693d80;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142693d80;


struct BNetPayload_142693d80 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x1568];
};

struct BNetScopedData_142693d80 {
    BNetPayload_142693d80* ptr;
    void (*deleter)(void*);

    BNetScopedData_142693d80(BNetPayload_142693d80* p);
    ~BNetScopedData_142693d80() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142693d80 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetParseCtx_142693d80 {
    const char* name;
    void* json;
    uint64_t* errCode;
    BNetErrorBuf_142693d80* errBuf;
};
struct BNetResponseData_142693d80 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142693d80 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142693d80 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142693d80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142693d80* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142693d80(BNetHttpResponse_142693d80* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_142693d80* self, BNetHttpResponse_142693d80* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_142693d80* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_142693d80* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_142693d80* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
extern uint8_t CMS_Converter_ConvertMessage;
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_142693d80* self, void* ptr) throw(...);
void ConversionUtil_ConvertArrayT_operator(BNetParseCtx_142693d80* ctx, const char* key, void* converter, void* dst, bool flag);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142693d80** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_142693d80**)&other);
}


inline BNetScopedData_142693d80::BNetScopedData_142693d80(BNetPayload_142693d80* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_142693d80* AllocPayload_142693d80() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_142693d80));
    if (mem) {
        BNetPayload_142693d80* p = static_cast<BNetPayload_142693d80*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142693d80::HandleResponse_142693d80(BNetHttpResponse_142693d80* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetScopedData_142693d80 holder(AllocPayload_142693d80());
    uint64_t parseErr = 0;
    BNetErrorBuf_142693d80 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    void* json = bnet_HttpResponse_GetData(resp);
    BNetParseCtx_142693d80 ctx;
    ctx.name = "ConvertMessageList";
    ctx.json = json;
    ctx.errCode = &parseErr;
    ctx.errBuf = &errBuf;
    BNetPayload_142693d80* payload = holder.ptr;
    ConversionUtil_ConvertArrayT_operator(&ctx, "platform.response", &CMS_Converter_ConvertMessage, payload, false);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142693d80* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142693d80* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142693d80
