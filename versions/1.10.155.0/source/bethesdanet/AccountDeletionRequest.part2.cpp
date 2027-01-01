#include "f4_common.h"
#include <intrin.h>

// @f4 0x142655b50
// ??0AccountDeletionRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142655b60 {
extern void* DAT_14305acf8[];
extern void (*DAT_1465a34c0)(void*);
extern const char* DAT_1438b9888;

namespace bnet {

struct PathBuffer {
    char* begin;
    char* end;
    char* capacity;
    char pad[8];
    char inlineData[0xfb0];
    const char* c_str() const { return capacity == begin ? inlineData : begin; }
    ~PathBuffer()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

const void* bnet_User_GetId(const void* account);
PathBuffer bnet_AccountUtil_GenerateDeletionUrl(const char* format, const void* arg);

namespace bnet_HttpRequest_ctor {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
    void bnet_BaseHttpRequest_AddUserToken(const void* account);
};

}

struct AccountDeletionRequest : bnet_HttpRequest_ctor::Request {
    AccountDeletionRequest(const void* host, const void* account, const void* extra);
};

// src: RTTI
AccountDeletionRequest::AccountDeletionRequest(const void* host, const void* account, const void* extra)
    : Request(1, host, bnet_AccountUtil_GenerateDeletionUrl(DAT_1438b9888, bnet_User_GetId(account)).c_str(), 3, extra, false)
{
    *reinterpret_cast<void***>(this) = DAT_14305acf8;
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken(account);
}

}
}   // namespace f4m_142655b60
