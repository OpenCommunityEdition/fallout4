#include "f4_common.h"
#include <new>

// @f4 0x14265e6f0
// ??0CheckEmailRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265e700 {
// src: RTTI (??_7CheckEmailRequest@bnet@@6B@; an HttpRequest<...> over BaseHttpRequest). Builds the request URL
// into a temporary, hands it to the HttpRequest base (request kind 1), then fills the request.

namespace bnet
{
    class Session;
    class ResendVerificationCallback;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14265e9e0(const char* apAccount);

    class BaseHttpRequest;
    class HttpRequestResendVerification_FUN_14264c750;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<...>> (its own name is not in the symbol map)
    class __declspec(novtable) HttpRequestResendVerification_FUN_14264c750 : public BaseHttpRequest
    {
    public:
        HttpRequestResendVerification_FUN_14264c750(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const ResendVerificationCallback& akCallback, bool abFlag);
    };

    class CheckEmailRequest : public HttpRequestResendVerification_FUN_14264c750
    {
    public:
        CheckEmailRequest(const Session* apSession, const char* apAccount,
            const ResendVerificationCallback& akCallback);
        virtual ~CheckEmailRequest();
    };

    CheckEmailRequest::CheckEmailRequest(const Session* apSession, const char* apAccount,
        const ResendVerificationCallback& akCallback) :
        HttpRequestResendVerification_FUN_14264c750(1, apSession, FUN_14265e9e0(apAccount).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    }
}
}   // namespace f4m_14265e700
