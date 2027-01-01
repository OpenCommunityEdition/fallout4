#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <algorithm>

// @f4 0x142676b20
// ??0LogEventRequest@EventLog@bnet@@QEAA@AEBVGlobalInfo@2@_KPEBDW4EventType@EventLogType@2@1V?$time_point@Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@23@@chrono@std@@22AEBV?$Call
namespace f4m_142676b30 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N, bool B1, bool B2, class A>
class FixedString {
public:
    FixedString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, A> kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Writes JSON text into its buffer.
class JsonBuilder {
public:
    void AddSeparator();   // the comma before the next member
    const char* c_str() const { return kText.c_str(); }

    FixedString<0x1070, true, true, StdAllocator<char> > kText;
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String_142676b30;
typedef bnet::_impl::FixedString<0x20, true, true, bnet::_impl::StdAllocator<char> > ShortString_142676b30;

// The JSON writer of a request body.
class JsonWriter : public bnet::_impl::JsonBuilder {
public:
    void BeginObject();
};

// The map's DynFixedString: a FixedString of 0xfb0 characters.
class DynFixedString_142684670 {
public:
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0xfb0];
};

unsigned __int64 impl_StringUtil_CodePointLength(const char* apText);   // std::char_traits<char>::length

// The map's FixedWString: wide text with inline storage, assigned from narrow text.
class FixedWString_14260edc0 {
public:
    FixedWString_14260edc0() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    void AssignChar_14260edc0(const char* apText, unsigned __int64 auiLength);
    // Assigns narrow text with its terminator.
    void Assign(const char* apText) { AssignChar_14260edc0(apText, impl_StringUtil_CodePointLength(apText) + 1); }

    std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > kHeap;
    unsigned __int64 uiLength;
    wchar_t acBuffer[1];
};

struct CbBase_142625850;
namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
template <class T, class U> class Callback;

// An HTTP request of the library (layout only; its constructor is the library's).
template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase_142625850& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char acStorage[0x215d0];
    JsonWriter m_kBody;                     // 0x215d8: the request body
};

namespace EventLog {

// Posts an event to the log service.
class LogEventRequest : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > {
public:
    LogEventRequest(const void* apContext, unsigned __int64 auiProductId, unsigned __int64 auiPathArg, unsigned __int64 auiEventType,
        unsigned __int64 auiReason, unsigned __int64 auiTime, const char* apPersistentUuid, const char* apBuid, const CbBase_142625850& arCallback);
    virtual ~LogEventRequest();

    FixedWString_14260edc0 kPath;           // 0x22668
};

}  // namespace EventLog
}  // namespace bnet

struct Telemetry_142676b30 {
    unsigned char acReserved[0x1c769];
    unsigned char ucEnvironment;            // 0x1c769
};

extern Telemetry_142676b30* bnet_g_bnet;
extern const char DAT_142c4bb83[];   // ""

void bnet_BaseHttpRequest_AddBNETKey(bnet::EventLog::LogEventRequest* apRequest);                                          // sets the request up
void bnet_BaseHttpRequest_AddContentType(bnet::EventLog::LogEventRequest* apRequest, const char* apContentType);               // sets the content type
void impl_JsonBuilder_AddKeyValue(bnet::_impl::JsonBuilder* apBuilder, const char* apKey, unsigned __int64 auiValue);   // adds a number member
const char* bnet_EventLog_EventTypeEnumToLoggingString(unsigned __int64 auiEventType);                                                // the event type's name
const char* bnet_EventLogType_EnvironmentEnumToString(unsigned int auiProduction);                                                   // the environment's name
void impl_JsonBuilder_AddKeyValue_2(bnet::_impl::JsonBuilder* apBuilder, const char* apKey, const char* apValue);         // adds a string member
void impl_JsonBuilder_ObjectBegin(bnet::_impl::JsonBuilder* apBuilder, const char* apKey);                              // opens an object member
void bnet_EventLog_AddGenericHeader(const void* apContext, bnet::_impl::JsonBuilder* apBuilder, unsigned __int64 auiEventType,
    unsigned __int64 auiProductId, unsigned __int64 auiTime);                                            // writes the event header
