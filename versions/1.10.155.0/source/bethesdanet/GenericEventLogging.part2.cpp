#include "f4_common.h"
#include <type_traits>
#include <algorithm>

// @f4 0x142607f80
// ??$AddHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@BaseHttpRequest@bnet@@QEAAX$$QEAV?$NetString@$0DA@$00$00@1@$$QEAV?$NetString@$0PNA@$00$00@1@@Z
namespace f4m_142607f90 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void impl_FixedVector_push_back(void* ring, const void* item) throw(...);
    void detail_FixedString_op_assign(void* dst, const void* src) throw(...);
    void detail_FixedString_op_assign_2(void* dst, const void* src) throw(...);
}

struct BNetBuf_142607f90 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_142607f90() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_142607f90() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_142607f90 {
    BNetBuf_142607f90 s0;
    BNetBuf_142607f90 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_142607f90 {
    Entry2040_142607f90* end;
    Entry2040_142607f90* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_142607f90* Back() {
        Entry2040_142607f90* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_142607f90*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_142607f90 {
    uint8_t pad00[0x1198];
    Ring_142607f90 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_142607f90(Container_142607f90* self, const void* pKey, const void* pVal) {
    {
        Entry2040_142607f90 tmp;
        impl_FixedVector_push_back(&self->ring, &tmp);
    }
    Entry2040_142607f90* b1 = self->ring.Back();
    detail_FixedString_op_assign(&b1->s0, pKey);

    Entry2040_142607f90* b2 = self->ring.Back();
    detail_FixedString_op_assign_2(&b2->s1, pVal);
}
}   // namespace f4m_142607f90

// @f4 0x1426088c0
// ??$MakeUserAgentValue@V?$NetString@$0PNA@$00$00@bnet@@@bnet@@YA?AV?$NetString@$0PNA@$00$00@0@AEBVGlobalInfo@0@@Z
namespace f4m_1426088d0 {
// The bnet allocator's release function.
extern void (*DAT_1465a34c0)(void* apMemory);

// Lengths of narrow and wide C strings.
size_t impl_StringUtil_CodePointLength(const char* apText);
size_t impl_StringUtil_CodePointLength_2(const wchar_t* apText);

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

// Wide string with 152 characters of inline storage.
struct FixedWString_14260efa0 {
    FixedStringBuffer<wchar_t> kBuffer;
    uint64_t uiSize;
    wchar_t aStorage[152];  // inline text, used while the heap buffer is empty

    FixedWString_14260efa0() : uiSize(0)
    {
        aStorage[0] = 0;
        kBuffer.clear();
    }
    explicit FixedWString_14260efa0(const char* apText) : uiSize(0)
    {
        aStorage[0] = 0;
        kBuffer.clear();
        AssignChar_14260efa0(apText, impl_StringUtil_CodePointLength(apText) + 1);
    }
    void AssignChar_14260efa0(const char* apText, size_t auiLength);
    size_t capacity() const { return kBuffer.pEnd - kBuffer.pFirst; }
    const wchar_t* c_str() const { return capacity() > 0 ? kBuffer.pFirst : aStorage; }

    void detail_FixedString_Append(const wchar_t* apText);
    void detail_FixedString_Append_2(const wchar_t* apText, size_t auiLength);
    void Append(const wchar_t* apText) { detail_FixedString_Append_2(apText, impl_StringUtil_CodePointLength_2(apText)); }
};

namespace bnet
{
enum Platform
{
    PLATFORM_UNKNOWN = 0
};

const char* PlatformEnumToString(Platform aePlatform);
}

// The identity strings of a signed-in account.
struct AccountIdentity
{
    char m_userName[0x80];
    char m_accountId[0x80];
};

class Session;

const AccountIdentity* bnet_GlobalInfo_GetProduct(const Session* apSession);
const char* bnet_GetBDKName();
const char* bnet_GetBDKVersion();
bnet::Platform bnet_GetCurrentPlatform();

// Builds the semicolon-separated identity line: user, account, the two build strings and the platform.
FixedWString_14260efa0 bnet_MakeUserAgentValue(const Session* apSession)
{
    FixedWString_14260efa0 result;
    result.detail_FixedString_Append(FixedWString_14260efa0(bnet_GlobalInfo_GetProduct(apSession)->m_userName).c_str());
    result.Append(L";");
    result.detail_FixedString_Append(FixedWString_14260efa0(bnet_GlobalInfo_GetProduct(apSession)->m_accountId).c_str());
    result.Append(L";");
    result.detail_FixedString_Append(FixedWString_14260efa0(bnet_GetBDKName()).c_str());
    result.Append(L";");
    result.detail_FixedString_Append(FixedWString_14260efa0(bnet_GetBDKVersion()).c_str());
    result.Append(L";");
    result.detail_FixedString_Append(FixedWString_14260efa0(bnet::PlatformEnumToString(bnet_GetCurrentPlatform())).c_str());
    return result;
}
}   // namespace f4m_1426088d0

// @f4 0x14260b1e0
// ??0CollectErrorRequest@?A0xf7e204e1@EventLog@bnet@@QEAA@AEBVGlobalInfo@3@_KPEBD2AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14260b1f0 {
extern const char DAT_142dd13c0[];          // "error"
extern const char DAT_14304f5e0[];          // "product_id"
extern const char DAT_1430501f8[];          // "application/json"
extern const unsigned char DAT_142c4bb83[]; // request options handed to the HTTP request base // CollectErrorRequest vftable
extern void (*DAT_1465a34c0)(void*);        // deallocator

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void impl_JsonBuilder_ObjectEnd(void* writer);
void impl_JsonBuilder_ObjectBegin(void* writer);
void impl_JsonBuilder_AddKeyValue(void* writer, const char* key, unsigned __int64 value);
void impl_JsonBuilder_AddKeyValue_2(void* writer, const char* key, const char* value);
unsigned __int64 impl_StringUtil_CodePointLength(const char* text);
void impl_FixedWString_Set(void* body, const char* text, unsigned __int64 length);

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
struct GlobalInfo;
struct HttpResponseInfo;

template <class Result, class Response>
class Callback;

namespace _impl
{
// src: reasoned from the heap pointers and the inline text the string code touches
template <class Char>
struct StringStorage
{
    Char* begin;
    Char* end;
    Char* capacityEnd;
};

// Empty storage: the string owns no heap text and its inline text holds the terminator.
template <class Char>
void RestartStorage(StringStorage<Char>& storage);

template <class Char>
struct StringStart
{
    StringStorage<Char> storage;
    unsigned __int64 length;
};

template <class Char, unsigned int Capacity>
struct FixedStringBase
{
    StringStart<Char> start;
    Char text[Capacity];

    const Char* c_str() const
    {
        return start.storage.capacityEnd == start.storage.begin ? text : start.storage.begin;
    }
};

template <class Char, unsigned int Capacity>
struct FixedString : FixedStringBase<Char, Capacity>
{
    FixedString()
    {
        this->start.storage.begin = 0;
        this->start.storage.end = 0;
        this->start.storage.capacityEnd = 0;
        this->start.length = 0;
        this->text[0] = 0;
        RestartStorage(this->start.storage);
    }

    // Stores another string into this one with its terminator.
    void Set(const FixedStringBase<char, 4016>& text)
    {
        const char* characters = text.c_str();
        impl_FixedWString_Set(this, characters, impl_StringUtil_CodePointLength(characters) + 1);
    }

    ~FixedString()
    {
        Char* heap = this->start.storage.begin;
        if (heap)
            DAT_1465a34c0(heap);
    }
};

// A string that leaves its storage empty when it is destroyed.
template <class Char, unsigned int Capacity>
struct ClearedString : FixedStringBase<Char, Capacity>
{
    ~ClearedString()
    {
        Char* heap = this->start.storage.begin;
        if (heap)
        {
            DAT_1465a34c0(heap);
            this->start.storage.begin = 0;
            this->start.storage.end = 0;
            this->start.storage.capacityEnd = 0;
        }
    }
};

// The request body is built as one JSON document.
class JsonBuilder
{
public:
    FixedStringBase<char, 4096> document;

private:
    char state[0x70];
};

FixedString<char, 1504> FUN_14260e610(const char* json, const char* platform);
ClearedString<char, 4016> FUN_14260d670(const char* signature);
}

namespace EventLog
{
// src: PDB 1.10.155
class HttpRequest
{
public:
    HttpRequest(unsigned int service, void* context, const void* options, unsigned int version,
                void* callback, bool deferred);
    virtual ~HttpRequest();

    char requestState[0x215d0];
    _impl::JsonBuilder writer;
};

class CollectErrorRequest : public HttpRequest
{
public:
    CollectErrorRequest(GlobalInfo& globalInfo, unsigned __int64 productId, char* platform,
                        char* error, Callback<bnet_std::void_t, HttpResponseInfo>& callback);
    virtual ~CollectErrorRequest();


    _impl::FixedString<wchar_t, 2000> requestBody;
};

CollectErrorRequest::CollectErrorRequest(GlobalInfo& globalInfo, unsigned __int64 productId,
                                         char* platform, char* error,
                                         Callback<bnet_std::void_t, HttpResponseInfo>& callback)
    : HttpRequest(14, &globalInfo, DAT_142c4bb83, 1, &callback, false)
{


    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);

    impl_JsonBuilder_ObjectBegin(&writer);
    if (productId)
        impl_JsonBuilder_AddKeyValue(&writer, DAT_14304f5e0, productId);
    impl_JsonBuilder_AddKeyValue_2(&writer, DAT_142dd13c0, error);
    impl_JsonBuilder_ObjectEnd(&writer);

    requestBody.Set(_impl::FUN_14260d670(
        _impl::FUN_14260e610(writer.document.c_str(), platform).c_str()));
}

}
}

namespace bnet
{
namespace _impl
{
template <class Char>
void RestartStorage(StringStorage<Char>& storage)
{
    storage.end = storage.begin;
}
}
}
}   // namespace f4m_14260b1f0

