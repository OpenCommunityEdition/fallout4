#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>

// @f4 0x1426d6050
// ?AddCommonHeaders@CdpUtil@bnet@@SAXAEAVBaseHttpRequest@2@AEBVGlobalInfo@2@W4Platform@2@@Z
namespace f4m_1426d6060 {
void bnet_BaseHttpRequest_AddContentType(void*, const char*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddHeader(void*, const char*, const char*);
void bnet_BaseHttpRequest_AddHeader_2(void*, const char*, const char*);
void bnet_BaseHttpRequest_AddHeader_3(void*, const char*, const char*);

void bnet_CdpUtil_AddCommonHeaders(void* apArg1)
{
    bnet_BaseHttpRequest_AddFingerprint(apArg1);
    bnet_BaseHttpRequest_AddHeader(apArg1, "x", "U");
    bnet_BaseHttpRequest_AddHeader_2(apArg1, "x", "0");
    bnet_BaseHttpRequest_AddHeader_2(apArg1, "x", "0");
    bnet_BaseHttpRequest_AddContentType(apArg1, "application/json");
    bnet_BaseHttpRequest_AddHeader_3(apArg1, "x", "W");
}
}   // namespace f4m_1426d6060
