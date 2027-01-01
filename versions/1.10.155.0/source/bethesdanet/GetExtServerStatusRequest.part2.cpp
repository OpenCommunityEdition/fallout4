#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1426957d0
// ??0GetExtServerStatusRequest@Status@bnet@@QEAA@AEBVGlobalInfo@2@W4ProductId@12@AEBV?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426957e0 {
typedef void (*DeallocateFn)(void* pBlock);

extern DeallocateFn DAT_1465a34c0;  // allocator's deallocate entry

struct CbBase_142695620;  // callback wrapper base the request constructor forwards to

// Heap block the text buffer uses when the inline characters do not fit.  // src: PDB 1.10.155
struct DynamicBuffer
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// Fixed-capacity text buffer with a large inline character array.
struct UrlText
{
    DynamicBuffer m_dynamicBuffer;             // +0x00
    __declspec(align(16)) char mBuffer[4016];  // +0x20 inline characters

    // The heap block is empty for a short text: its characters live inline.
    const char* Text() const
    {
        return m_dynamicBuffer._Myend == m_dynamicBuffer._Myfirst ? mBuffer : m_dynamicBuffer._Myfirst;
    }

    ~UrlText()
    {
        if (m_dynamicBuffer._Myfirst)
        {
            DAT_1465a34c0(m_dynamicBuffer._Myfirst);
            m_dynamicBuffer._Myfirst = 0;
            m_dynamicBuffer._Mylast = 0;
            m_dynamicBuffer._Myend = 0;
        }
    }
};

UrlText FUN_142695fb0(unsigned int productId);  // Builds the service URL
void bnet_BaseHttpRequest_AddBNETKey(void* request);              // Adds the BNET key to the request

namespace bnet
{
class GlobalInfo;
class HttpResponseInfo;

template <typename T>
class UniquePtr;

template <typename T, typename U>
class Callback;

template <typename T>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* host, const void* path, unsigned int flags,
                const CbBase_142695620& callback, bool async);
    virtual ~HttpRequest();
};

namespace Status
{
class ExtServerStatusResult;

class GetExtServerStatusRequest : public HttpRequest<Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo>>
{
public:
    GetExtServerStatusRequest(GlobalInfo& info, unsigned int productId, const CbBase_142695620& callback);
};
}
}

// bnet::Status::GetExtServerStatusRequest::GetExtServerStatusRequest(
//     bnet::GlobalInfo&, bnet::Status::ProductId,
//     bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>&)
// src: PDB 1.10.155
bnet::Status::GetExtServerStatusRequest::GetExtServerStatusRequest(
    GlobalInfo& info, unsigned int productId, const CbBase_142695620& callback)
    : HttpRequest<Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo>>(
          0, &info, FUN_142695fb0(productId).Text(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
}
}   // namespace f4m_1426957e0

// @f4 0x142695ca0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142695cb0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142695cb0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142695cb0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142695cb0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142695cb0() : ptr(0), len(0) {}
    ~NetStringBase_142695cb0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142695cb0 : NetStringBase_142695cb0 {
    wchar_t buf[48];

    NetString48_142695cb0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142695cb0() {}
};

NetString2000_142695cb0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142695cb0& name, const NetString2000_142695cb0& val);

struct HttpRequest_142695cb0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142695cb0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142695cb0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142695cb0

// @f4 0x142695d80
// ?ApplyResponse@GetExtServerStatusRequest@Status@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_142695d90 {
struct BNetResponseData_142695d90;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData_142695d90* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142695d90;


struct BNetScopedData_142695d90 {
    void* ptr;
    void (*deleter)(void*);

    BNetScopedData_142695d90(void* node, uint64_t* errCode, void* errBuf);
    ~BNetScopedData_142695d90() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142695d90 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142695d90 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142695d90 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142695d90 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142695d90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142695d90(BNetHttpResponse_142695d90* resp);
};

extern "C" {
void __fastcall bnet_HttpRequest_SetResponseInfo(BNetHandler_142695d90* self, BNetHttpResponse_142695d90* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse_142695d90* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse_142695d90* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse_142695d90* resp);
int __fastcall bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
void __fastcall Status_ExtServerStatusResultConverter_ConvertStatuses(BNetScopedData_142695d90* self, void* node, uint64_t* errCode, void* errBuf) throw(...);
}

