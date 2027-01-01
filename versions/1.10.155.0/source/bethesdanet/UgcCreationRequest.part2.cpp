#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x14262b520
// ??$AddKeyValue@_N@JsonBuilder@_impl@bnet@@QEAAXPEBD_N@Z
namespace f4m_14262b530 {
extern void (*DAT_1465a34c0)(void*);

struct Result_14262b530
{
    void* data;
    uint8_t unk08[0x08];
    void* bufferPtr;
    uint8_t unk18[0x08];
    uint8_t buffer[0x710];
    void* Get() const { void* v = data; if (bufferPtr == v) v = (void*)buffer; return v; }
    ~Result_14262b530() { if (data) DAT_1465a34c0(data); }
};

void impl_JsonBuilder_AddSeparator(void* object, void* data);
void impl_JsonBuilder_AddKey(void* object, void* data);
Result_14262b530 detail_ToValue_ctor(uint8_t flag);
void detail_FixedString_Append(void* object, void* value);

void impl_JsonBuilder_AddKeyValue(void* object, void* data, uint8_t flag)
{
    impl_JsonBuilder_AddSeparator(object, data);
    impl_JsonBuilder_AddKey(object, data);

    detail_FixedString_Append(object, detail_ToValue_ctor(flag).Get());
}
}   // namespace f4m_14262b530

// @f4 0x14262b880
// ??$Push@PEBD@JsonBuilder@_impl@bnet@@QEAAXPEBD@Z
namespace f4m_14262b890 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
    void impl_JsonBuilder_AddSeparator(void* ctx);
}

struct FixedString1800 {
    char* data;
    char* end;
    char* alloc;
    size_t size;
    char buf[1800];

    ~FixedString1800() {
        if (data) {
            DAT_1465a34c0(data);
        }
    }
    const char* c_str() const {
        return (alloc == data) ? buf : data;
    }
};

FixedString1800 detail_ToValue_ctor_2(const void* key);
void detail_FixedString_Append(void* ctx, const char* path);

// src: reasoned name 0x14262b890
void BnetFetchByKey(void* ctx, const void* key)
{
    impl_JsonBuilder_AddSeparator(ctx);
    detail_FixedString_Append(ctx, detail_ToValue_ctor_2(key).c_str());
}
}   // namespace f4m_14262b890

// @f4 0x14262bf30
// ??0UgcCreationRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@AEBVUgcCreationInfo@1@AEBV?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_14262bf40 {
struct CbBase_14262bcb0 {};
extern const void *bnet_UgcCreationRequest_ENDPOINT;
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern void (*DAT_1465a34c0)(void *);
extern const char DAT_1430383c0[], DAT_1430543d0[];
extern void bnet_Logger_Log(int logLevel, char const *format, ...);
extern char const *bnet_PlatformEnumToString(int platform);
extern int bnet_GetCurrentPlatform();
extern void bnet_Logger_Log_2(int severity, const char *format, ...);
extern size_t impl_StringUtil_CodePointLength(const char *text);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U> &) {}
    T *allocate(size_t count);
    void deallocate(T *p, size_t) { DAT_1465a34c0(p); }
};

template<unsigned N, bool Grow = true, bool Warn = true> class FixedString {
public:
    std::vector<char, StdAllocator<char> > m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    bool hasHeapStorage() const { return m_dynamicBuffer.capacity() > 0; }
    const char *data() const { return hasHeapStorage() ? m_dynamicBuffer.data() : m_buffer; }
};

template<class T, unsigned N> class FixedVector : private std::vector<T, StdAllocator<T> > {
    typedef std::vector<T, StdAllocator<T> > Base;
public:
    size_t m_size;
    unsigned char m_buffer[sizeof(T) * N];
    const T *buffer() const { return reinterpret_cast<const T *>(m_buffer); }
    const T *begin() const { return !Base::empty() ? Base::data() : buffer(); }
    const T *end() const { return !Base::empty() ? Base::data() + m_size : buffer() + m_size; }
};
}

template<class T, bool Copyable = true> struct Optional {
    T m_data;
    bool m_hasData;
};

using _impl::FixedString;
using _impl::FixedVector;
enum Platform { Android, XboxOne, PlayStation4, Windows, IOS, Linux, BNet, NintendoNetwork };
class UgcCreationInfo {
public:
    FixedString<128> m_title;
    FixedString<512, true, false> m_description;
    bool m_notesSet;
    FixedString<256> m_notes;
    FixedVector<FixedString<64>, 40> m_categories;
    bool m_langSet;
    FixedString<50> m_lang;
    bool m_productNameSet;
    FixedString<128> m_productName;
    FixedVector<Platform, 10> m_platforms;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    FixedVector<FixedString<32>, 16> m_requiredDlcs;
    Optional<bool> m_wip, m_cc_isCreationClubContent, m_isBundle;
    FixedString<96> m_cc_authorEmail;
};

