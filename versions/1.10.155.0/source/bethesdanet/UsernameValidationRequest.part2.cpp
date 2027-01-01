#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14265cb60
// ??0UsernameValidationRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265cb70 {
extern "C" void(__cdecl* DAT_1465a34c0)(void* pBuffer);
extern "C" const char* DAT_1438b9fc0;
extern const void* const DAT_14305c308[];

namespace bnet {

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

struct UrlString
{
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    ~UrlString()
    {
        if (m_dynamicBuffer.m_pData != nullptr) {
            DAT_1465a34c0(m_dynamicBuffer.m_pData);
            m_dynamicBuffer.m_pData = nullptr;
            m_dynamicBuffer.m_pEnd = nullptr;
            m_dynamicBuffer.m_pCapacityEnd = nullptr;
        }
    }
};

struct Url
{
    UrlString m_url;
    bool m_queryStarted;
    char m_querySeparator;

    const char* c_str() const
    {
        return m_url.m_dynamicBuffer.m_pCapacityEnd == m_url.m_dynamicBuffer.m_pData ? m_url.m_buffer
                                                                                     : m_url.m_dynamicBuffer.m_pData;
    }
};

Url bnet_AccountUtil_GenerateAuthUrl(const char* pServerUrl);

struct GlobalInfo;
struct HttpResponseInfo;
template <class T, class U>
struct Callback;

void bnet_HttpRequest_ctor(void* self, int server, const GlobalInfo& info, const char* pUrl, int method,
                   Callback<bool, HttpResponseInfo>& callback, bool deferred);
void bnet_HttpRequest_dtor(void* self);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
void bnet_BaseHttpRequest_AddFingerprint(void* self);

struct HttpRequestBase
{
    void* m_pVTable;

    HttpRequestBase(int server, const GlobalInfo& info, const char* pUrl, int method,
                    Callback<bool, HttpResponseInfo>& callback, bool deferred)
    {
        bnet_HttpRequest_ctor(this, server, info, pUrl, method, callback, deferred);
    }
    ~HttpRequestBase() { bnet_HttpRequest_dtor(this); }
};

class UsernameValidationRequest : public HttpRequestBase
{
public:
    UsernameValidationRequest(const GlobalInfo& info, const char* pUsername, Callback<bool, HttpResponseInfo>& callback);
};

// src: PC_PDB_2019 0x14265cb70
UsernameValidationRequest::UsernameValidationRequest(const GlobalInfo& info, const char* pUsername,
                                                     Callback<bool, HttpResponseInfo>& callback)
    : HttpRequestBase(1, info, bnet_AccountUtil_GenerateAuthUrl(DAT_1438b9fc0).c_str(), 0, callback, false)
{
    m_pVTable = (void*)DAT_14305c308;
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
}

}  // namespace bnet
}   // namespace f4m_14265cb70