void impl_JsonBuilder_AddKey(bnet::_impl::JsonBuilder* apBuilder, const char* apKey);                              // writes a member's key
String_142676b30 detail_ToValue_ctor(int aiValue);                                                             // the text of an absent value ("null")
void detail_FixedString_Append(bnet::_impl::JsonBuilder* apBuilder, const char* apValue);                            // writes a string value
double* bnet_InternalBNet_GetHeartbeatInterval(Telemetry_142676b30* apTelemetry, double* apInterval);                             // the heartbeat interval in seconds
void impl_JsonBuilder_ObjectEnd(bnet::_impl::JsonBuilder* apBuilder);                                                 // closes an object
bool bnet_GlobalInfo_HasBNETKey(const void* apContext);                                                               // whether paths name the product
int detail_FixedString_format(ShortString_142676b30* apText, const char* apFormat, unsigned __int64 auiValue);       // formats into a string
bnet::_impl::FixedString<0x708, true, false, bnet::_impl::StdAllocator<char> > FUN_142677190(const char* apBody, unsigned __int64 auiPathArg);                         // the log path's prefix
DynFixedString_142684670 BuildCollectLogDataPath(const char* apPrefix, const char* apProductId);

// src: RTTI bnet::EventLog::LogEventRequest (its constructor, 0x142676b30)
bnet::EventLog::LogEventRequest::LogEventRequest(const void* apContext, unsigned __int64 auiProductId, unsigned __int64 auiPathArg,
    unsigned __int64 auiEventType, unsigned __int64 auiReason, unsigned __int64 auiTime, const char* apPersistentUuid,
    const char* apBuid, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >(14, apContext, DAT_142c4bb83, 1, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    const unsigned int uiProduction = static_cast<unsigned char>(bnet_g_bnet->ucEnvironment - 3) <= 2;
    m_kBody.BeginObject();
    if (auiProductId)
        impl_JsonBuilder_AddKeyValue(&m_kBody, "product_id", auiProductId);
    impl_JsonBuilder_AddKeyValue_2(&m_kBody, "event_type", bnet_EventLog_EventTypeEnumToLoggingString(auiEventType));
    impl_JsonBuilder_AddKeyValue_2(&m_kBody, "environment", bnet_EventLogType_EnvironmentEnumToString(uiProduction));
    impl_JsonBuilder_ObjectBegin(&m_kBody, "logdata");
    bnet_EventLog_AddGenericHeader(apContext, &m_kBody, auiEventType, auiProductId, auiTime);
    impl_JsonBuilder_ObjectBegin(&m_kBody, "payload");

    if (apPersistentUuid && *apPersistentUuid) {
        impl_JsonBuilder_AddKeyValue_2(&m_kBody, "persistent_uuid", apPersistentUuid);
    } else {
        m_kBody.AddSeparator();
        impl_JsonBuilder_AddKey(&m_kBody, "persistent_uuid");
        detail_FixedString_Append(&m_kBody, detail_ToValue_ctor(0).c_str());
    }

    if (apBuid && *apBuid) {
        impl_JsonBuilder_AddKeyValue_2(&m_kBody, "buid", apBuid);
    } else {
        m_kBody.AddSeparator();
        impl_JsonBuilder_AddKey(&m_kBody, "buid");
        detail_FixedString_Append(&m_kBody, detail_ToValue_ctor(0).c_str());
    }

    if (auiEventType == 4) {
        double dInterval;
        impl_JsonBuilder_AddKeyValue(&m_kBody, "interval", static_cast<unsigned __int64>(*bnet_InternalBNet_GetHeartbeatInterval(bnet_g_bnet, &dInterval) * 1000.0));
        impl_JsonBuilder_AddKeyValue(&m_kBody, "heartbeat_type", auiReason);
    } else if (auiEventType == 0) {
        impl_JsonBuilder_AddKeyValue(&m_kBody, "start_reason", auiReason);
    } else if (auiEventType == 1) {
        impl_JsonBuilder_AddKeyValue(&m_kBody, "stop_reason", auiReason);
    }

    impl_JsonBuilder_ObjectEnd(&m_kBody);
    impl_JsonBuilder_ObjectEnd(&m_kBody);
    impl_JsonBuilder_ObjectEnd(&m_kBody);
    impl_StringUtil_CodePointLength(m_kBody.c_str());

    const char* pProductId = 0;
    ShortString_142676b30 kProductId;
    if (bnet_GlobalInfo_HasBNETKey(apContext) && auiProductId) {
        detail_FixedString_format(&kProductId, "%llu", auiProductId);
        pProductId = kProductId.c_str();
    }
    kPath.Assign(BuildCollectLogDataPath(FUN_142677190(m_kBody.c_str(), auiPathArg).c_str(), pProductId).c_str());
}
}   // namespace f4m_142676b30