// @f4 0x14260b3a0
// ??0CollectLogBatchRequest@?A0xf7e204e1@EventLog@bnet@@QEAA@AEBVGlobalInfo@3@_KPEBDW4Environment@EventLogType@3@V?$ArrayView@UEvent@EventLog@bnet@@@3@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@
namespace f4m_14260b3b0 {
extern "C" void* DAT_1430503e8[];
extern "C" void (*DAT_1465a34c0)(void*);

struct String_14260b3b0
{
    char* begin;
    char* unk08;
    char* end;
    uint64_t unk18;
    char sso[0x10];

    const char* c_str() const
    {
        return (end == begin) ? sso : begin;
    }
};

struct JsonWriter_14260b3b0;
struct RequestBase_14260b3b0;
struct EncodedString_14260b3b0;

extern "C" void FUN_14260b560(RequestBase_14260b3b0* request, void* context, void* arg7, void* arg4);
extern "C" void bnet_BaseHttpRequest_AddBNETKey(RequestBase_14260b3b0* request);
extern "C" void bnet_BaseHttpRequest_AddContentType(RequestBase_14260b3b0* request, const char* contentType);
extern "C" void impl_JsonBuilder_ObjectBegin(JsonWriter_14260b3b0* writer);
extern "C" void impl_JsonBuilder_AddKeyValue(JsonWriter_14260b3b0* writer, const char* key, const char* value);
extern "C" void* bnet_EventLogType_EnvironmentEnumToString(uint32_t environment);
extern "C" void impl_JsonBuilder_AddKeyValue_2(JsonWriter_14260b3b0* writer, const char* key, void* value);
extern "C" void impl_JsonBuilder_ArrayBegin(JsonWriter_14260b3b0* writer, const char* key);
extern "C" void impl_JsonBuilder_PushObjectBegin(JsonWriter_14260b3b0* writer);
extern "C" void impl_JsonBuilder_ObjectBegin_2(JsonWriter_14260b3b0* writer, const char* key);
extern "C" void bnet_EventLog_AddGenericHeader(void* context, JsonWriter_14260b3b0* writer, void* value, const char* productId, void* extra);
extern "C" void impl_JsonBuilder_AddKeyObject(JsonWriter_14260b3b0* writer, const char* key, void* value);
extern "C" void impl_JsonBuilder_ObjectEnd(JsonWriter_14260b3b0* writer);
extern "C" void impl_JsonBuilder_ArrayEnd(JsonWriter_14260b3b0* writer);
EncodedString_14260b3b0 FUN_14260e610(const char* text, void* arg4);
void FUN_14260f160(RequestBase_14260b3b0* request, const char* text);

struct JsonWriter_14260b3b0
{
    String_14260b3b0 text;