namespace _impl {
namespace _detail {
class ToValue {
    FixedString<1800, true, false> m_str;
public:
    explicit ToValue(char *text);
    const char *data() const { return m_str.data(); }
};
}
class JsonBuilder {
    FixedString<4096> m_json;
    enum Mode { Object, Array };
    struct LevelData { Mode mode; bool needSeparator; };
    FixedVector<LevelData, 6> m_editionStack;
public:
    void AddSeparator();
};
}
}

using bnet::_impl::JsonBuilder;
using bnet::_impl::_detail::ToValue;

// Boolean conversion constructs a temporary in the caller and returns its address.
extern ToValue detail_ToValue_ctor(bool value);
extern void impl_JsonBuilder_AddKeyValue_2(JsonBuilder *json, const char *key, const char *value);
extern void impl_JsonBuilder_ArrayBegin(JsonBuilder *json, const char *key);
extern void impl_JsonBuilder_Push(JsonBuilder *json, const char *value);
extern void impl_JsonBuilder_ArrayEnd(JsonBuilder *json);
extern void detail_FixedString_Append_2(JsonBuilder *json, const char *value, size_t size);
extern void impl_JsonBuilder_AddKey(JsonBuilder *json, const char *key);
extern void impl_JsonBuilder_ObjectEnd(JsonBuilder *json);

inline bool LogWarnings() {
    return bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0;
}

class JsonWriter : public JsonBuilder {
public:
    void BeginObject();
    void Append(const char *text) {
        if (!text) {
            if (LogWarnings())
                bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
            return;
        }
        detail_FixedString_Append_2(this, text, impl_StringUtil_CodePointLength(text));
    }

    void Write(const char *value) {
        AddSeparator();
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, const char *value) {
        AddSeparator();
        impl_JsonBuilder_AddKey(this, key);
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, bool value) {
        AddSeparator();
        impl_JsonBuilder_AddKey(this, key);
        Append(detail_ToValue_ctor(value).data());
    }
};

extern void bnet_BaseHttpRequest_AddBNETKey(void *request);
extern void bnet_BaseHttpRequest_AddFingerprint(void *request);
extern void bnet_BaseHttpRequest_AddUserToken(void *request, const void *auth, bool enabled);
extern void bnet_BaseHttpRequest_AddContentType(void *request, const char *contentType);

namespace bnet {
class User;
class GlobalInfo;
class UgcCreationResult;
class HttpResponseInfo;
template<class T> class UniquePtr;
template<class T, class Info> class Callback : public CbBase_14262bcb0 {};
typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> CreationCallback;
template<class CallbackType> class HttpRequest {
public:
    // The base receives a reference to the callback after the method argument.
    HttpRequest(unsigned kind, const void *context, const void *endpoint, unsigned method,
                const CbBase_14262bcb0 &callback, bool retry);
    virtual ~HttpRequest();
    char requestState[0x215d0];
    JsonWriter json;
};
typedef HttpRequest<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> > CreationRequest;

class UgcCreationRequest : public CreationRequest {
public:
    UgcCreationRequest(const User &user, const GlobalInfo &context, const UgcCreationInfo &info,
                       const CreationCallback &callback);
    virtual ~UgcCreationRequest();
};

inline const char *PlatformName(Platform platform) {
    switch (platform) {
    case Android: return "ANDROID";
    case XboxOne: return "XB1";
    case PlayStation4: return "PS4";
    case Windows: return "WINDOWS";
    case IOS: return "iOS";
    case Linux: return "LINUX";
    case BNet: return "BNET";
    case NintendoNetwork: return "NINTENDONETWORK";
    default: return "";
    }
}

// src: PDB 1.10.155
UgcCreationRequest::UgcCreationRequest(const User &user, const GlobalInfo &context,
                                       const UgcCreationInfo &info, const CreationCallback &callback)
    : CreationRequest(6, &context, bnet_UgcCreationRequest_ENDPOINT, 1, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, &user, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    json.BeginObject();
    impl_JsonBuilder_AddKeyValue_2(&json, "title", info.m_title.data());
    impl_JsonBuilder_AddKeyValue_2(&json, "description", info.m_description.data());
    if (info.m_notesSet)
        impl_JsonBuilder_AddKeyValue_2(&json, "notes", info.m_notes.data());
    if (info.m_langSet)
        impl_JsonBuilder_AddKeyValue_2(&json, "lang", info.m_lang.data());
    if (info.m_productNameSet)
        impl_JsonBuilder_AddKeyValue_2(&json, "product_name", info.m_productName.data());
    if (info.m_categories.m_size) {
        impl_JsonBuilder_ArrayBegin(&json, "categories");
        for (const auto &category : info.m_categories)
            impl_JsonBuilder_Push(&json, category.data());
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_platforms.m_size) {
        impl_JsonBuilder_ArrayBegin(&json, "platforms");
        for (Platform platform : info.m_platforms)
            json.Write(PlatformName(platform));
    } else {
        impl_JsonBuilder_ArrayBegin(&json, "platforms");
        impl_JsonBuilder_Push(&json, bnet_PlatformEnumToString(bnet_GetCurrentPlatform()));
        if (LogWarnings())
            bnet_Logger_Log_2(4, DAT_1430543d0);
    }
    impl_JsonBuilder_ArrayEnd(&json);
    if (info.m_requiredMods.m_size) {
        impl_JsonBuilder_ArrayBegin(&json, "required_mods");
        for (const auto &mod : info.m_requiredMods)
            json.Write(mod.data());
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_requiredDlcs.m_size) {
        impl_JsonBuilder_ArrayBegin(&json, "required_dlc");
        for (const auto &dlc : info.m_requiredDlcs)
            json.Write(dlc.data());
        impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_wip.m_hasData)
        json.Write("wip", info.m_wip.m_data);
    if (info.m_cc_isCreationClubContent.m_hasData) {
        const bool isCreation = info.m_cc_isCreationClubContent.m_data;
        json.Write("cc_mod", isCreation);
        if (isCreation && info.m_cc_authorEmail.m_length > 0)
            json.Write("author_email", info.m_cc_authorEmail.data());
    } else {
        json.Write("cc_mod", false);
    }
    if (info.m_isBundle.m_hasData)
        json.Write("bundle", info.m_isBundle.m_data);
    impl_JsonBuilder_ObjectEnd(&json);
}
}
}   // namespace f4m_14262bf40

