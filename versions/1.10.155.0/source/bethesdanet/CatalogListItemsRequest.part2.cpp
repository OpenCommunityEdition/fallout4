#include "f4_common.h"
#include <vector>
#include <emmintrin.h>
#include <type_traits>

// @f4 0x14268d1e0
// ??$BuildUrl@AEAPEBD@?A0x0133a46a@Catalog@VCCS@bnet@@YA?AVUrl@3@AEAPEBDAEBVPageInfo@123@V?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@$00@3@@Z
namespace f4m_14268d1f0 {
// src: reasoned from the strings: builds the bnet VCCS catalog request URL
// "/catalog/v4/catalog-item/list" with include_fulfillments, catalog_external_id,
// start_row and stop_row query parameters.

extern void (*DAT_1465a34c0)(void* ptr);        // bnet heap free hook
extern "C" const char DAT_143067674[];          // "%llu"-style row format

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};

	template <unsigned N>
	class DynFixedString
	{
	public:
		DynFixedString() : m_length(0) { m_buffer[0] = 0; m_heap.clear(); }

		DynFixedString& detail_FixedString_format(const char* format, ...);   // Format

		const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }

	private:
		std::vector<char, StdAllocator<char> > m_heap;   // 00
		size_t m_length;                                  // 18
		char m_buffer[N];                                 // 20
	};

	template <class T>
	class Optional
	{
	public:
		Optional(const Optional& rhs);
		~Optional() { if (m_present) m_present = false; }

		bool IsSet() const { return m_present; }
		const T& Get() const { return m_value; }

	private:
		T m_value;
		bool m_present;
	};

	class Url
	{
	public:
		explicit Url(const char* path) { bnet_Url_ctor(path); }
		Url(const Url& rhs);
		~Url() { reinterpret_cast<DynFixedString<4000>*>(m_storage)->~DynFixedString(); }

		void bnet_Url_ctor(const char* path);                          // constructor body
		void bnet_Url_AppendQuery(const char* key, const char* value);        // AddQueryParameter

	private:
		char m_storage[0x1000];
	};

	namespace VCCS
	{
		namespace Catalog
		{
			struct PageInfo
			{
				unsigned __int64 GetLast() const
				{
					return count ? start + (count - 1) : start;
				}

				unsigned __int64 start;
				unsigned __int64 count;
			};
		}
	}
}

bnet::Url FUN_14268d1e0(const char* const& catalogExternalId, const bnet::VCCS::Catalog::PageInfo& page,
	bnet::Optional<bool> includeFulfillments)
{
	bnet::Url url("/catalog/v4/catalog-item/list");
	if (includeFulfillments.IsSet())
		url.bnet_Url_AppendQuery("include_fulfillments", includeFulfillments.Get() ? "true" : "false");
	url.bnet_Url_AppendQuery("catalog_external_id", catalogExternalId);
	if (page.count > 0)
	{
		url.bnet_Url_AppendQuery("start_row", bnet::DynFixedString<32>().detail_FixedString_format(DAT_143067674, page.start).c_str());
		url.bnet_Url_AppendQuery("stop_row", bnet::DynFixedString<32>().detail_FixedString_format(DAT_143067674, page.GetLast()).c_str());
	}
	return url;
}
}   // namespace f4m_14268d1f0

// @f4 0x14268d370
// ??$BuildUrl@AEAW4CatalogId@Catalog@VCCS@bnet@@@?A0x0133a46a@Catalog@VCCS@bnet@@YA?AVUrl@3@AEAW4CatalogId@123@AEBVPageInfo@123@V?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@$00@3@@Z
namespace f4m_14268d380 {
extern void (*DAT_1465a34c0)(void*);
extern const char DAT_143067674[];

// A row number formatted as text for a query value.
struct RowNumber {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[32];
    RowNumber() : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
    }
    ~RowNumber() {
        if (first) {
            DAT_1465a34c0(first);
        }
    }
    const char* Data() const { return limit == first ? local : first; }
    RowNumber& detail_FixedString_format(const char*, ...);
};
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum CatalogId;

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool {
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool() {
        if (present) {
            present = false;
        }
    }
};
struct PageInfo {
    size_t start;
    size_t count;
    size_t FirstRow() const { return start; }
    size_t RowCount() const { return count; }