    void BeginObject() { impl_JsonBuilder_ObjectBegin(this); }
    void BeginObjectValue() { impl_JsonBuilder_PushObjectBegin(this); }
    void EndArray() { impl_JsonBuilder_ArrayEnd(this); }
    void EndObject() { impl_JsonBuilder_ObjectEnd(this); }
    void AddString(const char* key, const char* value) { impl_JsonBuilder_AddKeyValue(this, key, value); }
    void AddValue(const char* key, void* value) { impl_JsonBuilder_AddKeyValue_2(this, key, value); }
    void BeginArray(const char* key) { impl_JsonBuilder_ArrayBegin(this, key); }
    void BeginNamedObject(const char* key) { impl_JsonBuilder_ObjectBegin_2(this, key); }
    void AddPayload(const char* key, void* value) { impl_JsonBuilder_AddKeyObject(this, key, value); }
};

struct Message_14260b3b0
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct MessageArray_14260b3b0
{
    Message_14260b3b0* data;
    size_t count;
};

struct EncodedString_14260b3b0
{
    char* begin;
    char* unk08;
    char* end;
    uint64_t unk18;
    char sso[0x5e0];

    ~EncodedString_14260b3b0()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }

    const char* c_str() const
    {
        return (end == begin) ? sso : begin;
    }
};

