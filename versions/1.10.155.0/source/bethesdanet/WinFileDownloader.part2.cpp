#include "f4_common.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x14261fcd0
// ?DoStart@FileDownloader@bnet@@MEAAXXZ
namespace f4m_14261fce0 {
// src: reasoned names for the WinHTTP request arguments.
typedef void* HttpHandle;
typedef void (__stdcall *HttpStatusCallback)(HttpHandle, uintptr_t, unsigned long, void*, unsigned long);

extern "C" {
__declspec(dllimport) HttpHandle __stdcall WinHttpOpenRequest(
    HttpHandle connection, const wchar_t* verb, const wchar_t* objectName,
    const wchar_t* version, const wchar_t* referrer, const wchar_t** acceptTypes,
    unsigned long flags);
__declspec(dllimport) HttpStatusCallback __stdcall WinHttpSetStatusCallback(
    HttpHandle request, HttpStatusCallback callback, unsigned long notifications, uintptr_t reserved);
__declspec(dllimport) int __stdcall WinHttpSetTimeouts(
    HttpHandle request, int resolveTimeout, int connectTimeout, int sendTimeout, int receiveTimeout);
__declspec(dllimport) int __stdcall WinHttpSetOption(
    HttpHandle request, unsigned long option, void* value, unsigned long size);
__declspec(dllimport) int __stdcall WinHttpSendRequest(
    HttpHandle request, const wchar_t* headers, unsigned long headersLength, void* data,
    unsigned long dataLength, unsigned long totalLength, uintptr_t context);

void __stdcall bnet_FileDownloader_StatusCallback(HttpHandle, uintptr_t, unsigned long, void*, unsigned long);
size_t impl_StringUtil_CodePointLength(const wchar_t* text);
int impl_StringUtil_Compare(const char* text, const char* prefix, size_t prefixLength);
void bnet_Logger_Log(int level, const wchar_t* format, ...);
struct DownloadError { int64_t code; }; // src: reasoned
DownloadError bnet_WindowsToSDKError_GetLastError();
bool bnet_GlobalInfo_IsSslCertificateIgnored(bool* settings);
}

extern void (*DAT_1465a34c0)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char* bnet_ConnectionInfo_HTTPS_PREFIX;
extern int bnet_ConnectionInfo_HTTPS_PREFIX_SIZE;
extern const char DAT_142c4bb83[];
extern const wchar_t DAT_143052638[];
extern const wchar_t DAT_143052670[];

// src: reasoned names for string storage and its inline character buffer.
template <class Char, size_t Capacity>
struct DownloadStringBuffer {
    Char* allocated;
    Char* writePosition;
    Char* end;
    size_t length;
    Char characters[Capacity];

    void Release() {
        if (allocated) {
            DAT_1465a34c0(allocated);
            allocated = 0;
            writePosition = 0;
            end = 0;
        }
    }

    const Char* GetText() const {
        return static_cast<size_t>(end - allocated) > 0 ? allocated : characters;
    }
};

template <class Char, size_t Capacity>
struct DownloadString : DownloadStringBuffer<Char, Capacity> {
    ~DownloadString() {
        this->Release();
    }
};

struct FixedString_142620720 : DownloadStringBuffer<char, 256> {
    explicit FixedString_142620720(const wchar_t* text) {
        allocated = 0;
        end = 0;
        length = 0;
        characters[0] = 0;
        writePosition = allocated;
        AssignWChar_142620720(text, impl_StringUtil_CodePointLength(text) + 1);
    }

    ~FixedString_142620720() {
        Release();
    }

    void AssignWChar_142620720(const wchar_t* text, size_t count);
};

namespace bnet {

struct DownloadEndpoint;
extern "C" void ConnectionInfo_Server_ctor(DownloadEndpoint* endpoint);
extern "C" void bnet_ConnectionInfo_SetServer(const char* url, unsigned short port, const char* defaultPath,
                             DownloadEndpoint* endpoint);

// src: reasoned names for the parsed URL and connection parameters.
struct DownloadEndpoint {
    DownloadStringBuffer<wchar_t, 128> host;
    DownloadStringBuffer<wchar_t, 128> authority;
    unsigned short port;
    bool secure;
    unsigned int flags;
    DownloadStringBuffer<char, 2048> resource;
    size_t resourceLength;

    DownloadEndpoint() {
        ConnectionInfo_Server_ctor(this);
    }