inline BNetScopedData_142695d90::BNetScopedData_142695d90(void* node, uint64_t* errCode, void* errBuf) {
    Status_ExtServerStatusResultConverter_ConvertStatuses(this, node, errCode, errBuf);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142695d90::HandleResponse_142695d90(BNetHttpResponse_142695d90* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in JSON");
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr;
    BNetErrorBuf_142695d90 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetScopedData_142695d90 holder(node, &parseErr, &errBuf);
    uint64_t err = parseErr;
    if (!holder.ptr || err != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(err);
    }

    this->result.ptr->statusCode = 0;
    BNetResponseData_142695d90* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    void* tmpPtr = res->data.ptr;
    res->data.ptr = holder.ptr;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace f4m_142695d90

// @f4 0x142695fb0
// ?BuildUrl@?A0xb13b2a1c@Status@bnet@@YA?AVUrl@3@W4ProductId@23@@Z
namespace f4m_142695fc0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
extern const char DAT_1430604b4[];

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[16];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    NumberText& detail_FixedString_format(const char* format, ...);
};

namespace bnet
{
namespace Status
{
enum ProductId : unsigned int;
}
}

namespace bnet
{
namespace Status
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ServerStatusFile
{
// src: PDB 1.10.155 0x142695fc0
Url BuildUrl(ProductId productId)
{
    Url url("/status/ext-server-status");
    bnet_Url_AppendQuery(&url, "product_id", NumberText().detail_FixedString_format(DAT_1430604b4, productId).Data());
    return url;
}
}
}
}
}   // namespace f4m_142695fc0

// @f4 0x142696110
// ?ConvertStatusEntry@ExtServerStatusResultConverter@Status@bnet@@SAXAEBVElementNode@3@AEAVStatusEntry@ExtServerStatusResult@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@b
namespace f4m_142696120 {
// Bethesda.net service status: fills one platform entry of an ExtServerStatusResult from a "platform.response"
// member (platform name -> status text). The name and the raw text are copied, and the text is also parsed into
// a status value (unknown when it is neither "Up" nor "Down").

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
    // src: reasoned (Bethesda.net error codes are 64-bit)
    enum BNetError : __int64
    {
        kBNetError_None = 0
    };

namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };

namespace _detail
{
    // src: shared symbol map (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const { return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_buffer; }

        void Assign(const CharT* str, unsigned __int64 count)
        {
            m_length = 0;
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
            Append(str, count);
        }

    private:
        void Append(const CharT* str, unsigned __int64 count);

    public:
        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}
}

    // src: reasoned (a {pointer, length} view into the parsed response)
    struct StringRef
    {
        _impl::_detail::FixedString<char, 128, 1, 1, _impl::StdAllocator<char> > bnet_BasicSubString_str() const;   // copy out

        const char* m_data;      // 00
        unsigned __int64 m_size; // 08
    };

    // src: reasoned (one member of a parsed JSON object)
    struct JsonMember
    {
        int m_type;          // 00
        StringRef m_key;     // 08
        StringRef m_value;   // 18
    };

    // src: reasoned (value-or-nothing result of a parse)
    template <class T>
    struct Optional
    {
        ~Optional() { m_hasValue = false; }

        const T& Value() const { return *reinterpret_cast<const T*>(m_storage); }
        T ValueOr(T fallback) const { return m_hasValue ? Value() : fallback; }

        unsigned char m_storage[sizeof(T)];   // 00 the value, constructed in place when present
        bool m_hasValue;                      // 04
    };

namespace Status
{
    // src: shared symbol map (bnet::Status::ExtServerStatusResult::StatusEntry)
    class ExtServerStatusResult
    {
    public:
        enum ServerStatus
        {
            kUp,
            kDown,
            kUnknown
        };

        class StatusEntry
        {
        public:
            _impl::_detail::FixedString<char, 50, 1, 1, _impl::StdAllocator<char> > m_platform;   // 00
            ServerStatus m_status;                                                              // 58
            _impl::_detail::FixedString<char, 64, 1, 1, _impl::StdAllocator<char> > m_message;    // 60
        };
    };
}
}

bnet::Optional<bnet::Status::ExtServerStatusResult::ServerStatus> bnet_Status_StatusEntryValueStringToEnum(const char* text);   // "Up"/"Down" -> status

void Status_ExtServerStatusResultConverter_ConvertStatusEntry(const bnet::JsonMember& member, bnet::Status::ExtServerStatusResult::StatusEntry& entry,
                   bnet::BNetError& error, void* errorMessage)
{
    error = bnet::kBNetError_None;
    entry.m_platform.Assign(member.m_key.m_data, member.m_key.m_size);
    entry.m_status = bnet_Status_StatusEntryValueStringToEnum(member.m_value.bnet_BasicSubString_str().c_str())
                         .ValueOr(bnet::Status::ExtServerStatusResult::kUnknown);
    const bnet::StringRef& value = member.m_value;
    auto& message = entry.m_message;
    message.Assign(value.m_data, value.m_size);
}
}   // namespace f4m_142696120

