#include "f4_common.h"
#include <intrin.h>

// @f4 0x142655e20
// ??0AddFingerprintRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142655e30 {
extern const char DAT_1430501f8[];                 // "application/json"
extern unsigned __int64 DAT_1438b98c8;
extern void (__cdecl *DAT_1465a34c0)(void* pBuffer);

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

template <int N>
struct FixedString
{
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];

    const char* c_str() const { return m_dynamicBuffer.m_pCapacityEnd == m_dynamicBuffer.m_pData ? m_buffer : m_dynamicBuffer.m_pData; }
};

struct Url
{
    ~Url()
    {
        if (m_url.m_dynamicBuffer.m_pData) {
            DAT_1465a34c0(m_url.m_dynamicBuffer.m_pData);
            m_url.m_dynamicBuffer.m_pData = 0;
            m_url.m_dynamicBuffer.m_pEnd = 0;
            m_url.m_dynamicBuffer.m_pCapacityEnd = 0;
        }
    }

    FixedString<4000> m_url;
    bool m_queryStarted;
    char m_querySeparator;
};

extern "C" unsigned __int64 bnet_User_GetId(void* user);
Url bnet_AccountUtil_GenerateAddFingerprintUrl(const char* path, unsigned __int64 id);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
void bnet_BaseHttpRequest_AddContentType(void* self, const char* contentType);
void bnet_BaseHttpRequest_AddFingerprint(void* self);


struct HttpRequest_FUN_14260aed0
{
    HttpRequest_FUN_14260aed0(int kind, void* session, const char* url, int flags, void* callback, bool flag);
    virtual ~HttpRequest_FUN_14260aed0();
};

struct AddFingerprintRequest : HttpRequest_FUN_14260aed0
{
    // bnet::AddFingerprintRequest::AddFingerprintRequest  // src: PDB 1.10.155
    AddFingerprintRequest(void* arg2, void* user, void* callback);
    virtual ~AddFingerprintRequest();
};

AddFingerprintRequest::AddFingerprintRequest(void* arg2, void* user, void* callback)
    : HttpRequest_FUN_14260aed0(1, arg2, bnet_AccountUtil_GenerateAddFingerprintUrl((const char*)DAT_1438b98c8, bnet_User_GetId(user)).m_url.c_str(), 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);
}
}   // namespace f4m_142655e30