// @f4 0x14262cc40
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14262cc50 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_3(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14262cc50 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14262cc50() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14262cc50 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14262cc50() : ptr(0), len(0) {}
    ~NetStringBase_14262cc50() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14262cc50 : NetStringBase_14262cc50 {
    wchar_t buf[48];

    NetString48_14262cc50(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_3(this, s, l);
    }
    ~NetString48_14262cc50() {}
};

NetString2000_14262cc50 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14262cc50& name, const NetString2000_14262cc50& val);

struct HttpRequest_14262cc50 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14262cc50::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14262cc50(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14262cc50

// @f4 0x14262cd20
// ?ApplyResponse@UgcCreationRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14262cd30 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

typedef _impl::_detail::FixedString<char, 10, 1, 1, _impl::StdAllocator<char> > DocumentId;
// A profile string: a string with room for 0x40 characters, freed by the profile.
struct ProfileString {
    ProfileString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x40];
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Unescapes the text.
    DocumentId bnet_JsonSubString_str() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode bnet_ElementNode_GetNode(const char* apName, const ElementNode** appChild) const;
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

    ~UniquePtr() throw()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

struct UserProfile;

}  // namespace bnet

// Frees the profile's strings (UserProfile's destructor).
void Ugc_CreationClubAuthorData_dtor(bnet::UserProfile* apProfile);

namespace bnet {

// A user's profile.  src: layout from the code
struct UserProfile {
    ~UserProfile() throw() { Ugc_CreationClubAuthorData_dtor(this); }

    ProfileString kFirstName;   // 000
    ProfileString kLastName;    // 060
    ProfileString kUsername;    // 0c0
    int iCountry;               // 120
};

}  // namespace bnet

// A copy of a profile (the SDK's out-of-line copy constructor).
struct Unknown14262cd30ProfileCopy_FUN_14262bdc0 : bnet::UserProfile {
    Unknown14262cd30ProfileCopy_FUN_14262bdc0(const bnet::UserProfile& arOther);
};

// A value that may be unset.
template <class T>
struct Unknown14262cd30Optional {
    explicit Unknown14262cd30Optional(const T& arValue) : bSet(true)
    {
        void* pStorage = auiStorage;
        new (pStorage) Unknown14262cd30ProfileCopy_FUN_14262bdc0(arValue);
    }

    uint64_t auiStorage[sizeof(T) / 8];     // 000
    bool bSet;                              // 128
};

typedef bnet::_impl::TextBuffer<0x200> Unknown14262cd30ErrorText;

// Reads a user profile: names, username and country.
void bnet_UgcConverter_ConvertCreationClubAuthorData(const bnet::ElementNode* apRoot, bnet::UserProfile* apProfile, bnet::BNetError* apError,
    Unknown14262cd30ErrorText* apErrorText);

