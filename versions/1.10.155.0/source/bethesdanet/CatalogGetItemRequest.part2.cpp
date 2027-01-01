#include "f4_common.h"


// @f4 0x14268b630
// ??0GetItemRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@PEBD1AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_14268b640 {
struct CbBase_142625850;

extern void (*DAT_1465a34c0)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    template <class T>
    class UniquePtr;

    namespace CCS
    {
        namespace Catalog
        {
            class Item;
        }
    }

    // A value that may be absent.
    template <class T>
    class Optional
    {
    public:
        Optional() : m_hasData(false) {}

    private:
        T m_data;
        bool m_hasData;
    };

    // The heap block a path string moves to once its text outgrows the local buffer.
    struct HeapCharVector
    {
        ~HeapCharVector()
        {
            if (pFirst)
            {
                DAT_1465a34c0(pFirst);
                pFirst = 0;
                pLast = 0;
                pEnd = 0;
            }
        }

        size_t Capacity() const { return static_cast<size_t>(pEnd - pFirst); }

        char* pFirst;
        char* pLast;
        char* pEnd;
    };

    // A string that keeps short text in its own buffer and moves to the heap when it grows.
    class PathString
    {
    public:
        const char* CStr() const { return m_heap.Capacity() != 0 ? m_heap.pFirst : m_local; }

    private:
        HeapCharVector m_heap;
        size_t m_length;
        char m_local[0xfb0];
    };

    struct CatalogAddress;

    // Builds the address of one catalog item. The roles of the three arguments are inferred from how they are
    // passed: a reference handed through, a 64-bit value by reference and a two-byte optional left empty.
    PathString FUN_14268ab70(const CatalogAddress& arCatalog, const uint64_t& aruiItemId, const Optional<bool>& arIncludeDetails);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase_142625850& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddVCCSLanguage();

        uint8_t m_requestState[0x22660];
    };

    namespace VCCS
    {
        namespace Catalog
        {
            class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
            {
            public:
                GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog, uint64_t auiItemId,
                               const CbBase_142625850& arCallback);
                virtual ~GetItemRequest();
            };
        }
    }
}

// src: RTTI (bnet::VCCS::Catalog::GetItemRequest vtable)
// Builds the request for one catalog item: the item's address is formatted into a temporary path string.
bnet::VCCS::Catalog::GetItemRequest::GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog,
                                                    uint64_t auiItemId, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(
          10, apUrl, FUN_14268ab70(arCatalog, auiItemId, Optional<bool>()).CStr(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddVCCSLanguage();
}
}   // namespace f4m_14268b640

// @f4 0x14268b720
// ??0GetItemRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@PEBD1UIncludeFulfillmentsT@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_14268b730 {
struct CbBase_142625850;

extern void (*DAT_1465a34c0)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    template <class T>
    class UniquePtr;

    namespace CCS
    {
        namespace Catalog
        {
            class Item;
        }
    }

    // A value that may be absent.
    template <class T>
    class Optional
    {
    public:
        explicit Optional(const T& value) : m_hasData(true) { m_data = value; }

    private:
        T m_data;
        bool m_hasData;
    };

    // The heap block a path string moves to once its text outgrows the local buffer.
    struct HeapCharVector
    {
        ~HeapCharVector()
        {
            if (pFirst)
            {
                DAT_1465a34c0(pFirst);
                pFirst = 0;
                pLast = 0;
                pEnd = 0;
            }
        }

        size_t Capacity() const { return static_cast<size_t>(pEnd - pFirst); }

        char* pFirst;
        char* pLast;
        char* pEnd;
    };

    // A string that keeps short text in its own buffer and moves to the heap when it grows.
    class PathString
    {
    public:
        const char* CStr() const { return m_heap.Capacity() != 0 ? m_heap.pFirst : m_local; }

    private:
        HeapCharVector m_heap;
        size_t m_length;
        char m_local[0xfb0];
    };

    struct CatalogAddress;

    // Builds the address of one catalog item. The roles of the three arguments are inferred from how they are
    // passed: a reference handed through, a 64-bit value by reference and an optional inclusion flag.
    PathString FUN_14268ab70(const CatalogAddress& arCatalog, const uint64_t& aruiItemId, const Optional<bool>& arIncludeDetails);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase_142625850& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddVCCSLanguage();


    };

    namespace VCCS
    {
        namespace Catalog
        {
            class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
            {
            public:
                GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog, uint64_t auiItemId, bool includeDetails,
                               const CbBase_142625850& arCallback);
                virtual ~GetItemRequest();
            };
        }
    }
}

// src: RTTI (bnet::VCCS::Catalog::GetItemRequest vtable)
// Builds the request for one catalog item: the item's address is formatted into a temporary path string.
bnet::VCCS::Catalog::GetItemRequest::GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog,
                                                    uint64_t auiItemId, bool includeDetails, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(
          10, apUrl, FUN_14268ab70(arCatalog, auiItemId, Optional<bool>(includeDetails)).CStr(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddVCCSLanguage();
}
}   // namespace f4m_14268b730