struct RequestBase_14260b3b0
{
    void* vtable;
    uint8_t unk08[0x215d0];
    JsonWriter_14260b3b0 writer;

    RequestBase_14260b3b0(void* context, void* arg7, void* arg4)
    {
        FUN_14260b560(this, context, arg7, arg4);
    }

    ~RequestBase_14260b3b0();

    void Prepare() { bnet_BaseHttpRequest_AddBNETKey(this); }
    void SetContentType(const char* contentType) { bnet_BaseHttpRequest_AddContentType(this, contentType); }
    void AssignLogData(const char* text) { FUN_14260f160(this, text); }
};

// src: reasoned (bnet EventLog CollectLogRequest constructor)
struct Request_14260b3b0 : public RequestBase_14260b3b0
{
    Request_14260b3b0(void* context, const char* productId, void* arg4,
        uint32_t environment, MessageArray_14260b3b0* messages, void* arg7);
};

Request_14260b3b0::Request_14260b3b0(void* context, const char* productId, void* arg4,
    uint32_t environment, MessageArray_14260b3b0* messages, void* arg7)
    : RequestBase_14260b3b0(context, arg7, arg4)
{
    vtable = DAT_1430503e8;
    Prepare();
    SetContentType("application/json");

    writer.BeginObject();
    if (productId)
        writer.AddString("product_id", productId);
    writer.AddValue("environment", bnet_EventLogType_EnvironmentEnumToString(environment));
    writer.BeginArray("messages");

    Message_14260b3b0* item = messages->data;
    Message_14260b3b0* end = item + messages->count;
    for (; item != end; ++item)
    {
        writer.BeginObjectValue();
        writer.BeginNamedObject("logdata");
        bnet_EventLog_AddGenericHeader(context, &writer, item->unk00, productId, item->unk08);
        writer.AddPayload("payload", item->unk10);
        writer.EndObject();
        writer.EndObject();
    }
    writer.EndArray();
    writer.EndObject();

    AssignLogData(FUN_14260e610(writer.text.c_str(), arg4).c_str());
}
}   // namespace f4m_14260b3b0

