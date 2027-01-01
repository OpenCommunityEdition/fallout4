#include "f4_common.h"


// @f4 0x1426c2f40
// ??0BeamUserCredentialsAuthenticationRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBD1W4Platform@1@AEBV?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c2f50 {
extern void (*DAT_1465a34c0)(void* apMemory);   // memory free hook

int RemapCodes8And11(int aiCode);
const char* bnet_LanguageEnumToString(int aiLanguage);      // language code to text
int bnet_GlobalInfo_GetLanguage(void* apSession);             // session language code
bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(void* apSession);            // session has a format
const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(void* apSession);     // session format text

// bnet fixed string with 4000 inline characters (layout like std::vector<char> + size + storage).
struct DynFixedString_142684670
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4000];   // inline text, used while no heap block is held

    ~DynFixedString_142684670()
    {
        if (pFirst)
        {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }

    const char* c_str() const { return pEnd != pFirst ? pFirst : aStorage; }
};

namespace bnet
{
    // Request description returned by MakeRequestWithPathSegment: the url text first
    // (Append caps the inline text at 3999 characters), then values the constructor sets.
    class Request
    {
    public:
        DynFixedString_142684670 kUrl;
        bool bUnknownFC0;        // meaning unknown (the constructor clears it)
        char cUnknownFC1;        // meaning unknown (the constructor sets ';')
        uint64_t uiUnknownFC8;   // meaning unknown

        const char* c_str() const { return kUrl.c_str(); }
    };

    Request MakeRequestWithPathSegment(const char* apPath, const char* apSegment);

    class BeamAuthResult;
    class HttpResponseInfo;
    template<class T> class UniquePtr;
    template<class Status, class Info> class Callback;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];   // inline elements used until the container grows
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    // Layout as in the other bnet request functions.
    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0;   // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170;   // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198;   // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8;   // meaning unknown
        const void* context;
        bool uiUnknown215C8;   // meaning unknown
        bool uiUnknown215C9;   // meaning unknown
        int64_t deadline;
    };

    typedef FixedStorage<char, 4096> JsonText;

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        JsonText json;   // request body, written by the JSON helpers
    };

    // Base named by RTTI: HttpRequest<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo> >.
    class BeamAuthenticationRequest : public HttpRequest<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo> >
    {
    public:
        BeamAuthenticationRequest(void* apSession, void* apUrl, void* apCallback);
        virtual ~BeamAuthenticationRequest();
    };
}

void impl_JsonBuilder_ObjectBegin(bnet::JsonText* apJson);                                          // open object
void impl_JsonBuilder_AddKeyValue(bnet::JsonText* apJson, const char* apKey, const char* apValue);  // write string member
void impl_JsonBuilder_ObjectEnd(bnet::JsonText* apJson);                                          // close object

extern const char* DAT_1438bc618;   // url path of the user credentials login
void bnet_BaseHttpRequest_AddPlatform(bnet::BeamAuthenticationRequest* apRequest);   // add the platform header

namespace bnet
{
    class BeamUserCredentialsAuthenticationRequest : public BeamAuthenticationRequest
    {
    public:
        BeamUserCredentialsAuthenticationRequest(void* apSession, const char* apUserName, const char* apPassword,
                                                 int aiUnknown, void* apCallback);
        virtual ~BeamUserCredentialsAuthenticationRequest();
    };

    // src: RTTI BeamUserCredentialsAuthenticationRequest@bnet (vtable set in this constructor).
    // aiUnknown: the callers pass a 32-bit value; this constructor does not use it.
    BeamUserCredentialsAuthenticationRequest::BeamUserCredentialsAuthenticationRequest(
        void* apSession, const char* apUserName, const char* apPassword, int aiUnknown, void* apCallback)
        : BeamAuthenticationRequest(apSession, (void*)MakeRequestWithPathSegment(DAT_1438bc618, apUserName).c_str(),
                                    apCallback)
    {
        bnet_BaseHttpRequest_AddPlatform(this);
        impl_JsonBuilder_ObjectBegin(&json);
        impl_JsonBuilder_AddKeyValue(&json, "password", apPassword);
        impl_JsonBuilder_AddKeyValue(&json, "language", bnet_LanguageEnumToString(RemapCodes8And11(bnet_GlobalInfo_GetLanguage(apSession))));
        if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(apSession))
            impl_JsonBuilder_AddKeyValue(&json, "format", bnet_GlobalInfo_GetDefaultLegalDocumentFormat(apSession));
        impl_JsonBuilder_ObjectEnd(&json);
    }
}
}   // namespace f4m_1426c2f50