// @f4 0x142696200
// ?ConvertStatuses@ExtServerStatusResultConverter@Status@bnet@@SA?AV?$UniquePtr@VExtServerStatusResult@Status@bnet@@@3@PEBVElementNode@3@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@
namespace f4m_142696210 {
// The allocator hooks of bnet: function pointers in the global allocator objects.
extern void* (*impl_Memory_s_allocator)(size_t uiSize);
extern void (*DAT_1465a34c0)(void* pBlock);

// "platform.response" contains non-string value
extern const char DAT_14306a7a8[];

namespace bnet
{
    // src: PDB 1.10.155
    enum BNetError : __int64;

    namespace _impl
    {
        // src: PDB 1.10.155
        template <class T>
        struct StdAllocator
        {
        };

        // The dynamic tail of a FixedString: the std::vector the text spills into.
        // src: PDB 1.10.155
        struct StringBuffer
        {
            char* _Myfirst;
            char* _Mylast;
            char* _Myend;

            StringBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
            {
            }

            ~StringBuffer()
            {
                if (_Myfirst)
                    DAT_1465a34c0(_Myfirst);
            }
        };

        // bnet::_impl::_detail::FixedString<char,50,1,1,StdAllocator<char> >
        // src: PDB 1.10.155
        struct FixedString50
        {
            StringBuffer m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[50];

            FixedString50() : m_length(0)
            {
                m_buffer[0] = 0;
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            void Append(const char* pszText, unsigned __int64 uiLength);
        };

        // bnet::_impl::_detail::FixedString<char,64,1,1,StdAllocator<char> >
        // src: PDB 1.10.155
        struct FixedString64
        {
            StringBuffer m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[64];

            FixedString64() : m_length(0)
            {
                m_buffer[0] = 0;
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            void Append(const char* pszText, unsigned __int64 uiLength);
        };

        // bnet::_impl::_detail::FixedString<char,512,0,0,StdAllocator<char> >: the fixed-only string the
        // converter writes its message into.
        // src: PDB 1.10.155
        struct FixedString512
        {
            struct FakeVector
            {
            };

            FakeVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[512];

            void Append(const char* pszText, unsigned __int64 uiLength);
        };
    }

    // src: PDB 1.10.155
    struct ElementNode
    {
        int m_type;                       // +0x00
        int m_unknown04;                  // +0x04
        const char* m_name;               // +0x08
        unsigned __int64 m_nameLength;    // +0x10
        const char* m_value;              // +0x18
        unsigned __int64 m_valueLength;   // +0x20
        unsigned __int64 m_unknown28;     // +0x28
        unsigned __int64 m_childCount;    // +0x30
        ElementNode* m_children;          // +0x38
        unsigned __int64 m_unknown40;     // +0x40
    };

    // Owning pointer with a function-pointer deleter.
    template <class T>
    struct UniquePtr
    {
        T* m_ptr;
        void (*m_deleter)(T*);

        UniquePtr() : m_ptr(0), m_deleter(0)
        {
        }

        UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
        {
            arOther.m_ptr = 0;
            arOther.m_deleter = 0;
        }

        ~UniquePtr()
        {
            if (m_deleter)
                m_deleter(m_ptr);
            m_ptr = 0;
        }
    };

    namespace Status
    {
        // src: PDB 1.10.155
        struct ExtServerStatusResult
        {
            // src: PDB 1.10.155
            struct StatusEntry
            {
                ~StatusEntry() throw() {}
                _impl::FixedString50 m_name;
                int m_value;
                _impl::FixedString64 m_valueRepresentation;
            };

            // src: PDB 1.10.155
            template <int Capacity>
            struct FixedVector
            {
                StatusEntry* _Myfirst;
                StatusEntry* _Mylast;
                StatusEntry* _Myend;
                unsigned __int64 m_size;
                unsigned __int8 m_buffer[Capacity * sizeof(StatusEntry)];

                FixedVector() : _Myfirst(0), _Mylast(0), _Myend(0), m_size(0)
                {
                }

                bool empty() const { return _Myfirst == _Mylast; }
                unsigned __int64 capacity() const { return !empty() ? (unsigned __int64)(_Myend - _Myfirst) : Capacity; }
                StatusEntry* data() { return !empty() ? _Myfirst : (StatusEntry*)m_buffer; }
                StatusEntry& back() { return !empty() ? _Myfirst[m_size - 1] : ((StatusEntry*)m_buffer)[m_size - 1]; }

                void reserve(unsigned __int64 uiCount)
                {
                    if (uiCount > capacity())
                        std_vector_reserve(this, uiCount);
                }
            };

            FixedVector<4> m_statuses;
        };