// @f4 0x14260b5e0
// ??0CollectLogRequest@?A0xf7e204e1@EventLog@bnet@@QEAA@AEBVGlobalInfo@3@_KPEBD2W4Environment@EventLogType@3@22AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14260b5f0 {
extern const char DAT_142c4bb83;
extern void (*DAT_1465a34c0)(void*);

struct CbBase_142625850;

// src: reasoned from the allocated and inline string representations
template <class Char>
struct StringSpan
{
    Char* begin;
    Char* end;
};

template <class Char>
struct StringAllocation
{
    StringSpan<Char> used;
    Char* capacityEnd;

    void Release()
    {
        if (used.begin) {
            DAT_1465a34c0(used.begin);
            used.begin = nullptr;
            used.end = nullptr;
            capacityEnd = nullptr;
        }
    }
};

template <class Char, size_t Capacity>
struct InlineString
{
    StringAllocation<Char> allocation;
    size_t inlineSize;
    Char inlineText[Capacity];

    const Char* CStr() const
    {
        return allocation.capacityEnd == allocation.used.begin ? inlineText : allocation.used.begin;
    }

    ~InlineString()
    {
        allocation.Release();
    }
};

// src: shared symbol names for the writer and the wide string assignment
class JsonWriter
{
public:
    void BeginObject();
    const char* CStr() const { return text.CStr(); }

private:
    InlineString<char, 4096> text;
    // The remaining writer state is managed by the JSON methods.
    std::aligned_storage<0x70, 8>::type writerState;
};

class FixedWString_14260edc0
{
public:
    FixedWString_14260edc0()
        : allocation(), inlineSize(0)
    {
        inlineText[0] = L'\0';
        allocation.used.end = allocation.used.begin;
    }

    ~FixedWString_14260edc0() { allocation.Release(); }

    void AssignChar_14260edc0(const char* text, size_t length);

    void Assign(const char* text);

private:
    StringAllocation<wchar_t> allocation;
    size_t inlineSize;
    wchar_t inlineText[4048];
};

typedef InlineString<char, 1501> EncodedLog;

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
class HttpResponseInfo;
template <class Result, class Response> class Callback;

// src: RTTI and the base constructor symbol
template <class Handler>
class HttpRequest
{
public:
    HttpRequest(unsigned int service, const void* context, const void* options,
                unsigned int version, const CbBase_142625850& callback, bool deferred);
    virtual ~HttpRequest();

protected:
    // The base constructor manages the HTTP state before the JSON writer.
    std::aligned_storage<0x215d0, 8>::type httpRequestState;
    JsonWriter writer;
};

// src: MakeCollectLogDataRequest return type
class Request : public InlineString<char, 4016>
{
};

Request MakeCollectLogDataRequest(const char* text);
}

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void impl_JsonBuilder_AddKeyValue(JsonWriter* writer, const char* key, const char* value);
void impl_JsonBuilder_AddKeyValue_2(JsonWriter* writer, const char* key, const char* value);
const char* bnet_EventLogType_EnvironmentEnumToString(int environment);
void impl_JsonBuilder_ObjectBegin_2(JsonWriter* writer, const char* key);
void impl_JsonBuilder_AddKeyObject(JsonWriter* writer, const char* key, const char* value);
void impl_JsonBuilder_ObjectEnd(JsonWriter* writer);
EncodedLog FUN_14260e610(const char* json, const void* context);
size_t impl_StringUtil_CodePointLength(const char* text);

inline void FixedWString_14260edc0::Assign(const char* text)
{
    AssignChar_14260edc0(text, impl_StringUtil_CodePointLength(text) + 1);
}