    size_t LastRow() const {
        return RowCount() ? FirstRow() + RowCount() - 1 : FirstRow();
    }
};

template <class Id>
Url BuildUrl(Id catalogId, const PageInfo& page, OptionalBool includeFulfillments);
}
}
}

void FUN_142691280(Url* url, bnet::VCCS::Catalog::CatalogId catalogId);

// Local to its source file in the original.
// src: PDB 1.10.155 0x14268d380
template <>
Url bnet::VCCS::Catalog::BuildUrl<bnet::VCCS::Catalog::CatalogId&>(CatalogId& catalogId, const PageInfo& page, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item/list");
    if (includeFulfillments.present) {
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    }
    FUN_142691280(&url, catalogId);
    if (page.RowCount() > 0) {
        bnet_Url_AppendQuery(&url, "start_row", RowNumber().detail_FixedString_format(DAT_143067674, page.FirstRow()).Data());
        bnet_Url_AppendQuery(&url, "stop_row", RowNumber().detail_FixedString_format(DAT_143067674, page.LastRow()).Data());
    }
    return url;
}
}   // namespace f4m_14268d380

// @f4 0x14268f0d0
// ??0ListItemsRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@PEBDAEBVPageInfo@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_14268f0e0 {
namespace bnet
{
class HttpResponseInfo;
template <class Result, class ResponseInfo>
class Callback;

namespace CCS
{
namespace Catalog
{
class ListItemsResult;
}
}

namespace VCCS
{
namespace Catalog
{
// src: reasoned name for the two pagination values saved with the request.
struct PageInfo
{
    size_t start;
    size_t count;
};

// src: reasoned name for a request option whose value is absent by default.
struct IncludeFulfillments
{
    bool value;
    bool hasValue;

    IncludeFulfillments() : hasValue(false) {}
};

// src: reasoned name for the serialized body with inline and heap storage.
struct RequestBody
{
    union
    {
        __m128i heapBounds;
        struct
        {
            char* begin;
            char* end;
        } heap;
    };
    char* capacity;
    size_t inlineLength;
    char inlineData[0xfb0];

    ~RequestBody();

    const char* GetData() const
    {
        const char* data = heap.begin;
        return capacity == data ? inlineData : data;
    }
};

extern void (*DAT_1465a34c0)(void*);
typedef const void* Filter;
RequestBody FUN_14268d1e0(const Filter& filter, const PageInfo& page,
                           const IncludeFulfillments& includeFulfillments);

inline RequestBody::~RequestBody()
{
    if (heap.begin) {
        DAT_1465a34c0(heap.begin);
        heapBounds = _mm_setzero_si128();
        capacity = nullptr;
    }
}
}
}
}

struct CbBase_142625850; // src: symbol for the HTTP request constructor.

namespace bnet
{
template <class ResponseCallback>
class HttpRequest
{
public:
    HttpRequest(unsigned int operation, const void* config, const void* body,
                unsigned int flags, const CbBase_142625850& callback, bool queued);
    virtual ~HttpRequest();

private:
    // The HTTP request constructor and destructor manage the base's private state.
    typename std::aligned_storage<0x22660, __alignof(void*)>::type requestState;
};

namespace VCCS
{
namespace Catalog
{
typedef HttpRequest<Callback<CCS::Catalog::ListItemsResult, HttpResponseInfo> > ListItemsHttpRequest;

// src: RTTI
class ListItemsRequest : public ListItemsHttpRequest
{
public:
    ListItemsRequest(const void* config, Filter filter, const PageInfo& page,
                     const CbBase_142625850& callback);
    virtual ~ListItemsRequest();

private:
    PageInfo page;
};

void bnet_BaseHttpRequest_AddBNETKey(ListItemsRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(ListItemsRequest* request);
void bnet_BaseHttpRequest_AddVCCSLanguage(ListItemsRequest* request);

// src: RTTI
ListItemsRequest::ListItemsRequest(const void* config, Filter filter, const PageInfo& page,
                                   const CbBase_142625850& callback)
    : ListItemsHttpRequest(10, config, FUN_14268d1e0(filter, page, IncludeFulfillments()).GetData(),
                           0, callback, false),
      page(page)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
}
}
}
}   // namespace f4m_14268f0e0