        // src: PDB 1.10.155
        struct ExtServerStatusResultConverter
        {
            static UniquePtr<ExtServerStatusResult> ConvertStatuses(const ElementNode* pNode,
                BNetError& arError, _impl::FixedString512& arMessage);
        };
    }

    namespace _impl
    {
        // bnet's own allocator: allocate, then build in place.
        template <class T>
        struct Memory
        {
            static T* New()
            {
                T* pObject = (T*)impl_Memory_s_allocator(sizeof(T));
                return pObject ? new (pObject) T : 0;
            }
        };

        // The factory that wraps a raw object into a UniquePtr with its deleter.
        template <class T>
        struct UniquePtrFactory
        {
            static UniquePtr<T> Create(T* pObject);
        };
    }
}

// Out-of-line members of bnet's containers, at their own addresses.
void impl_FixedVector_push_back(bnet::Status::ExtServerStatusResult::FixedVector<4>* pVector,
                             const bnet::Status::ExtServerStatusResult::StatusEntry* pEntry);
extern "C" void std_vector_reserve(bnet::Status::ExtServerStatusResult::FixedVector<4>* pVector,
                             unsigned __int64 uiCount);
extern "C" void Status_ExtServerStatusResultConverter_ConvertStatusEntry(const bnet::ElementNode* pNode,
                             bnet::Status::ExtServerStatusResult::StatusEntry* pEntry,
                             bnet::BNetError* pError, bnet::_impl::FixedString512* pMessage);
bnet::UniquePtr<bnet::Status::ExtServerStatusResult> impl_UniquePtrFactory_Create(bnet::Status::ExtServerStatusResult* pObject) throw();
extern "C" void detail_FixedString_Append_2(bnet::_impl::FixedString512* pString, const char* pszText,
                             unsigned __int64 uiLength);
extern "C" unsigned __int64 impl_StringUtil_CodePointLength_2(const char* pszText);

// src: PDB 1.10.155 bnet::Status::ExtServerStatusResultConverter::ConvertStatuses
bnet::UniquePtr<bnet::Status::ExtServerStatusResult>
bnet::Status::ExtServerStatusResultConverter::ConvertStatuses(const ElementNode* pNode,
    BNetError& arError, _impl::FixedString512& arMessage)
{
    ExtServerStatusResult* pResult = _impl::Memory<ExtServerStatusResult>::New();
    arError = (BNetError)0;

    pResult->m_statuses.reserve(pNode->m_childCount);

    const ElementNode* pChild = pNode->m_children;
    const ElementNode* pEnd = pChild + pNode->m_childCount;

    while (pChild != pEnd)
    {
        if (pChild->m_type != 3)
        {
            arMessage.m_length = 0;
            arMessage.m_buffer[0] = 0;
            detail_FixedString_Append_2(&arMessage, DAT_14306a7a8, impl_StringUtil_CodePointLength_2(DAT_14306a7a8));
            arError = (BNetError)0x2000000000006LL;
            return UniquePtr<ExtServerStatusResult>();
        }

        {
            ExtServerStatusResult::StatusEntry kEntry;
            impl_FixedVector_push_back(&pResult->m_statuses, &kEntry);
        }

        Status_ExtServerStatusResultConverter_ConvertStatusEntry(pChild, &pResult->m_statuses.back(), &arError, &arMessage);

        if (arError != (BNetError)0)
            return UniquePtr<ExtServerStatusResult>();

        ++pChild;
    }

    {
        UniquePtr<ExtServerStatusResult> result(impl_UniquePtrFactory_Create(pResult));
        return result;
    }
}
}   // namespace f4m_142696210

// @f4 0x1426966d0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VExtServerStatusResult@Status@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426966e0 {
struct FixedStr_1426966e0;
extern "C" void detail_FixedString_Append_2(FixedStr_1426966e0* dst, const char* src, size_t len);

struct FixedStr_1426966e0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426966e0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_1426966e0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426966e0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426966e0 msg;
    FixedStr_1426966e0 detail;
};

struct ResultObj_1426966e0 {
    uint8_t pad[0x30];
    ErrorBlock_1426966e0 err;
};

struct HttpResp_1426966e0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426966e0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426966e0* result;

    void OnHttpError(HttpResp_1426966e0* resp);
};

extern "C" RawBody_1426966e0* bnet_HttpResponse_GetErrorMessage(HttpResp_1426966e0* resp, RawBody_1426966e0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426966e0* body, FixedStr_1426966e0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426966e0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426966e0::OnHttpError(HttpResp_1426966e0* resp) {
    RawBody_1426966e0 rawBody;
    RawBody_1426966e0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426966e0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426966e0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426966e0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426966e0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_1426966e0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426966e0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426966e0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426966e0