namespace bnet
{
namespace EventLog
{
namespace
{
typedef HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > CollectLogHttpRequest;

// src: RTTI
class CollectLogRequest : public CollectLogHttpRequest
{
public:
    CollectLogRequest(const void* client, const char* productId, const void* encodingContext,
                      const char* eventType, int environment, const char* header, const char* payload,
                      const CbBase_142625850& callback);
    virtual ~CollectLogRequest();

private:
    FixedWString_14260edc0 requestBody;
};

CollectLogRequest::CollectLogRequest(const void* client, const char* productId,
                                     const void* encodingContext, const char* eventType,
                                     int environment, const char* header, const char* payload,
                                     const CbBase_142625850& callback)
    : CollectLogHttpRequest(14, client, &DAT_142c4bb83, 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    writer.BeginObject();
    if (productId)
        impl_JsonBuilder_AddKeyValue(&writer, "product_id", productId);

    impl_JsonBuilder_AddKeyValue_2(&writer, "event_type", eventType);
    impl_JsonBuilder_AddKeyValue_2(&writer, "environment", bnet_EventLogType_EnvironmentEnumToString(environment));
    impl_JsonBuilder_ObjectBegin_2(&writer, "logdata");
    impl_JsonBuilder_AddKeyObject(&writer, "header", header);
    impl_JsonBuilder_AddKeyObject(&writer, "payload", payload);
    impl_JsonBuilder_ObjectEnd(&writer);
    impl_JsonBuilder_ObjectEnd(&writer);

    requestBody.Assign(MakeCollectLogDataRequest(
        FUN_14260e610(writer.CStr(), encodingContext).CStr()).CStr());
}
}
}
}
}   // namespace f4m_14260b5f0

// @f4 0x14260ca00
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14260ca10 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_3(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14260ca10 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14260ca10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14260ca10 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14260ca10() : ptr(0), len(0) {}
    ~NetStringBase_14260ca10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14260ca10 : NetStringBase_14260ca10 {
    wchar_t buf[48];

    NetString48_14260ca10(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_3(this, s, l);
    }
    ~NetString48_14260ca10() {}
};

NetString2000_14260ca10 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14260ca10& name, const NetString2000_14260ca10& val);