// @f4 0x14268b820
// ??0GetItemRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@PEBDW4CatalogId@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_14268b830 {
struct CbBase_142625850;
extern void (*DAT_1465a34c0)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
};

CatalogUrl FUN_14268ac30(const char* externalId, const unsigned& catalogId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, const char* externalId, unsigned catalogId,
                   const CbBase_142625850& callback);
    virtual ~GetItemRequest();
};

void bnet_BaseHttpRequest_AddBNETKey(GetItemRequest*);
void bnet_BaseHttpRequest_AddFingerprint(GetItemRequest*);
void bnet_BaseHttpRequest_AddVCCSLanguage(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, const char* externalId, unsigned catalogId,
                               const CbBase_142625850& callback)
    : ItemHttpRequest(10, context, FUN_14268ac30(externalId, catalogId, OptionalFulfillments()).text(),
                      0, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
} }
}
}   // namespace f4m_14268b830

// @f4 0x14268b910
// ??0GetItemRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@PEBDW4CatalogId@123@UIncludeFulfillmentsT@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_14268b920 {
struct CbBase_142625850;
extern void (*DAT_1465a34c0)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
    explicit OptionalFulfillments(bool include) {
        present = true;
        value = include;
    }
};

CatalogUrl FUN_14268ac30(const char* externalId, const unsigned& catalogId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, const char* externalId, unsigned catalogId, bool includeFulfillments,
                   const CbBase_142625850& callback);
    virtual ~GetItemRequest();
};

void bnet_BaseHttpRequest_AddBNETKey(GetItemRequest*);
void bnet_BaseHttpRequest_AddFingerprint(GetItemRequest*);
void bnet_BaseHttpRequest_AddVCCSLanguage(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, const char* externalId, unsigned catalogId, bool includeFulfillments,
                               const CbBase_142625850& callback)
    : ItemHttpRequest(10, context, FUN_14268ac30(externalId, catalogId, OptionalFulfillments(includeFulfillments)).text(),
                      0, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
} }
}
}   // namespace f4m_14268b920

// @f4 0x14268ba10
// ??0GetItemRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@W4ItemId@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_14268ba20 {
struct CbBase_142625850;
extern void (*DAT_1465a34c0)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
};

CatalogUrl FUN_14268c810(unsigned itemId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, unsigned itemId,
                   const CbBase_142625850& callback);
    virtual ~GetItemRequest();
};

void bnet_BaseHttpRequest_AddBNETKey(GetItemRequest*);
void bnet_BaseHttpRequest_AddFingerprint(GetItemRequest*);
void bnet_BaseHttpRequest_AddVCCSLanguage(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, unsigned itemId,
                               const CbBase_142625850& callback)
    : ItemHttpRequest(10, context, FUN_14268c810(itemId, OptionalFulfillments()).text(),
                      0, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
} }
}
}   // namespace f4m_14268ba20

// @f4 0x14268baf0
// ??0GetItemRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@W4ItemId@123@UIncludeFulfillmentsT@123@AEBV?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_14268bb00 {
struct CbBase_142625850;
struct RequestOptions;

extern void (*DAT_1465a34c0)(void*);

namespace bnet {

class HttpResponseInfo;

template <class RESULT, class INFO>
class Callback;

// A request path built on the stack with an inline buffer; frees its heap block when it has one.
class Request
{
public:
    ~Request()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pCapacity = 0;
            pEnd = 0;
        }
    }
    const char* c_str() const { return pEnd == pBegin ? InlineData : pBegin; }

    char* pBegin;            // 0x00
    char* pCapacity;         // 0x08
    char* pEnd;              // 0x10
    void* pAllocator;        // 0x18
    char InlineData[0xfb0];  // 0x20
};

// what FUN_14268c810 is given besides the item count (only what this function needs)
struct ItemRequestFlags
{
    ItemRequestFlags(bool abFlag, bool abEnabled) { bEnabled = abEnabled; bFlag = abFlag; }

    bool bFlag;       // 0x00
    bool bEnabled;    // 0x01
};

Request FUN_14268c810(unsigned int auiCount, const ItemRequestFlags& arFlags);

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template <class CALLBACK>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase_142625850& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char Data[0x48];
};

template <class T>
class UniquePtr;

namespace CCS {
namespace Catalog {
class Item;
}
}

namespace VCCS {
namespace Catalog {

class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
{
public:
    GetItemRequest(const void* apContext, unsigned int auiCount, bool abFlag, const CbBase_142625850& arCallback);

    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddVCCSLanguage();
};

// src: RTTI 0x14268bb00 (vftable ??_7GetItemRequest@Catalog@VCCS@bnet@@6B@; base ctor from its decorated name)
GetItemRequest::GetItemRequest(const void* apContext, unsigned int auiCount, bool abFlag, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(10, apContext, FUN_14268c810(auiCount, ItemRequestFlags(abFlag, true)).c_str(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddVCCSLanguage();
}

}
}

}
}   // namespace f4m_14268bb00

// @f4 0x14268c3e0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14268c3f0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14268c3f0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14268c3f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14268c3f0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14268c3f0() : ptr(0), len(0) {}
    ~NetStringBase_14268c3f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14268c3f0 : NetStringBase_14268c3f0 {
    wchar_t buf[48];

    NetString48_14268c3f0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_14268c3f0() {}
};