// @f4 0x142677190
// ?GenerateSignature@?A0xf7f32a45@EventLog@bnet@@YA?AV?$FixedString@$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@3@PEBD0@Z
namespace f4m_1426771a0 {
struct NoHeapPolicy
{
    void Resize(size_t) {}
    char* Data() { return 0; }
};

struct FixedHexString
{
    NoHeapPolicy heap;
    size_t length;
    char data[41];

    FixedHexString()
        : length(0)
    {
        data[0] = 0;
    }

    void Resize(size_t newLength)
    {
        if (newLength > 40)
        {
            heap.Resize(newLength + 1);
            memcpy(heap.Data(), data, length + 1);
        }
        else if (newLength > length)
        {
            memset(data + length, 0, newLength - length + 1);
        }
        else
        {
            data[newLength] = 0;
        }
        length = newLength;
    }
};

struct HeapCharVector
{
    char* first;
    char* last;
    char* end;

    HeapCharVector()
        : first(0)
        , last(0)
        , end(0)
    {
    }

    ~HeapCharVector();

    void Clear()
    {
        last = first;
    }
};

// bnet::_impl::FixedString<1500, 1, 1, StdAllocator<char>>, named after its destructor.
struct impl_FixedString_dtor
{
    HeapCharVector heap;
    size_t length;
    char inlineBuf[0x5dc];

    impl_FixedString_dtor()
        : heap()
        , length(0)
    {
        inlineBuf[0] = 0;
        heap.Clear();
    }

    ~impl_FixedString_dtor();
};

typedef impl_FixedString_dtor EncodedDigestString;

extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;

size_t impl_StringUtil_CodePointLength(const char* str);
uint32_t bnet_TomCryptLibrary_IndexSha1();
void hmac_memory(uint32_t algo, const char* key, uint32_t keyLen, const char* msg, uint32_t msgLen, uint8_t* outDigest, uint32_t* outLen);
bool bnet_ConversionUtil_HexDigest(const uint8_t* digest, size_t digestLen, char* hexOut, size_t hexOutLen);
void bnet_Logger_Log(int32_t level, const char* fmt, const char* text);
bool bnet_ConversionUtil_EncodeToBase64(const char* input, size_t inputLen, EncodedDigestString* output);

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectLogDataFile
{
// src: PDB 1.10.155 0x1426771a0
EncodedDigestString GenerateSignature(const char* message, const char* key)
{
    uint8_t digest[0x80];
    uint32_t digestLen = 0x80;

    hmac_memory(
        bnet_TomCryptLibrary_IndexSha1(),
        key,
        static_cast<uint32_t>(impl_StringUtil_CodePointLength(key)),
        message,
        static_cast<uint32_t>(impl_StringUtil_CodePointLength(message)),
        digest,
        &digestLen);

    FixedHexString hexDigest;
    size_t doubledLen = static_cast<uint32_t>(digestLen * 2);
    size_t maxLen = 40;
    size_t hexLen = std::min(doubledLen, maxLen);
    hexDigest.Resize(hexLen);

    bnet_ConversionUtil_HexDigest(digest, digestLen, hexDigest.data, hexLen);

    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 1 && bnet_Logger_s_maxDetail >= 1)
    {
        bnet_Logger_Log(1, "Hex digest: %s", hexDigest.data);
    }

    EncodedDigestString result;
    bnet_ConversionUtil_EncodeToBase64(hexDigest.data, hexDigest.length, &result);
    return result;
}
}
}
}
}   // namespace f4m_1426771a0