struct HttpRequest_14260ca10 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14260ca10::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14260ca10(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14260ca10

// @f4 0x14260d930
// ?CollectErrorData@EventLog@bnet@@YA?AVAsyncOperationProxy@2@PEBD@Z
namespace f4m_14260d940 {
class FeatureRegistry {
public:
    virtual bool Enabled(unsigned int feature) const;
};
struct SdkServices {
    void* primary;
    FeatureRegistry features;
};
extern SdkServices* bnet_g_bnet;
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_143050460[];
void bnet_Logger_Log(int level, const char* message);

struct EventLogResult;
void bnet_AsyncOperationProxy_ctor(EventLogResult*);
struct EventLogResult {
    EventLogResult() { bnet_AsyncOperationProxy_ctor(this); }
    unsigned __int64 fields[4];
    ~EventLogResult();
};
struct EventData;
struct EmptyCallback {};
namespace bnet {
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
struct EventCallback : bnet::BaseCallback {
    unsigned char storage[0x448];
};

EventCallback bnet_MakeCallback(const EmptyCallback&);
EventLogResult FUN_14260e320(const EventData&, const bnet::BaseCallback&);

namespace bnet {
    class EventLog {
    public:
        static EventLogResult CollectErrorData(const EventData& data);
    };
}

// src: string at 0x143050460
EventLogResult bnet::EventLog::CollectErrorData(const EventData& data)
{
    if (!bnet_g_bnet->features.Enabled(14)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(5, DAT_143050460);
        return EventLogResult();
    }
    EmptyCallback handler;
    return FUN_14260e320(data, bnet_MakeCallback(handler));
}
}   // namespace f4m_14260d940

// @f4 0x14260db20
// ?CollectLogData@EventLog@bnet@@YA?AVAsyncOperationProxy@2@PEBDW4Environment@EventLogType@2@00@Z
namespace f4m_14260db30 {
class FeatureRegistry {
public:
    virtual bool Enabled(unsigned int feature) const;
};
struct SdkServices {
    void* primary;
    FeatureRegistry features;
};
extern SdkServices* bnet_g_bnet;
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_143050500[];
void bnet_Logger_Log(int level, const char* message);

struct EventLogResult;
void bnet_AsyncOperationProxy_ctor(EventLogResult*);
struct EventLogResult {
    EventLogResult() { bnet_AsyncOperationProxy_ctor(this); }
    unsigned __int64 fields[4];
    ~EventLogResult();
};
struct EventData;
struct LogContext;
struct LogDetails;
struct EmptyCallback {};
namespace bnet {
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
struct EventCallback : bnet::BaseCallback {
    unsigned char storage[0x448];
};

EventCallback bnet_MakeCallback_2(const EmptyCallback&);
EventLogResult FUN_14260e400(const EventData&, unsigned int, const LogContext&, const LogDetails&, const bnet::BaseCallback&);

namespace bnet {
    class EventLog {
    public:
        static EventLogResult CollectLogData(const EventData& data, unsigned int kind, const LogContext& context, const LogDetails& details);
    };
}

// src: string at 0x143050500
EventLogResult bnet::EventLog::CollectLogData(const EventData& data, unsigned int kind, const LogContext& context, const LogDetails& details)
{
    if (!bnet_g_bnet->features.Enabled(14)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(5, DAT_143050500);
        return EventLogResult();
    }
    EmptyCallback handler;
    return FUN_14260e400(data, kind, context, details, bnet_MakeCallback_2(handler));
}
}   // namespace f4m_14260db30

// @f4 0x14260dd60
// ?CollectLogDataBatch@EventLog@bnet@@YA?AVAsyncOperationProxy@2@W4Environment@EventLogType@2@V?$ArrayView@UEvent@EventLog@bnet@@@2@@Z
namespace f4m_14260dd70 {
class FeatureRegistry {
public:
  virtual bool isEnabled(unsigned feature) const;
};
struct Runtime {
  void *services;
  FeatureRegistry features;
};
extern Runtime *bnet_g_bnet;
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char DAT_143050500[], DAT_1430505a0[], DAT_143050610[];
extern void bnet_Logger_Log(int level, const char *message, ...);

static inline void logEventError(const char *message) {
  if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
    bnet_Logger_Log(5, message);
}

namespace bnet {
namespace EventLog {
struct RequestHandle;
}
} // namespace bnet
extern void bnet_AsyncOperationProxy_ctor(bnet::EventLog::RequestHandle *);

namespace bnet {
namespace EventLog {
struct RequestHandle {
  void *operation;
  void *context;
  void *owner;
  long long requestId;
  RequestHandle() { bnet_AsyncOperationProxy_ctor(this); }
  ~RequestHandle();
};
struct BatchRange {
  const void *messages;
  size_t count;
};
struct HttpText {
  size_t capacity, length;
  char buffer[512];
};
struct ResponseCallback {
  virtual ~ResponseCallback() {}
  void *context() const { return const_cast<ResponseCallback *>(this); }
  long long id;
  bool enabled;
  void *pending;
  int status, code;
  HttpText headers, message;
  struct OnResponse {
    OnResponse() {}
  } onResponse;
};
// The call passes a private sixteen-byte copy of the batch range.
RequestHandle FUN_14260e510(unsigned, BatchRange, void *);
} // namespace EventLog
} // namespace bnet

// Construction uses caller-supplied storage and returns its address for the
// submission.
extern bnet::EventLog::ResponseCallback
bnet_MakeCallback_3(const bnet::EventLog::ResponseCallback::OnResponse &);

// src: STRING EventLog::CollectLogData
bnet::EventLog::RequestHandle
bnet_EventLog_CollectLogDataBatch(unsigned category, const bnet::EventLog::BatchRange &messages) {
  using namespace bnet::EventLog;
  if (!bnet_g_bnet->features.isEnabled(14)) {
    logEventError(DAT_143050500);
    return RequestHandle();
  }
  if (messages.count > 100) {
    logEventError(DAT_1430505a0);
    return RequestHandle();
  }
  if (!messages.count) {
    logEventError(DAT_143050610);
    return RequestHandle();
  }
  return FUN_14260e510(category, messages,
                       bnet_MakeCallback_3(ResponseCallback::OnResponse()).context());
}
}   // namespace f4m_14260dd70

// @f4 0x14260e610
// ?GenerateSignature@?A0xf7e204e1@EventLog@bnet@@YA?AV?$FixedString@$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@3@PEBD0@Z
namespace f4m_14260e620 {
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
void bnet_Logger_Log_2(int32_t level, const char* fmt, const char* text);
bool bnet_ConversionUtil_EncodeToBase64(const char* input, size_t inputLen, EncodedDigestString* output);

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectErrorDataFile
{
// src: PDB 1.10.155 0x14260e620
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
        bnet_Logger_Log_2(1, "Hex digest: %s", hexDigest.data);
    }

    EncodedDigestString result;
    bnet_ConversionUtil_EncodeToBase64(hexDigest.data, hexDigest.length, &result);
    return result;
}
}
}
}
}   // namespace f4m_14260e620