NetString2000_14268c3f0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14268c3f0& name, const NetString2000_14268c3f0& val);

struct HttpRequest_14268c3f0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14268c3f0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14268c3f0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14268c3f0

// @f4 0x14268c4d0
// ?AppendCatalogId@?A0x7b8d7a43@Catalog@VCCS@bnet@@YAXAEAVUrl@4@W4CatalogId@234@@Z
namespace f4m_14268c4e0 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& detail_FixedString_format(const char*, ...);
};
class DynFixedString_142684670;
void bnet_Url_AppendQuery(DynFixedString_142684670*, const char*, const char*);
// src: the catalog_id query key and numeric formatter in the target.
void FUN_14268c4d0(DynFixedString_142684670* path, int id)
{
    bnet_Url_AppendQuery(path, "catalog_id", CatalogNumber().detail_FixedString_format(DAT_142c4c18c, id).Data());
}
}   // namespace f4m_14268c4e0

// @f4 0x14268c580
// ?AppendItemId@?A0x7b8d7a43@Catalog@VCCS@bnet@@YAXAEAVUrl@4@W4ItemId@234@@Z
namespace f4m_14268c590 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_142c4c18c[];

struct CatalogNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    CatalogNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~CatalogNumber() {
        if (first) DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    CatalogNumber& detail_FixedString_format(const char*, ...);
};
class DynFixedString_142684670;
void bnet_Url_AppendQuery(DynFixedString_142684670*, const char*, const char*);
// src: the catalog_item_id query key and numeric formatter in the target.
void FUN_14268c580(DynFixedString_142684670* path, int id)
{
    bnet_Url_AppendQuery(path, "catalog_item_id", CatalogNumber().detail_FixedString_format(DAT_142c4c18c, id).Data());
}
}   // namespace f4m_14268c590

// @f4 0x14268c620
// ?ApplyResponse@GetItemRequest@Catalog@VCCS@bnet@@MEAA?AV?$UniquePtr@VBaseCallback@bnet@@@4@$$QEAVHttpResponse@4@@Z
namespace f4m_14268c630 {
struct BNetResponseData_14268c630;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14268c630;


struct BNetPayload_14268c630 {
    uint8_t raw[0x4bd8];
};

struct BNetScopedData_14268c630 {
    BNetPayload_14268c630* ptr;
    void (*deleter)(void*);

    BNetScopedData_14268c630(BNetPayload_14268c630* p);
    ~BNetScopedData_14268c630() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14268c630 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14268c630 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14268c630 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14268c630 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14268c630 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14268c630* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14268c630(BNetHttpResponse_14268c630* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_14268c630* self, BNetHttpResponse_14268c630* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_14268c630* resp);
uint64_t bnet_StatusCodeToVCCSError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_14268c630* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_14268c630* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_14268c630* self, void* ptr) throw(...);
void Catalog_Converter_ConvertItem(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_14268c630* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14268c630** src) throw(...);
void* Catalog_Item_ctor(void* mem);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_14268c630**)&other);
}


inline BNetScopedData_14268c630::BNetScopedData_14268c630(BNetPayload_14268c630* p) {
    impl_UniquePtrFactory_Create(this, p);
}





static inline BNetPayload_14268c630* AllocPayload_14268c630() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_14268c630));
    if (mem) {
        mem = Catalog_Item_ctor(mem);
    }
    return static_cast<BNetPayload_14268c630*>(mem);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14268c630::HandleResponse_14268c630(BNetHttpResponse_14268c630* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToVCCSError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_14268c630 holder(AllocPayload_14268c630());
    uint64_t parseErr;
    BNetErrorBuf_14268c630 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14268c630* payload = holder.ptr;
    Catalog_Converter_ConvertItem(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData_14268c630* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14268c630* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result->statusCode = errCode;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14268c630

// @f4 0x14268cbe0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14268cbf0 {
struct FixedStr_14268cbf0;
extern "C" void detail_FixedString_Append_2(FixedStr_14268cbf0* dst, const char* src, size_t len);

struct FixedStr_14268cbf0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14268cbf0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14268cbf0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14268cbf0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14268cbf0 msg;
    FixedStr_14268cbf0 detail;
};

struct ResultObj_14268cbf0 {
    uint8_t pad[0x30];
    ErrorBlock_14268cbf0 err;
};

struct HttpResp_14268cbf0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14268cbf0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14268cbf0* result;

    void OnHttpError(HttpResp_14268cbf0* resp);
};

extern "C" RawBody_14268cbf0* bnet_HttpResponse_GetErrorMessage(HttpResp_14268cbf0* resp, RawBody_14268cbf0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14268cbf0* body, FixedStr_14268cbf0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14268cbf0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14268cbf0::OnHttpError(HttpResp_14268cbf0* resp) {
    RawBody_14268cbf0 rawBody;
    RawBody_14268cbf0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14268cbf0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14268cbf0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14268cbf0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14268cbf0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14268cbf0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14268cbf0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14268cbf0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14268cbf0