// @f4 0x14268f1e0
// ??0ListItemsRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@PEBDAEBVPageInfo@123@UIncludeFulfillmentsT@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_14268f1f0 {
extern void (*DAT_1465a34c0)(void*);
extern unsigned char DAT_143069db8[];

struct GlobalInfo;
struct PageInfo;
struct Callback;

struct RequestBuildBuffer
{
    void* f0;
    void* f8;
    void* f10;
    uint64_t rest[503];

    ~RequestBuildBuffer()
    {
        if (f0 != 0)
        {
            DAT_1465a34c0(f0);
            f0 = 0;
            f8 = 0;
            f10 = 0;
        }
    }
};

struct Flags
{
    uint8_t a;
    uint8_t b;
    Flags(uint8_t x)
    {
        b = 1;
        a = x;
    }
};

RequestBuildBuffer FUN_14268d1e0(const void*, const void*, const void*);
void bnet_HttpRequest_ctor(void*, int, const void*, const void*, int, const void*, bool);
void bnet_BaseHttpRequest_AddBNETKey(void*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddVCCSLanguage(void*);

static inline const char* GetItems(const RequestBuildBuffer& buf)
{
    const char* items = (const char*)buf.f0;
    if ((const char*)buf.f10 == items)
    {
        items = (const char*)&buf.rest[1];
    }
    return items;
}

struct HttpRequest
{
    HttpRequest(int a, const GlobalInfo& globalInfo, const char* items, int b, const Callback& callback, bool c)
    {
        bnet_HttpRequest_ctor(this, a, &globalInfo, items, b, &callback, c);
    }
    ~HttpRequest();
};

struct Catalog_ListItemsRequest_ctor : public HttpRequest
{
    Catalog_ListItemsRequest_ctor(const GlobalInfo& globalInfo, const char* url,
                  const PageInfo& pageInfo, uint8_t includeFulfillments,
                  const Callback& callback);
};

Catalog_ListItemsRequest_ctor::Catalog_ListItemsRequest_ctor(
    const GlobalInfo& globalInfo, const char* url, const PageInfo& pageInfo,
    uint8_t includeFulfillments, const Callback& callback)
    : HttpRequest(10, globalInfo,
                  GetItems(FUN_14268d1e0(&url, &pageInfo, &Flags(includeFulfillments))),
                  0, callback, false)
{
    ((void**)this)[0] = (void*)&DAT_143069db8;
    *(uint64_t*)((uint8_t*)this + 0x22668) = *(const uint64_t*)&pageInfo;
    *(uint64_t*)((uint8_t*)this + 0x22670) = *((const uint64_t*)&pageInfo + 1);
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
}   // namespace f4m_14268f1f0

// @f4 0x14268f300
// ??0ListItemsRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@W4CatalogId@123@AEBVPageInfo@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_14268f310 {
extern void (*DAT_1465a34c0)(void*);
extern unsigned char DAT_143069db8[];

struct GlobalInfo;
struct PageInfo;
struct Callback;

struct RequestBuildBuffer
{
    void* f0;
    void* f8;
    void* f10;
    uint64_t rest[503];

    ~RequestBuildBuffer()
    {
        if (f0 != 0)
        {
            DAT_1465a34c0(f0);
            f0 = 0;
            f8 = 0;
            f10 = 0;
        }
    }
};

struct Flags
{
    uint8_t a;
    uint8_t b;
    Flags()
    {
        b = 0;
    }
};

RequestBuildBuffer FUN_14268d370(const uint32_t*, const void*, const void*);
void bnet_HttpRequest_ctor(void*, int, const void*, const void*, int, const void*, bool);
void bnet_BaseHttpRequest_AddBNETKey(void*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddVCCSLanguage(void*);

static inline const char* GetItems(const RequestBuildBuffer& buf)
{
    const char* items = (const char*)buf.f0;
    if ((const char*)buf.f10 == items)
    {
        items = (const char*)&buf.rest[1];
    }
    return items;
}

struct HttpRequest
{
    HttpRequest(int a, const GlobalInfo& globalInfo, const char* items, int b, const Callback& callback, bool c)
    {
        bnet_HttpRequest_ctor(this, a, &globalInfo, items, b, &callback, c);
    }
    ~HttpRequest();
};

struct Catalog_ListItemsRequest_ctor_2 : public HttpRequest
{
    Catalog_ListItemsRequest_ctor_2(const GlobalInfo& globalInfo, uint32_t catalogId,
                  const PageInfo& pageInfo, const Callback& callback);
};

Catalog_ListItemsRequest_ctor_2::Catalog_ListItemsRequest_ctor_2(
    const GlobalInfo& globalInfo, uint32_t catalogId,
    const PageInfo& pageInfo, const Callback& callback)
    : HttpRequest(10, globalInfo,
                  GetItems(FUN_14268d370(&catalogId, &pageInfo, &Flags())),
                  0, callback, false)
{
    ((void**)this)[0] = (void*)&DAT_143069db8;
    *(uint64_t*)((uint8_t*)this + 0x22668) = *(const uint64_t*)&pageInfo;
    *(uint64_t*)((uint8_t*)this + 0x22670) = *((const uint64_t*)&pageInfo + 1);
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
}   // namespace f4m_14268f310

// @f4 0x14268f410
// ??0ListItemsRequest@Catalog@VCCS@bnet@@QEAA@AEBVGlobalInfo@3@W4CatalogId@123@AEBVPageInfo@123@UIncludeFulfillmentsT@123@AEBV?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@3@@Z
namespace f4m_14268f420 {
// src: RTTI (??_7ListItemsRequest@Catalog@VCCS@bnet@@6B@)

typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct Items {
    void* data;
    size_t count;
};

struct Options {
    bool includeFulfillments;
    bool addQuery;
    Options(bool a, bool b) { addQuery = b; includeFulfillments = a; }
};

struct Builder {
    void* data;
    void* end;
    void* capacity;
    void* extra;
    char inlineBuf[16];
    char rest[0xfa0];

    const char* c_str() const {
        const char* result = static_cast<const char*>(data);
        if (capacity == result)
            return inlineBuf;
        return result;
    }

    ~Builder() {
        if (data) {
            DAT_1465a34c0(data);
            data = nullptr;
            end = nullptr;
            capacity = nullptr;
        }
    }
};

extern Builder FUN_14268d370(const int& limit, const Items& items, const Options& options);
extern void bnet_HttpRequest_ctor(void* self, int requestType, void* callback, const char* url,
                          int stack0, void* stack1, unsigned char stack2);
extern void bnet_BaseHttpRequest_AddBNETKey(void* self);
extern void bnet_BaseHttpRequest_AddFingerprint(void* self);
extern void bnet_BaseHttpRequest_AddVCCSLanguage(void* self);

extern void* DAT_143069db8;

namespace bnet {
namespace VCCS {
namespace Catalog {

class RequestBase {
public:
    void* vftable;
    RequestBase(int requestType, void* callback, const char* url, int stack0, void* stack1, unsigned char stack2) {
        bnet_HttpRequest_ctor(this, requestType, callback, url, stack0, stack1, stack2);
    }
    ~RequestBase();
};

class ListItemsRequest : public RequestBase {
public:
    ListItemsRequest(void* callback, int limit, const Items& items, bool flag, void* context);

    char pad[0x22660];
    void* first;
    void* second;
};

ListItemsRequest::ListItemsRequest(void* callback, int limit, const Items& items, bool flag, void* context)
    : RequestBase(10, callback, FUN_14268d370(limit, items, Options(flag, true)).c_str(), 0, context, 0)
{
    vftable = &DAT_143069db8;
    first = items.data;
    second = reinterpret_cast<void*>(items.count);
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}

}
}
}
}   // namespace f4m_14268f420

// @f4 0x142690e60
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@VListItemsResult@Catalog@VCCS@bnet@@VHttpResponseInfo@4@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142690e70 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142690e70 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142690e70() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142690e70 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142690e70() : ptr(0), len(0) {}
    ~NetStringBase_142690e70() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142690e70 : NetStringBase_142690e70 {
    wchar_t buf[48];

    NetString48_142690e70(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142690e70() {}
};

NetString2000_142690e70 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142690e70& name, const NetString2000_142690e70& val);

struct HttpRequest_142690e70 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142690e70::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142690e70(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142690e70