// @f4 0x14260edb0
// ?Set@?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_14260edc0 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void detail_FixedString_Append_4(void* self, const char* src, size_t len) throw(...);
size_t impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void detail_FixedString_resize(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_3(int level, const char* fmt, ...);
}

struct FixedStringBase_14260edc0 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_14260edc0() : heap(0), cap(0) {}
    ~FixedStringBase_14260edc0() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_14260edc0 : FixedStringBase_14260edc0 {
    size_t len;
    char inlineBuf[2000];
    FixedStringTmp_14260edc0(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        detail_FixedString_Append_4(this, s, n);
    }
    ~FixedStringTmp_14260edc0() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_14260edc0 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_14260edc0(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_14260edc0::AssignChar_14260edc0(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_14260edc0 tmp(src, srcLen);
    size_t req = impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        detail_FixedString_resize(this, req);
        if (impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_14260edc0

// @f4 0x14260ef90
// ?Set@?$FixedWString@$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_14260efa0 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void detail_FixedString_Append_5(void* self, const char* src, size_t len) throw(...);
size_t impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void detail_FixedString_resize_2(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_3(int level, const char* fmt, ...);
}

struct FixedStringBase_14260efa0 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_14260efa0() : heap(0), cap(0) {}
    ~FixedStringBase_14260efa0() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_14260efa0 : FixedStringBase_14260efa0 {
    size_t len;
    char inlineBuf[160];
    FixedStringTmp_14260efa0(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        detail_FixedString_Append_5(this, s, n);
    }
    ~FixedStringTmp_14260efa0() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_14260efa0 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_14260efa0(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_14260efa0::AssignChar_14260efa0(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_14260efa0 tmp(src, srcLen);
    size_t req = impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        detail_FixedString_resize_2(this, req);
        if (impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_3(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_14260efa0

// @f4 0x14260f160
// ?SetEndpoint@CollectLogRequest@?A0xf7e204e1@EventLog@bnet@@QEAAXPEBD@Z
namespace f4m_14260f170 {
extern void (*DAT_1465a34c0)(void*);
size_t impl_StringUtil_CodePointLength(const char* text);

namespace bnet {
class Request {
public:
    char* begin;
    char* end;
    char* capacityEnd;
    size_t length;
    char inlineText[4000];
    unsigned char uiUnknownFC0;
    char delimiter;

    const char* c_str() const {
        const char* text = begin;
        if (capacityEnd == text)
            text = inlineText;
        return text;
    }
    ~Request() {
        if (begin)
            DAT_1465a34c0(begin);
    }
};
Request MakeCollectLogDataRequest(const char* logData);
}

class FixedWString_14260edc0 {
public:
    FixedWString_14260edc0& operator=(const char* text) {
        AssignChar_14260edc0(text, impl_StringUtil_CodePointLength(text) + 1);
        return *this;
    }
    void AssignChar_14260edc0(const char* text, size_t count);
};

namespace bnet {
namespace EventLog {
namespace {
class CollectLogRequest {
public:
    char unk[0x22668];
    FixedWString_14260edc0 destination;
    void AssignLogData(const char* logData);
};
}
}
}

// src: PC_PDB_2019 0x14260f170
void bnet::EventLog::CollectLogRequest::AssignLogData(const char* logData)
{
    destination = bnet::MakeCollectLogDataRequest(logData).c_str();
}
}   // namespace f4m_14260f170