    ~DownloadEndpoint() {
        resource.Release();
        authority.Release();
        host.Release();
    }
};

// src: reasoned names for the WinHTTP handles and request state.
struct DownloadConnection {
    HttpHandle session;
    HttpHandle connection;
    bool secure;
    HttpHandle request;
    HttpHandle previousRequest;
    bool started;
    long completed;
    long sent;
    long stopped;
    uintptr_t statusContext;
};

extern "C" DownloadError bnet_HttpConnection_Connect(DownloadConnection* connection, DownloadEndpoint* endpoint,
                                 uintptr_t* statusContext);

class FileDownloader;
extern "C" void bnet_Job_DoStart(FileDownloader* downloader);
extern "C" void bnet_FileDownloader_AbortRequest(FileDownloader* downloader);

// src: RTTI
class FileDownloader {
public:
    virtual ~FileDownloader();
    virtual void bnet_FileDownloader_DoStart();
    virtual void Pause(); // src: reasoned
    virtual void Cancel(); // src: reasoned
    virtual void ReportError(int64_t error); // src: reasoned

private:
    // src: reasoned names for the downloader's job and URL state.
    std::aligned_storage<0x160, 8>::type jobState;
    DownloadString<wchar_t, 256> url;
    std::aligned_storage<0x18, 8>::type urlState;
    void* server;
    std::aligned_storage<0x18, 8>::type serverState;
    long state;
    DownloadConnection http;
};

// Starts the request for the download URL. The original name is unknown.
void FileDownloader::bnet_FileDownloader_DoStart() {
    bnet_Job_DoStart(this);
    http.started = true;

    const long currentState = _InterlockedOr(&state, 0);
    if (currentState == 2) {
        return;
    }
    if (!server) {
        _InterlockedExchange(&http.stopped, 1);
        return;
    }

    DownloadEndpoint endpoint;
    int port = 80;
    const wchar_t* urlText = url.GetText();
    FixedString_142620720 requestUrl(urlText);
    if (impl_StringUtil_Compare(requestUrl.GetText(), bnet_ConnectionInfo_HTTPS_PREFIX, bnet_ConnectionInfo_HTTPS_PREFIX_SIZE) == 0) {
        port = 443;
    }
    bnet_ConnectionInfo_SetServer(requestUrl.GetText(), static_cast<unsigned short>(port), DAT_142c4bb83, &endpoint);

    DownloadError error = bnet_HttpConnection_Connect(&http, &endpoint, &http.statusContext);
    if (error.code) {
        ReportError(error.code);
        return;
    }

    size_t objectOffset = endpoint.host.length + 1;
    const size_t prefixLength = endpoint.secure ? 8 : 7; // "https://" or "http://"
    objectOffset += prefixLength;
    unsigned long requestFlags = 0;
    if (http.secure) {
        requestFlags = 0x800000;
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1) {
        bnet_Logger_Log(2, DAT_143052638, url.GetText());
    }

    http.request = WinHttpOpenRequest(http.connection, DAT_143052670, url.GetText() + objectOffset,
                                     0, 0, 0, requestFlags);
    if (!http.request) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        return;
    }
    if (WinHttpSetStatusCallback(http.request, bnet_FileDownloader_StatusCallback, 0xffffffff, 0) ==
        reinterpret_cast<HttpStatusCallback>(static_cast<intptr_t>(-1))) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        bnet_FileDownloader_AbortRequest(this);
        return;
    }
    if (!WinHttpSetTimeouts(http.request, -1, -1, -1, -1)) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        return;
    }

    bool settings;
    if (bnet_GlobalInfo_IsSslCertificateIgnored(&settings)) {
        unsigned long securityFlags = 0x3300;
        WinHttpSetOption(http.request, 31, &securityFlags, sizeof(securityFlags));
    }
    unsigned long secureProtocols = 0xa80;
    WinHttpSetOption(http.request, 84, &secureProtocols, sizeof(secureProtocols));

    if (!WinHttpSendRequest(http.request, 0, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(this))) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        return;
    }
    if (http.request) {
        _InterlockedExchange(&http.sent, 1);
    }
}

} // namespace bnet
}   // namespace f4m_14261fce0

// @f4 0x142620710
// ?Set@?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAXPEB_W_K@Z
namespace f4m_142620720 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void detail_FixedString_Append(void* self, const wchar_t* src, size_t len) throw(...);
size_t impl_StringUtil_WCharToChar(char* dst, size_t dstCap, const wchar_t* src, size_t srcLen) throw(...);
void detail_FixedString_resize(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_2(int level, const char* fmt, ...);
}

struct FixedWStringBase_142620720 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    FixedWStringBase_142620720() : heap(0), cap(0) {}
    ~FixedWStringBase_142620720() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};

struct FixedWStringTmp_142620720 : FixedWStringBase_142620720 {
    size_t len;
    wchar_t inlineBuf[256];

    FixedWStringTmp_142620720(const wchar_t* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        detail_FixedString_Append(this, s, n);
    }
    ~FixedWStringTmp_142620720() {}
    const wchar_t* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedString_142620720 {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[1];

    char* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignWChar_142620720(const wchar_t* src, size_t srcLen);
};

// Converts a wide-character string to UTF-8 and assigns it into this fixed-buffer string.
// src: reasoned name
void FixedString_142620720::AssignWChar_142620720(const wchar_t* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedWStringTmp_142620720 tmp(src, srcLen);
    size_t req = impl_StringUtil_WCharToChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_2(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
            } else {
                bnet_Logger_Log_2(5, "FixedString Error: StringUtil::WCharToChar() count failed");
            }
        }
    } else {
        detail_FixedString_resize(this, req);
        if (impl_StringUtil_WCharToChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_2(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
                } else {
                    bnet_Logger_Log_2(5, "FixedString Error: StringUtil::WCharToChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_142620720