// The reply's data: the entitlement, the document and its author.
struct Unknown14262cd30Reply {
    Unknown14262cd30Reply(const int& aiEntitlement, bnet::DocumentId&& arDocument, const bnet::UserProfile& arAuthor)
        : iEntitlement(aiEntitlement), kDocument(static_cast<bnet::DocumentId&&>(arDocument)), kAuthor(arAuthor) {}

    int iEntitlement;                                       // 000
    bnet::DocumentId kDocument;                             // 008
    Unknown14262cd30Optional<bnet::UserProfile> kAuthor;    // 038
};

// Makes the reply's data on the SDK's heap.
__forceinline Unknown14262cd30Reply* NewReply(const int& aiEntitlement, bnet::DocumentId&& arDocument, const bnet::UserProfile& arAuthor)
{
    return new (impl_Memory_s_allocator(sizeof(Unknown14262cd30Reply)))
        Unknown14262cd30Reply(aiEntitlement, static_cast<bnet::DocumentId&&>(arDocument), arAuthor);
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown14262cd30Reply> impl_UniquePtrFactory_Create(Unknown14262cd30Reply* apReply);

// Where a request's reply goes.
struct Unknown14262cd30Callback {
    // Stores the reply's data.
    void bnet_Callback_SetData(bnet::UniquePtr<Unknown14262cd30Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown14262cd30Result {
    ~Unknown14262cd30Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_14262d180::OnHttpError)
struct HttpResp_14262d180 {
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
Unknown14262cd30Result impl_UniquePtrFactory_StaticCast(Unknown14262cd30Callback** appCallback);

// The reply's element names and their "not found" messages.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_143054468[];
extern const char DAT_143054478[];
extern const char DAT_1430544a0[];
extern const char DAT_1430544b0[];
extern const char DAT_142d1f764[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_14262d180::OnHttpError)
class ReqHandler_14262d180 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown14262cd30Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_14262d180* apResp);

    // Handles the entitlement reply.
    Unknown14262cd30Result bnet_UgcCreationRequest_ApplyResponse(HttpResp_14262d180* apResp);

    char acData[0x22640];
    Unknown14262cd30Callback* m_pCallback;      // 22648
};

// Handles the entitlement reply: reports HTTP errors, reads the entitlement, the document and its optional author
// and hands them over.
// src: reasoned from the code (bnet SDK request handler)
Unknown14262cd30Result ReqHandler_14262d180::bnet_UgcCreationRequest_ApplyResponse(HttpResp_14262d180* apResp)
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
    int iEntitlement;
    if (pResponse->bnet_ElementNode_GetInteger(DAT_143054468, &iEntitlement) != bnet::ElementNode::kOK) {
        SetError(DAT_143054478);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::StringRef kDocument;
    if (pResponse->bnet_ElementNode_GetString(DAT_1430544a0, &kDocument) != bnet::ElementNode::kOK) {
        SetError(DAT_1430544b0);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UserProfile kAuthor;
    {
        const bnet::ElementNode* pAuthor;
        if (pResponse->bnet_ElementNode_GetNode(DAT_142d1f764, &pAuthor) == bnet::ElementNode::kOK) {
            bnet::BNetError eError;
            Unknown14262cd30ErrorText kErrorText;
            bnet_UgcConverter_ConvertCreationClubAuthorData(pAuthor, &kAuthor, &eError, &kErrorText);
            if (eError != bnet::BNET_OK) {
                SetError(kErrorText.m_acBuffer);
                return MakeResult(eError);
            }
        }
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->bnet_Callback_SetData(impl_UniquePtrFactory_Create(NewReply(iEntitlement, kDocument.bnet_JsonSubString_str(), kAuthor)));
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_14262cd30

// @f4 0x14262d170
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14262d180 {
struct FixedStr_14262d180;
extern "C" void detail_FixedString_Append_4(FixedStr_14262d180* dst, const char* src, size_t len);

struct FixedStr_14262d180 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262d180& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_4(this, o.buf, o.len);
    }
};

struct RawBody_14262d180 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262d180 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262d180 msg;
    FixedStr_14262d180 detail;
};

struct ResultObj_14262d180 {
    uint8_t pad[0x30];
    ErrorBlock_14262d180 err;
};

struct HttpResp_14262d180 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262d180 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262d180* result;

    void OnHttpError(HttpResp_14262d180* resp);
};

extern "C" RawBody_14262d180* bnet_HttpResponse_GetErrorMessage(HttpResp_14262d180* resp, RawBody_14262d180* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14262d180* body, FixedStr_14262d180* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14262d180* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262d180::OnHttpError(HttpResp_14262d180* resp) {
    RawBody_14262d180 rawBody;
    RawBody_14262d180* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14262d180 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14262d180 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262d180* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262d180* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_4(dm, err.msg.buf, mlen);

    FixedStr_14262d180* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_4(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14262d180*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262d180*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262d180
