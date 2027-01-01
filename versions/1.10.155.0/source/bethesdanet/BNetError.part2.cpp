#include "f4_common.h"
#include <vector>
#include <stdarg.h>
#include <cstdarg>
#include <stdint.h>

// @f4 0x142677580
// ?CodeToHttpErrorCategory@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142677590 {
enum ResultClass {
    Success,
    TransportFailure,
    RequestFailure,
    HttpFailure
};

enum HttpErrorGroup {
    General,
    ClientError,
    ServerError
};

static inline unsigned __int64 makeResult(ResultClass category, HttpErrorGroup group, unsigned detail) {
    return (static_cast<unsigned __int64>(category) << 48) |
           (static_cast<unsigned>(group) << 16) | detail;
}

// src: REASONED from HTTP status codes and their encoded return categories
unsigned __int64 ClassifyHttpResult(int status, int transportResult) {
    switch (transportResult) {
    case -102: return makeResult(TransportFailure, General, 10);
    case -101: return makeResult(TransportFailure, General, 9);
    }

    switch (status) {
    case 400: return makeResult(HttpFailure, ClientError, 0);
    case 401: return makeResult(HttpFailure, ClientError, 1);
    case 403: return makeResult(HttpFailure, ClientError, 3);
    case 404: return makeResult(RequestFailure, General, 5);
    case 405: return makeResult(HttpFailure, ClientError, 5);
    case 406: return makeResult(HttpFailure, ClientError, 6);
    case 407: return makeResult(HttpFailure, ClientError, 7);
    case 408: return makeResult(HttpFailure, ClientError, 8);
    case 409: return makeResult(HttpFailure, ClientError, 9);
    case 429: return makeResult(HttpFailure, ClientError, 29);
    case 431: return makeResult(HttpFailure, ClientError, 31);
    case 500: return makeResult(HttpFailure, ServerError, 0);
    case 501: return makeResult(HttpFailure, ServerError, 1);
    case 502: return makeResult(HttpFailure, ServerError, 2);
    case 503: return makeResult(HttpFailure, ServerError, 3);
    case 504: return makeResult(HttpFailure, ServerError, 4);
    case 599: return makeResult(HttpFailure, ServerError, 99);
    }
    switch (status / 100) {
    case 2: return makeResult(Success, General, 0);
    case 4: return makeResult(RequestFailure, General, 0);
    case 5: return makeResult(RequestFailure, General, 1);
    default: return makeResult(TransportFailure, General, 0);
    }
}
}   // namespace f4m_142677590

// @f4 0x1426777f0
// ?IsFriendCodeError@bnet@@YA_NW4BNetError@1@@Z
namespace f4m_142677800 {
bool bnet_IsFriendCodeError(uint64_t arg1)
{
    return (0xfff7000000000000ULL + arg1) <= 0xffffffffffffULL;
}
}   // namespace f4m_142677800

// @f4 0x142677810
// ?IsFriendCodeSuccess@bnet@@YA_NW4BNetError@1@@Z
namespace f4m_142677820 {
// Reports whether the value lies in one small tag range.  src: reasoned name
bool bnet_IsFriendCodeSuccess(uint64_t value)
{
    return value - 1 > 0x9fffffffffffeull && value < 0xa000000000007ull;
}
}   // namespace f4m_142677820

// @f4 0x142677840
// ?StatusCodeToBeamError@bnet@@YA?AW4BNetError@1@HH@Z
namespace f4m_142677850 {
extern "C" uint64_t FUN_1426779a0(uint32_t a);
extern "C" uint64_t FUN_142677580(uint32_t a, uint32_t b);

extern "C" uint64_t bnet_StatusCodeToBeamError(uint32_t a, uint32_t b)
{
    uint64_t r = FUN_1426779a0(a);
    if (r == 0x1000000000000ULL) {
        if (a == 0xcb) {
            return r;
        }
        return FUN_142677580(a, b);
    }
    return r;
}
}   // namespace f4m_142677850

// @f4 0x142677890
// ?StatusCodeToCdpError@bnet@@YA?AW4BNetError@1@HHW4CdpRequestType@1@@Z
namespace f4m_1426778a0 {
// src: reasoned name (HttpStatusToResult). Battle.net HTTP layer: maps an HTTP status (203, 400, 401, 403, 404) and the request kind to a
// result code (category 0xC in the top bits); every other combination is handed to the generic mapper.

unsigned __int64 FUN_142677580(int aHttpStatus, int aContext);

unsigned __int64 HttpStatusToResult(int aHttpStatus, int aContext, int aRequestKind)
{
    switch (aHttpStatus)
    {
    case 203:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0x2000000000000ULL;
        case 1:
            return 0xC000000000007ULL;
        }
        break;
    case 400:
        switch (aRequestKind)
        {
        case 0:
            return 0xC000000000000ULL;
        case 1:
            return 0xC000000000004ULL;
        case 2:
            return 0xC000000000008ULL;
        case 3:
            return 0xC000000000009ULL;
        }
        break;
    case 401:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0xC000000000001ULL;
        case 1:
            return 0xC000000000005ULL;
        }
        break;
    case 403:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0xC000000000002ULL;
        case 1:
            return 0xC000000000006ULL;
        }
        break;
    case 404:
        return 0xC000000000003ULL;
    }
    return FUN_142677580(aHttpStatus, aContext);
}
}   // namespace f4m_1426778a0

// @f4 0x142677990
// ?StatusCodeToCustomHttpRequestError@bnet@@YA?AW4BNetError@1@HH@Z
namespace f4m_1426779a0 {
unsigned __int64 __cdecl ClassifyHttpResult(int result, int code);

// src: reasoned tail-call wrapper for ClassifyHttpResult at 0x142677590
unsigned __int64 __cdecl ClassifyHttpResultThunk(int result, int code)
{
    return ClassifyHttpResult(result, code);
}
}   // namespace f4m_1426779a0

// @f4 0x1426779a0
// ?StatusCodeToGlobalBeamError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_1426779b0 {
struct ServiceErrorMapper {
    uint64_t FUN_1426779a0(int error);
};

uint64_t ServiceErrorMapper::FUN_1426779a0(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 200:
        case 20000:
        case 20100: result = 0; break;
        case 6001: result = (uint64_t(4) << 48) | 49; break;
        case 20302: result = (uint64_t(4) << 48) | 2; break;
        case 20301: result = (uint64_t(4) << 48) | 1; break;
        case 20300: result = (uint64_t(4) << 48) | 0; break;
        case 40000: result = (uint64_t(4) << 48) | 3; break;
        case 40001: result = (uint64_t(4) << 48) | 4; break;
        case 40002: result = (uint64_t(4) << 48) | 5; break;
        case 40003: result = (uint64_t(4) << 48) | 6; break;
        case 40004: result = (uint64_t(4) << 48) | 7; break;
        case 40005: result = (uint64_t(4) << 48) | 8; break;
        case 40100: result = (uint64_t(4) << 48) | 9; break;
        case 40101: result = (uint64_t(4) << 48) | 10; break;
        case 40103: result = (uint64_t(4) << 48) | 11; break;
        case 40104: result = (uint64_t(4) << 48) | 12; break;
        case 40105: result = (uint64_t(4) << 48) | 13; break;
        case 40106: result = (uint64_t(4) << 48) | 14; break;
        case 40107: result = (uint64_t(4) << 48) | 15; break;
        case 40108: result = (uint64_t(4) << 48) | 16; break;
        case 40109: result = (uint64_t(4) << 48) | 17; break;
        case 40110: result = (uint64_t(4) << 48) | 18; break;
        case 40111: result = (uint64_t(4) << 48) | 19; break;
        case 40112: result = (uint64_t(4) << 48) | 20; break;
        case 40113: result = (uint64_t(4) << 48) | 21; break;
        case 40114: result = (uint64_t(4) << 48) | 22; break;
        case 40300: result = (uint64_t(4) << 48) | 23; break;
        case 40500: result = (uint64_t(4) << 48) | 28; break;
        case 40402: result = (uint64_t(4) << 48) | 27; break;
        case 404:
        case 40401: result = (uint64_t(4) << 48) | 26; break;
        case 40400: result = (uint64_t(4) << 48) | 25; break;
        case 40301: result = (uint64_t(4) << 48) | 24; break;
        case 40900: result = (uint64_t(4) << 48) | 29; break;
        case 40929: result = (uint64_t(5) << 48) | 21; break;
        case 40901: result = (uint64_t(4) << 48) | 30; break;
        case 40910: result = (uint64_t(4) << 48) | 31; break;
        case 40911: result = (uint64_t(4) << 48) | 32; break;
        case 40912: result = (uint64_t(4) << 48) | 33; break;
        case 40913: result = (uint64_t(4) << 48) | 34; break;
        case 40914: result = (uint64_t(4) << 48) | 35; break;
        case 40915: result = (uint64_t(4) << 48) | 36; break;
        case 40916: result = (uint64_t(4) << 48) | 37; break;
        case 40917: result = (uint64_t(4) << 48) | 38; break;
        case 40918: result = (uint64_t(4) << 48) | 39; break;
        case 40919: result = (uint64_t(4) << 48) | 40; break;
        case 40920: result = (uint64_t(4) << 48) | 41; break;
        case 41200: result = (uint64_t(4) << 48) | 42; break;
        case 50001: result = (uint64_t(4) << 48) | 47; break;
        case 50000: result = (uint64_t(4) << 48) | 46; break;
        case 42900: result = (uint64_t(4) << 48) | 45; break;
        case 42202: result = (uint64_t(4) << 48) | 44; break;
        case 42201: result = (uint64_t(4) << 48) | 43; break;
        }
    }
    return result;
}
}   // namespace f4m_1426779b0

// @f4 0x142677ed0
// ?StatusCodeToGlobalCloudSaveError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142677ee0 {
uint64_t FUN_142677ed0(void* unusedContext, int32_t code) {
    uint64_t result = 0x0001000000000000ULL;
    if (code != 0) {
        switch (code) {
        case 0x4269:
            result = 0x000b000000000001ULL;
            break;
        case 0x426a:
            result = 0x000b000000000002ULL;
            break;
        case 0x426b:
            result = 0x000b000000000003ULL;
            break;
        case 0x42cd:
            result = 0x000b000000000004ULL;
            break;
        case 0x42ce:
        case 0x4334:
        case 0x4397:
            result = 0x000b000000000005ULL;
            break;
        case 0x42cf:
            result = 0x000b000000000006ULL;
            break;
        case 0x42d0:
            result = 0x000b000000000007ULL;
            break;
        case 0x42d1:
        case 0x4332:
        case 0x4396:
            result = 0x000b000000000008ULL;
            break;
        case 0x42d2:
        case 0x4331:
        case 0x4395:
            result = 0x000b000000000009ULL;
            break;
        case 0x4333:
            result = 0x000b00000000000aULL;
            break;
        default:
            break;
        }
    }
    return result;
}
}   // namespace f4m_142677ee0

// @f4 0x1426780c0
// ?StatusCodeToGlobalEntitlementError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_1426780d0 {
struct InternetErrorMapper {
    uint64_t FUN_1426780c0(int error);
};

uint64_t InternetErrorMapper::FUN_1426780c0(int error) {
    const uint64_t internetError = uint64_t(6) << 48;
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 12000: result = internetError | 0; break;
        case 12001: result = internetError | 1; break;
        case 12002: result = internetError | 2; break;
        case 12003: result = internetError | 3; break;
        case 12004: result = internetError | 4; break;
        case 12005: result = internetError | 5; break;
        case 12006: result = internetError | 6; break;
        case 12007: result = internetError | 7; break;
        case 12008: result = internetError | 8; break;
        case 12009: result = internetError | 9; break;
        case 12010: result = internetError | 10; break;
        case 12011: result = internetError | 11; break;
        case 12012: result = internetError | 12; break;
        case 12013: result = internetError | 13; break;
        case 12014: result = internetError | 14; break;
        case 12015: result = internetError | 15; break;
        case 12016: result = internetError | 16; break;
        case 12017: result = internetError | 17; break;
        case 12018: result = internetError | 18; break;
        case 12019: result = internetError | 19; break;
        case 12020: result = internetError | 20; break;
        case 12021: result = internetError | 21; break;
        case 12022: result = internetError | 22; break;
        case 12023: result = internetError | 23; break;
        case 12024: result = internetError | 24; break;
        case 12025: result = internetError | 25; break;
        case 12026: result = internetError | 26; break;
        case 12027: result = internetError | 27; break;
        case 12028: result = internetError | 28; break;
        case 12029: result = internetError | 29; break;
        case 12030: result = internetError | 30; break;
        case 12031: result = internetError | 31; break;
        case 12032: result = internetError | 32; break;
        case 12033: result = internetError | 33; break;
        case 12034: result = internetError | 34; break;
        case 12035: result = internetError | 35; break;
        case 12036: result = internetError | 36; break;
        case 12037: result = internetError | 37; break;
        case 12038: result = internetError | 38; break;
        case 12039: result = internetError | 39; break;
        case 12040: result = internetError | 40; break;
        case 12041: result = internetError | 41; break;
        case 12042: result = internetError | 42; break;
        case 12043: result = internetError | 43; break;
        case 12044: result = internetError | 44; break;
        case 12045: result = internetError | 45; break;
        case 12046: result = internetError | 26; break;
        case 12047: result = internetError | 46; break;
        case 12048: result = internetError | 47; break;
        case 12049: result = internetError | 48; break;
        case 12050: result = internetError | 49; break;
        case 12051: result = internetError | 50; break;
        case 12052: result = internetError | 51; break;
        case 12053: result = internetError | 52; break;
        case 12054: result = internetError | 53; break;
        case 12055: result = internetError | 54; break;
        case 12056: result = internetError | 55; break;
        case 12057: result = internetError | 56; break;
        case 12058: result = internetError | 57; break;
        case 12059: result = internetError | 58; break;
        case 12060: result = internetError | 59; break;
        case 12061: result = internetError | 60; break;
        case 12062: result = internetError | 61; break;
        case 12063: result = internetError | 62; break;
        case 12064: result = internetError | 63; break;
        case 12065: result = internetError | 64; break;
        case 12066: result = internetError | 65; break;
        case 12067: result = internetError | 66; break;
        case 12068: result = internetError | 67; break;
        case 12069: result = internetError | 68; break;
        case 12070: result = internetError | 69; break;
        case 12071: result = internetError | 70; break;
        case 12072: result = internetError | 71; break;
        case 12073: result = internetError | 72; break;
        case 12074: result = internetError | 73; break;
        case 12075: result = internetError | 74; break;
        case 12076: result = internetError | 75; break;
        case 12077: result = internetError | 76; break;
        case 12078: result = internetError | 77; break;
        case 12079: result = internetError | 78; break;
        case 12080: result = internetError | 79; break;
        case 12081: result = internetError | 80; break;
        case 12082: result = internetError | 81; break;
        case 12083: result = internetError | 82; break;
        case 12084: result = internetError | 83; break;
        }
    }
    return result;
}
}   // namespace f4m_1426780d0

// @f4 0x1426786f0
// ?StatusCodeToGlobalFriendsError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142678700 {
struct ServiceErrorMapper {
    uint64_t FUN_1426786f0(int error);
};

uint64_t ServiceErrorMapper::FUN_1426786f0(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 15000: result = (uint64_t(9) << 48) | 0; break;
        case 15001: result = (uint64_t(9) << 48) | 1; break;
        case 15002: result = (uint64_t(9) << 48) | 2; break;
        case 15003: result = (uint64_t(9) << 48) | 3; break;
        case 15004: result = (uint64_t(9) << 48) | 4; break;
        case 15005: result = (uint64_t(9) << 48) | 5; break;
        case 15006: result = (uint64_t(9) << 48) | 6; break;
        case 15007: result = (uint64_t(9) << 48) | 7; break;
        case 15008: result = (uint64_t(9) << 48) | 8; break;
        case 15009: result = (uint64_t(9) << 48) | 9; break;
        case 15010: result = (uint64_t(9) << 48) | 10; break;
        case 15011: result = (uint64_t(9) << 48) | 11; break;
        case 15012: result = (uint64_t(9) << 48) | 12; break;
        case 15013: result = (uint64_t(9) << 48) | 13; break;
        case 15014: result = (uint64_t(9) << 48) | 14; break;
        case 15015: result = (uint64_t(9) << 48) | 15; break;
        case 15016: result = (uint64_t(9) << 48) | 16; break;
        case 15017: result = (uint64_t(9) << 48) | 17; break;
        case 15018: result = (uint64_t(9) << 48) | 18; break;
        case 15019: result = (uint64_t(9) << 48) | 19; break;
        case 15020: result = (uint64_t(9) << 48) | 20; break;
        case 15021: result = (uint64_t(9) << 48) | 21; break;
        case 15022: result = (uint64_t(9) << 48) | 22; break;
        case 15023: result = (uint64_t(9) << 48) | 23; break;
        case 15024: result = (uint64_t(9) << 48) | 24; break;
        case 15025: result = (uint64_t(9) << 48) | 25; break;
        case 15027: result = (uint64_t(9) << 48) | 26; break;
        case 15028: result = (uint64_t(9) << 48) | 27; break;
        case 15029: result = (uint64_t(9) << 48) | 28; break;
        case 15030: result = (uint64_t(9) << 48) | 29; break;
        case 15031: result = (uint64_t(9) << 48) | 30; break;
        case 15032: result = (uint64_t(9) << 48) | 31; break;
        case 15033: result = (uint64_t(9) << 48) | 32; break;
        case 15034: result = (uint64_t(9) << 48) | 33; break;
        case 15035: result = (uint64_t(9) << 48) | 34; break;
        case 15036: result = (uint64_t(9) << 48) | 35; break;
        case 15037: result = (uint64_t(9) << 48) | 36; break;
        case 15038: result = (uint64_t(9) << 48) | 37; break;
        case 15039: result = (uint64_t(9) << 48) | 38; break;
        case 15041: result = (uint64_t(9) << 48) | 39; break;
        case 15042: result = (uint64_t(9) << 48) | 40; break;
        case 15043: result = (uint64_t(9) << 48) | 41; break;
        case 15045: result = (uint64_t(9) << 48) | 42; break;
        case 15046: result = (uint64_t(9) << 48) | 43; break;
        case 15047: result = (uint64_t(9) << 48) | 44; break;
        case 15048: result = (uint64_t(9) << 48) | 45; break;
        case 15049: result = (uint64_t(9) << 48) | 46; break;
        case 15050: result = (uint64_t(9) << 48) | 47; break;
        case 15051: result = (uint64_t(9) << 48) | 48; break;
        case 15052: result = (uint64_t(9) << 48) | 49; break;
        case 15053: result = (uint64_t(9) << 48) | 50; break;
        case 15054: result = (uint64_t(9) << 48) | 51; break;
        case 15055: result = (uint64_t(9) << 48) | 52; break;
        case 15056: result = (uint64_t(9) << 48) | 53; break;
        case 15057: result = (uint64_t(9) << 48) | 54; break;
        case 15058: result = (uint64_t(9) << 48) | 55; break;
        case 15059: result = (uint64_t(9) << 48) | 56; break;
        case 15060: result = (uint64_t(9) << 48) | 57; break;
        case 15061:
        case 15062: result = (uint64_t(9) << 48) | 58; break;
        case 15063: result = (uint64_t(9) << 48) | 59; break;
        case 15064: result = (uint64_t(9) << 48) | 60; break;
        case 15065: result = (uint64_t(9) << 48) | 61; break;
        case 15066: result = (uint64_t(9) << 48) | 62; break;
        case 15067: result = (uint64_t(9) << 48) | 63; break;
        case 15068: result = (uint64_t(9) << 48) | 64; break;
        case 15082: result = (uint64_t(9) << 48) | 65; break;
        case 16001:
        case 16002:
        case 16003:
        case 16004:
        case 16005:
        case 16006:
        case 16008:
        case 16011: result = (uint64_t(10) << 48) | 1; break;
        case 16009: result = (uint64_t(10) << 48) | 3; break;
        case 16010: result = (uint64_t(10) << 48) | 4; break;
        case 16012: result = (uint64_t(10) << 48) | 5; break;
        case 16013: result = (uint64_t(10) << 48) | 6; break;
        }
    }
    return result;
}
}   // namespace f4m_142678700

// @f4 0x142678cb0
// ?StatusCodeToGlobalNotificationError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142678cc0 {
extern "C" uint64_t FUN_142678cb0(uint32_t input, uint32_t comparison)
{
    uint64_t result = 0x1000000000000ULL;

    if (comparison == 0x4650)
    {
        result = 0;
    }

    return result;
}
}   // namespace f4m_142678cc0

// @f4 0x142678cd0
// ?StatusCodeToGlobalPresenceError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142678ce0 {
// src: reasoned from disassembly
uint64_t FUN_142678cd0(int unused, int32_t code) {
    if (code) {
        switch (code) {
        case 0x4a3c:
            return 0xd000000000000ULL;
        case 0x4aa5:
            return 0xd000000000001ULL;
        case 0x4aa7:
            return 0xd000000000002ULL;
        case 0x4aa8:
            return 0xd000000000003ULL;
        case 0x4aaa:
            return 0xd000000000004ULL;
        case 0x4e21:
            return 0ULL;
        }
    }
    return 0x1000000000000ULL;
}
}   // namespace f4m_142678ce0

// @f4 0x142678d50
// ?StatusCodeToGlobalUgcError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142678d60 {
struct ServiceErrorMapper {
    uint64_t FUN_142678d50(int error);
};

uint64_t ServiceErrorMapper::FUN_142678d50(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 5007: result = (uint64_t(7) << 48) | 0; break;
        case 5008: result = (uint64_t(7) << 48) | 1; break;
        case 5009: result = (uint64_t(7) << 48) | 2; break;
        case 5050: result = (uint64_t(7) << 48) | 3; break;
        case 5051: result = (uint64_t(7) << 48) | 4; break;
        case 5052: result = (uint64_t(7) << 48) | 5; break;
        case 5054:
        case 5056: result = (uint64_t(7) << 48) | 6; break;
        case 5055: result = (uint64_t(7) << 48) | 7; break;
        case 5058: result = (uint64_t(7) << 48) | 8; break;
        case 5059: result = (uint64_t(7) << 48) | 9; break;
        case 5060: result = (uint64_t(7) << 48) | 10; break;
        case 5061: result = (uint64_t(7) << 48) | 11; break;
        case 5062: result = (uint64_t(7) << 48) | 12; break;
        case 13001:
        case 13007:
        case 13013:
        case 13017:
        case 13020: result = (uint64_t(7) << 48) | 14; break;
        case 13002: result = (uint64_t(7) << 48) | 15; break;
        case 13004:
        case 13010: result = (uint64_t(7) << 48) | 16; break;
        case 13005:
        case 13008:
        case 13037: result = (uint64_t(7) << 48) | 17; break;
        case 13011:
        case 13021:
        case 13024:
        case 13029:
        case 13033: result = (uint64_t(7) << 48) | 18; break;
        case 13014:
        case 13018: result = (uint64_t(7) << 48) | 19; break;
        case 13015: result = (uint64_t(7) << 48) | 20; break;
        case 13019: result = (uint64_t(7) << 48) | 21; break;
        case 13023: result = (uint64_t(7) << 48) | 22; break;
        case 13025:
        case 13030: result = (uint64_t(7) << 48) | 23; break;
        case 13026: result = (uint64_t(7) << 48) | 24; break;
        case 13028: result = (uint64_t(7) << 48) | 25; break;
        case 13032: result = (uint64_t(7) << 48) | 26; break;
        case 13034: result = (uint64_t(7) << 48) | 27; break;
        case 13036: result = (uint64_t(7) << 48) | 28; break;
        case 13039: result = (uint64_t(7) << 48) | 29; break;
        case 13040: result = (uint64_t(7) << 48) | 30; break;
        case 13042: result = (uint64_t(7) << 48) | 31; break;
        case 13043: result = (uint64_t(7) << 48) | 32; break;
        case 13044: result = (uint64_t(7) << 48) | 33; break;
        case 13045: result = (uint64_t(7) << 48) | 34; break;
        case 13046: result = (uint64_t(7) << 48) | 35; break;
        case 13047: result = (uint64_t(7) << 48) | 36; break;
        case 13048: result = (uint64_t(7) << 48) | 37; break;
        case 13049: result = (uint64_t(7) << 48) | 38; break;
        case 13050: result = (uint64_t(7) << 48) | 39; break;
        case 13051: result = (uint64_t(7) << 48) | 40; break;
        case 13052: result = (uint64_t(7) << 48) | 41; break;
        case 13053: result = (uint64_t(7) << 48) | 42; break;
        case 13054: result = (uint64_t(7) << 48) | 43; break;
        case 13055: result = (uint64_t(7) << 48) | 44; break;
        case 13056: result = (uint64_t(7) << 48) | 45; break;
        case 13057: result = (uint64_t(7) << 48) | 46; break;
        case 13058: result = (uint64_t(7) << 48) | 47; break;
        case 13061: result = (uint64_t(7) << 48) | 48; break;
        case 13062: result = (uint64_t(7) << 48) | 49; break;
        case 13063: result = (uint64_t(7) << 48) | 50; break;
        case 13064: result = (uint64_t(7) << 48) | 51; break;
        case 13065: result = (uint64_t(7) << 48) | 52; break;
        case 13066: result = (uint64_t(7) << 48) | 53; break;
        case 13067: result = (uint64_t(7) << 48) | 54; break;
        case 13068: result = (uint64_t(7) << 48) | 55; break;
        case 13069: result = (uint64_t(7) << 48) | 56; break;
        case 13070: result = (uint64_t(7) << 48) | 57; break;
        case 13071: result = (uint64_t(7) << 48) | 58; break;
        case 13072: result = (uint64_t(7) << 48) | 59; break;
        case 13073: result = (uint64_t(7) << 48) | 60; break;
        case 13074: result = (uint64_t(7) << 48) | 61; break;
        case 13075: result = (uint64_t(7) << 48) | 62; break;
        case 13076: result = (uint64_t(7) << 48) | 63; break;
        case 13077: result = (uint64_t(7) << 48) | 64; break;
        case 13078: result = (uint64_t(7) << 48) | 65; break;
        case 13079: result = (uint64_t(7) << 48) | 66; break;
        case 13080: result = (uint64_t(7) << 48) | 67; break;
        case 13081: result = (uint64_t(7) << 48) | 68; break;
        case 13082: result = (uint64_t(7) << 48) | 69; break;
        case 13083: result = (uint64_t(7) << 48) | 70; break;
        case 13084: result = (uint64_t(7) << 48) | 71; break;
        case 13085: result = (uint64_t(7) << 48) | 72; break;
        case 13086: result = (uint64_t(7) << 48) | 73; break;
        case 13087: result = (uint64_t(7) << 48) | 74; break;
        case 13088: result = (uint64_t(7) << 48) | 75; break;
        case 13089: result = (uint64_t(7) << 48) | 76; break;
        case 13090: result = (uint64_t(7) << 48) | 77; break;
        case 13091: result = (uint64_t(7) << 48) | 78; break;
        case 13092: result = (uint64_t(7) << 48) | 79; break;
        case 13093: result = (uint64_t(7) << 48) | 80; break;
        case 13094: result = (uint64_t(7) << 48) | 81; break;
        case 13095: result = (uint64_t(7) << 48) | 82; break;
        case 13096: result = (uint64_t(7) << 48) | 83; break;
        case 13097: result = (uint64_t(7) << 48) | 84; break;
        case 13098: result = (uint64_t(7) << 48) | 85; break;
        case 13101: result = (uint64_t(7) << 48) | 86; break;
        case 13102: result = (uint64_t(7) << 48) | 87; break;
        case 13103: result = (uint64_t(7) << 48) | 88; break;
        case 13106: result = (uint64_t(7) << 48) | 89; break;
        case 13500: result = (uint64_t(7) << 48) | 90; break;
        case 13000:
        case 13003:
        case 13006:
        case 13009:
        case 13012:
        case 13016:
        case 13022:
        case 13027:
        case 13031:
        case 13035:
        case 13038:
        case 13041:
        case 13501: result = (uint64_t(7) << 48) | 13; break;
        case 13502: result = (uint64_t(7) << 48) | 91; break;
        case 13503: result = (uint64_t(7) << 48) | 92; break;
        case 13504: result = (uint64_t(7) << 48) | 93; break;
        case 13563: result = (uint64_t(7) << 48) | 94; break;
        case 13567: result = (uint64_t(7) << 48) | 95; break;
        case 13568: result = (uint64_t(7) << 48) | 96; break;
        case 13569: result = (uint64_t(7) << 48) | 97; break;
        case 13571: result = (uint64_t(7) << 48) | 98; break;
        case 13572: result = (uint64_t(7) << 48) | 99; break;
        case 13573: result = (uint64_t(7) << 48) | 100; break;
        case 13574: result = (uint64_t(7) << 48) | 101; break;
        case 14034: result = (uint64_t(7) << 48) | 102; break;
        }
    }
    return result;
}
}   // namespace f4m_142678d60

// @f4 0x142679660
// ?StatusCodeToGlobalUslError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142679670 {
// src: PC_PDB_2019 0x142679670
unsigned long long fn_142679670(void* unused, int code) {
    unsigned long long res = 0x1000000000000ULL;
    if (code) {
        switch (code) {
        case 0x7d0: res = 0ULL; break;
        case 0xbb8: res = 0x5000000000000ULL; break;
        case 0xfa0: res = 0x5000000000001ULL; break;
        case 0x1388: res = 0x5000000000002ULL; break;
        case 0x1389: res = 0x5000000000003ULL; break;
        case 0x138c: res = 0x5000000000004ULL; break;
        case 0x138e: res = 0x5000000000005ULL; break;
        case 0x1770: res = 0x5000000000006ULL; break;
        case 0x1776: res = 0x5000000000007ULL; break;
        case 0x1777: res = 0x5000000000008ULL; break;
        case 0x2328: res = 0x5000000000009ULL; break;
        case 0x2710: res = 0x500000000000aULL; break;
        case 0x2711: res = 0x500000000000bULL; break;
        case 0x2712: res = 0x500000000000cULL; break;
        case 0x29cc: res = 0x500000000000dULL; break;
        case 0x29cd: res = 0x500000000000eULL; break;
        case 0x2af8: res = 0x500000000000fULL; break;
        case 0x36c2: res = 0x5000000000012ULL; break;
        case 0x36c6: res = 0x5000000000013ULL; break;
        case 0x36cb: res = 0x5000000000010ULL; break;
        case 0x36cc: res = 0x5000000000011ULL; break;
        case 0x36cd: res = 0x5000000000014ULL; break;
        default: break;
        }
    }
    return res;
}
}   // namespace f4m_142679670

// @f4 0x142679850
// ?StatusCodeToGlobalVCCSError@?A0x26893731@bnet@@YA?AW4BNetError@2@HH@Z
namespace f4m_142679860 {
unsigned __int64 FUN_142679850(void*, int status) {
    unsigned __int64 result = 0x1000000000000ULL;
    if (status) {
        switch (status) {
        case 19001:
        case 19002:
            result = 0xe000000000000ULL;
            break;
        case 19003:
            result = 0xe000000000001ULL;
            break;
        case 20002:
            result = 0x10000000000003ULL;
            break;
        case 20007:
            result = 0x10000000000002ULL;
            break;
        case 21001:
            result = 0xf000000000000ULL;
            break;
        case 21005:
            result = 0xf000000000001ULL;
            break;
        case 21006:
            result = 0xf000000000002ULL;
            break;
        case 21010:
            result = 0xf000000000003ULL;
            break;
        case 22001:
            result = 0x10000000000000ULL;
            break;
        case 22002:
            result = 0x10000000000001ULL;
            break;
        case 23001:
            result = 0x11000000000000ULL;
            break;
        case 23002:
            result = 0x11000000000001ULL;
            break;
        case 23003:
            result = 0x11000000000002ULL;
            break;
        case 23101:
            result = 0x11000000000003ULL;
            break;
        case 23102:
            result = 0x11000000000004ULL;
            break;
        case 23103:
            result = 0x11000000000005ULL;
            break;
        case 23104:
            result = 0x11000000000006ULL;
            break;
        case 23106:
            result = 0x11000000000007ULL;
            break;
        case 24001:
            result = 0x12000000000000ULL;
            break;
        case 24002:
            result = 0x12000000000001ULL;
            break;
        case 24003:
            result = 0x12000000000002ULL;
            break;
        case 24004:
        case 24006:
            result = 0x12000000000003ULL;
            break;
        case 24005:
            result = 0x12000000000004ULL;
            break;
        case 24007:
            result = 0x12000000000005ULL;
            break;
        case 24008:
        case 24012:
            result = 0x12000000000006ULL;
            break;
        case 24009:
            result = 0x12000000000007ULL;
            break;
        case 24010:
            result = 0x12000000000008ULL;
            break;
        case 24011:
            result = 0x12000000000009ULL;
            break;
        case 24013:
            result = 0x1200000000000aULL;
            break;
        case 24014:
            result = 0x1200000000000bULL;
            break;
        case 24015:
            result = 0x1200000000000cULL;
            break;
        }
    }
    return result;
}
}   // namespace f4m_142679860

// @f4 0x142679b30
// ?StatusCodeToGspError@bnet@@YA?AW4BNetError@1@HH@Z
namespace f4m_142679b40 {
extern "C" uint64_t FUN_142679660(int first, int second);
extern "C" uint64_t FUN_142677580(int first, int second);

namespace bnet {

enum BNetError : uint64_t {
    BNET_ERROR_SENTINEL = 0x1000000000000ULL
};

static inline BNetError MapSecondStatus(int second)
{
    switch (second) {
    case 1:
        return static_cast<BNetError>(0x24000000000002ULL);
    case 4:
        return static_cast<BNetError>(0x24000000000003ULL);
    case 13:
        return static_cast<BNetError>(0x24000000000004ULL);
    case 15:
        return static_cast<BNetError>(0x24000000000005ULL);
    default:
        return BNET_ERROR_SENTINEL;
    }
}

static inline BNetError MapHttpStatus(int first)
{
    switch (first) {
    case 401:
        return static_cast<BNetError>(0x24000000000000ULL);
    case 403:
        return static_cast<BNetError>(0x24000000000001ULL);
    case 404:
        return static_cast<BNetError>(0x24000000000006ULL);
    default:
        return BNET_ERROR_SENTINEL;
    }
}

// src: PDB 1.10.155
BNetError StatusCodeToGspError(int first, int second)
{
    BNetError r = static_cast<BNetError>(FUN_142679660(first, second));
    if (r != BNET_ERROR_SENTINEL) {
        return r;
    }
    r = MapSecondStatus(second);
    if (r != BNET_ERROR_SENTINEL) {
        return r;
    }
    r = MapHttpStatus(first);
    if (r != BNET_ERROR_SENTINEL) {
        return r;
    }
    return static_cast<BNetError>(FUN_142677580(first, second));
}

} // namespace bnet
}   // namespace f4m_142679b40

// @f4 0x142679c60
// ?StatusCodeToUslError@bnet@@YA?AW4BNetError@1@HH@Z
namespace f4m_142679c70 {
extern "C" uint64_t FUN_1426779a0(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142679660(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_1426780c0(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_1426786f0(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142677ed0(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142678d50(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142678cd0(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142677580(uint32_t a, uint32_t b);

extern "C" uint64_t bnet_StatusCodeToUslError(uint32_t a, uint32_t b)
{
    const uint64_t sentinel = 0x1000000000000ULL;
    uint64_t r;

    r = FUN_1426779a0(a, b);
    if (r != sentinel) {
        return r;
    }
    r = FUN_142679660(a, b);
    if (r != sentinel) {
        return r;
    }
    r = FUN_1426780c0(a, b);
    if (r != sentinel) {
        return r;
    }
    r = FUN_1426786f0(a, b);
    if (r != sentinel) {
        return r;
    }
    r = FUN_142677ed0(a, b);
    if (r != sentinel) {
        return r;
    }
    r = FUN_142678d50(a, b);
    if (r != sentinel) {
        return r;
    }
    if (b == 0x4650U) {
        return 0;
    }
    r = FUN_142678cd0(a, b);
    if (r != sentinel) {
        return r;
    }
    if (b == 0x186a8U || b == 0x186b2U) {
        return 0x13000000000008ULL;
    }
    return FUN_142677580(a, b);
}
}   // namespace f4m_142679c70

// @f4 0x142679d50
// ?StatusCodeToVCCSError@bnet@@YA?AW4BNetError@1@HH@Z
namespace f4m_142679d60 {
extern "C" uint64_t FUN_1426779a0(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142679660(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142679850(uint32_t a, uint32_t b);
extern "C" uint64_t FUN_142677580(uint32_t a, uint32_t b);

extern "C" uint64_t bnet_StatusCodeToVCCSError(uint32_t a, uint32_t b)
{
    const uint64_t sentinel = 0x1000000000000ULL;
    uint64_t result = FUN_1426779a0(a, b);
    if (result != sentinel) {
        return result;
    }
    result = FUN_142679660(a, b);
    if (result != sentinel) {
        return result;
    }
    result = FUN_142679850(a, b);
    if (result != sentinel) {
        return result;
    }
    return FUN_142677580(a, b);
}
}   // namespace f4m_142679d60

// @f4 0x142679db0
// ?ToString@bnet@@YAPEBDW4BNetError@1@@Z
namespace f4m_142679dc0 {
const char* bnet_ToString(uint64_t resultCode)
{
    switch (resultCode) {
    case 0x0000000000000000ull: return "Success";
    case 0x0001000000000000ull: return "Unknown";
    case 0x0001000000000001ull: return "SystemInactive";
    case 0x0001000000000002ull: return "InvalidArgument";
    case 0x0001000000000007ull: return "IntegerOverflow";
    case 0x0001000000000008ull: return "CannotUseWithBeamAuth";
    case 0x0001000000000009ull: return "ResponseStatusParseError";
    case 0x000100000000000Aull: return "ResponseHeaderParseError";
    case 0x0001000000000006ull: return "InProgress";
    case 0x0001000000000003ull: return "Internal";
    case 0x0001000000000004ull: return "InternalJsonParserError";
    case 0x0001000000000005ull: return "OutOfMemory";
    case 0x0002000000000000ull: return "ClientError";
    case 0x0002000000000005ull: return "DataNotFound";
    case 0x0002000000000006ull: return "DataInconsistency";
    case 0x0002000000000001ull: return "ServerError";
    case 0x0002000000000002ull: return "UnknownStatus";
    case 0x0002000000000003ull: return "UserExpired";
    case 0x0002000000000004ull: return "HeartbeatFailure";
    case 0x0003000000000000ull: return "InvalidURL";
    case 0x0003000000000001ull: return "UnrecognizedUrlScheme";
    case 0x0003000000000002ull: return "UnknownMethod";
    case 0x0003000000000003ull: return "UnknownAuthType";
    case 0x0003000000000004ull: return "AlreadyConnected";
    case 0x0003000000000005ull: return "CannotConnect";
    case 0x0003000000000006ull: return "Timeout";
    case 0x0003000000000007ull: return "DnsError";
    case 0x0003000000000008ull: return "Cancelled";
    case 0x0003000000000009ull: return "InvalidServerResponse";
    case 0x0003000000010000ull: return "HttpBadRequest";
    case 0x0003000000010001ull: return "NotAuthorized";
    case 0x0003000000010003ull: return "AccessForbidden";
    case 0x0003000000010005ull: return "MethodNotAllowed";
    case 0x0003000000010006ull: return "HttpNotAcceptable";
    case 0x0003000000010007ull: return "ProxyAuthenticationRequired";
    case 0x0003000000010008ull: return "RequestTimeout";
    case 0x0003000000010009ull: return "ResourceConflict";
    case 0x000300000001001Dull: return "TooManyRequests";
    case 0x0003000000020001ull: return "NotImplemented";
    case 0x0003000000020000ull: return "InternalServerError";
    case 0x000300000001001Full: return "HeaderFieldsTooLarge";
    case 0x0003000000020002ull: return "BadGateway";
    case 0x0003000000020063ull: return "NetworkConnectionTimeout";
    case 0x0003000000020004ull: return "GatewayTimeout";
    case 0x0003000000020003ull: return "ServiceUnavailable";
    case 0x0004000000000000ull: return "BeamOtpRequired";
    case 0x0004000000000001ull: return "BeamLegalDocumentAcceptanceRequired";
    case 0x0004000000000002ull: return "BeamOutsideGracePeriod";
    case 0x0004000000000003ull: return "BeamBadRequest";
    case 0x0004000000000004ull: return "BeamInvalidJson";
    case 0x0004000000000005ull: return "BeamMissingJsonParameters";
    case 0x0004000000000006ull: return "BeamRequiredDataMissing";
    case 0x0004000000000007ull: return "BeamDataMismatch";
    case 0x0004000000000008ull: return "BeamApiCommunicationError";
    case 0x0004000000000009ull: return "BeamUnauthorized";
    case 0x000400000000000Aull: return "BeamInvalidData";
    case 0x000400000000000Bull: return "BeamInvalidAccessToken";
    case 0x000400000000000Cull: return "BeamInvalidOrMissingAccessApiKey";
    case 0x000400000000000Dull: return "BeamInvalidOrMissingServerApiKey";
    case 0x000400000000000Eull: return "BeamInvalidServerApiKeyPermission";
    case 0x000400000000000Full: return "BeamNoServerApiKeyPermission";
    case 0x0004000000000010ull: return "BeamInvalidServerApiKeyForRemoteAddress";
    case 0x0004000000000011ull: return "BeamAccountIsGloballyBanned";
    case 0x0004000000000012ull: return "BeamAccountIsBannedFromProduct";
    case 0x0004000000000013ull: return "BeamAccountIsNotCoppaCompliant";
    case 0x0004000000000014ull: return "BeamIncorrectPassword";
    case 0x0004000000000015ull: return "BeamAccountisBannedFromProductWithExpiration";
    case 0x0004000000000016ull: return "BeamInvalidCredentials";
    case 0x0004000000000017ull: return "BeamForbidden";
    case 0x0004000000000018ull: return "BeamDeviceBlocked";
    case 0x0004000000000019ull: return "BeamUnknownEndpoint";
    case 0x000400000000001Aull: return "BeamObjectNotFound";
    case 0x000400000000001Bull: return "BeamUnkownAccount";
    case 0x000400000000001Cull: return "BeamMethodNotAllowed";
    case 0x000400000000001Dull: return "BeamConflict";
    case 0x000400000000001Eull: return "BeamObjectAlreadyExists";
    case 0x000400000000001Full: return "BeamUsernameAlreadyTaken";
    case 0x0004000000000020ull: return "BeamEmailAddressAlreadyTaken";
    case 0x0004000000000021ull: return "BeamInvalidUsername";
    case 0x0004000000000022ull: return "BeamInvalidPassword";
    case 0x0004000000000023ull: return "BeamInvalidEmailAddress";
    case 0x0004000000000024ull: return "BeamInvalidLegalDocumentIds";
    case 0x0004000000000025ull: return "BeamInvalidCountry";
    case 0x0004000000000026ull: return "BeamInvalidCoppaCompliant";
    case 0x0004000000000027ull: return "BeamInvalidSecretAnswer1";
    case 0x0004000000000028ull: return "BeamInvalidSecretAnswer2";
    case 0x0004000000000029ull: return "BeamInvalidLanguage";
    case 0x000400000000002Aull: return "BeamErrorVerifyingExternalAuthentication";
    case 0x000400000000002Bull: return "BeamUnprocessableEntity";
    case 0x000400000000002Cull: return "BeamInvalidObjectData";
    case 0x000400000000002Dull: return "BeamTooManyRequests";
    case 0x000400000000002Eull: return "BeamServerError";
    case 0x000400000000002Full: return "BeamOperationalError";
    case 0x0004000000000030ull: return "BeamVerificationResendFailure";
    case 0x0004000000000031ull: return "BeamInvalidRequest";
    case 0x0005000000000000ull: return "UslMaintenance";
    case 0x0005000000000001ull: return "UslServiceDisabled";
    case 0x0005000000000002ull: return "UslParameterInvalidOrMissing";
    case 0x0005000000000003ull: return "UslProfanityOrInvalidHeaderOrParameter";
    case 0x0005000000000004ull: return "UslInvalidInputReceived";
    case 0x0005000000000005ull: return "UslSyntaxErrorInJson";
    case 0x0005000000000006ull: return "UslInvalidUrl";
    case 0x0005000000000007ull: return "UslServiceRateExceeded";
    case 0x0005000000000008ull: return "UslUserRateExceeded";
    case 0x0005000000000009ull: return "UslInternalOrCommunicationError";
    case 0x000500000000000Aull: return "UslCouldNotInitializeMemcached";
    case 0x000500000000000Bull: return "UslFailedToSetStatusInMemcached";
    case 0x000500000000000Cull: return "UslFailedToGetStatusInMemcached";
    case 0x000500000000000Dull: return "UslInternalConnectionError";
    case 0x000500000000000Eull: return "UslInternalServerError";
    case 0x000500000000000Full: return "UslInvalidCaptcha";
    case 0x0005000000000010ull: return "UslUsernameAlreadyTaken";
    case 0x0005000000000011ull: return "UslEmailAlreadyTaken";
    case 0x0005000000000012ull: return "UslInvalidCredentials";
    case 0x0005000000000013ull: return "UslObjectNotFound";
    case 0x0005000000000014ull: return "UslErrorVerifyingExternalAuthentication";
    case 0x0005000000000015ull: return "UslGameAccountsLinkConflictError";
    case 0x0006000000000000ull: return "EntAccessNotAllowed";
    case 0x0006000000000001ull: return "EntEmptyResultList";
    case 0x0006000000000002ull: return "EntPublisherNotFound";
    case 0x0006000000000003ull: return "EntPublisherNull";
    case 0x0006000000000004ull: return "EntPublisherNameNotUnique";
    case 0x0006000000000005ull: return "EntPublisherNameInvalid";
    case 0x0006000000000006ull: return "EntPublisherDescriptionInvalid";
    case 0x0006000000000007ull: return "EntFranchiseNotFound";
    case 0x0006000000000008ull: return "EntFranchiseNull";
    case 0x0006000000000009ull: return "EntFranchiseAndPublisherNameCombinationNotUnique";
    case 0x000600000000000Aull: return "EntFranchiseNameInvalid";
    case 0x000600000000000Bull: return "EntFranchiseDescriptionInvalid";
    case 0x000600000000000Cull: return "EntFranchisePublisherNull";
    case 0x000600000000000Dull: return "EntProductNotFound";
    case 0x000600000000000Eull: return "EntProductNull";
    case 0x000600000000000Full: return "EntProductAndFranchiseNameCombinationNotUnique";
    case 0x0006000000000010ull: return "EntProductNameInvalid";
    case 0x0006000000000011ull: return "EntProductDescriptionInvalid";
    case 0x0006000000000012ull: return "EntProductFranchiseNull";
    case 0x0006000000000013ull: return "EntCategoryNotFound";
    case 0x0006000000000014ull: return "EntCategoryNull";
    case 0x0006000000000015ull: return "EntCategoryNameNotUnique";
    case 0x0006000000000016ull: return "EntCategoryNameInvalid";
    case 0x0006000000000017ull: return "EntCategoryDescriptionInvalid";
    case 0x0006000000000018ull: return "EntEntitlementNotFound";
    case 0x0006000000000019ull: return "EntEntitlementNotActive";
    case 0x000600000000001Aull: return "EntEntitlementNull";
    case 0x000600000000001Bull: return "EntEntitlementProductDoesNotBelongToFranchise";
    case 0x000600000000001Cull: return "EntEntitlementFranchiseDoesNotBelongToPublisher";
    case 0x000600000000001Dull: return "EntEntitlementBusinessIdNotUnique";
    case 0x000600000000001Eull: return "EntEntitlementNotUnique";
    case 0x000600000000001Full: return "EntEntitlementNameNotValid";
    case 0x0006000000000020ull: return "EntEntitlementDescriptionNotValid";
    case 0x0006000000000021ull: return "EntEntitlementPlatformNotValid";
    case 0x0006000000000022ull: return "EntEntitlementBusinessIdNotValid";
    case 0x0006000000000023ull: return "EntEntitlementPublisherNull";
    case 0x0006000000000024ull: return "EntEntitlementFranchiseNull";
    case 0x0006000000000025ull: return "EntEntitlementProductNull";
    case 0x0006000000000026ull: return "EntEntitlementCategoryNull";
    case 0x0006000000000027ull: return "EntEntitlementStatusNotChangeable";
    case 0x0006000000000028ull: return "EntEntitlementMappingNotFound";
    case 0x0006000000000029ull: return "EntEntitlementMappingNull";
    case 0x000600000000002Aull: return "EntEntitlementMappingBuidNull";
    case 0x000600000000002Bull: return "EntEntitlementMappingExistAndActive";
    case 0x000600000000002Cull: return "EntBuildAndEntitlementCombinationNotUnique";
    case 0x000600000000002Dull: return "EntBuidNotValid";
    case 0x000600000000002Eull: return "EntEntitlementInactive";
    case 0x000600000000002Full: return "EntKeycodeNotFound";
    case 0x0006000000000030ull: return "EntKeycodeNull";
    case 0x0006000000000031ull: return "EntKeycodeAlreadyInUse";
    case 0x0006000000000032ull: return "EntKeycodeInactive";
    case 0x0006000000000033ull: return "EntDatabaseNotSupported";
    case 0x0006000000000034ull: return "EntKeycodeNotInStored";
    case 0x0006000000000035ull: return "EntKeybatchNotFound";
    case 0x0006000000000036ull: return "EntKeybatchNull";
    case 0x0006000000000037ull: return "EntKeybatchPublisherMissing";
    case 0x0006000000000038ull: return "EntKeybatchFormatMissing";
    case 0x0006000000000039ull: return "EntKeybatchFormatNotValid";
    case 0x000600000000003Aull: return "EntKeybatchSizeRestrictedTo10Millions";
    case 0x000600000000003Bull: return "EntKeybatchSizeMissing";
    case 0x000600000000003Cull: return "EntRequestedSizeLowerThanStoredSize";
    case 0x000600000000003Dull: return "EntKeybatchStartDateAfterEndDate";
    case 0x000600000000003Eull: return "EntKeybatchSizeZeroOrLess";
    case 0x000600000000003Full: return "EntKeybatchComplatedLessThanZero";
    case 0x0006000000000040ull: return "EntKeybatchGenerationNotPossible";
    case 0x0006000000000041ull: return "EntKeybatchDescriptionNotValid";
    case 0x0006000000000042ull: return "EntRedemptionNotValid";
    case 0x0006000000000043ull: return "EntRedemptionAlreadyRevoked";
    case 0x0006000000000044ull: return "EntRedemptionStartDateNotReached";
    case 0x0006000000000045ull: return "EntRedemptionEndDateReached";
    case 0x0006000000000046ull: return "EntRestrictionSetStartDatePrecedingEndDate";
    case 0x0006000000000047ull: return "EntRestrictionSetPublisherNull";
    case 0x0006000000000048ull: return "EntRestrictionSetNameNotUnique";
    case 0x0006000000000049ull: return "EntRestrictionSetDescriptionNotValid";
    case 0x000600000000004Aull: return "EntRestrictionSetNameNotValid";
    case 0x000600000000004Bull: return "EntRestrictionSetNotFound";
    case 0x000600000000004Cull: return "EntRestrictionSetNull";
    case 0x000600000000004Dull: return "EntLoginNull";
    case 0x000600000000004Eull: return "EntLoginEmailNotUnique";
    case 0x000600000000004Full: return "EntLoginNotFound";
    case 0x0006000000000050ull: return "EntLoginNameNotValid";
    case 0x0006000000000051ull: return "EntLoginDescriptionNotValid";
    case 0x0006000000000052ull: return "EntLoginPassNotValid";
    case 0x0006000000000053ull: return "EntLoginEmailNotValid";
    case 0x0007000000000000ull: return "UgcContentIdNotFound";
    case 0x0007000000000001ull: return "UgcInvalidToken";
    case 0x0007000000000002ull: return "UgcMaximumMediaReached";
    case 0x0007000000000003ull: return "UgcInsufficientDataProvidedToInitiateUpload";
    case 0x0007000000000004ull: return "UgcUploadAlreadyInProgressForContent";
    case 0x0007000000000005ull: return "UgcUploadNotStartedForContent";
    case 0x0007000000000006ull: return "UgcUploadedPartCountNotMatchExpectedCount";
    case 0x0007000000000007ull: return "UgcChecksumFailure";
    case 0x0007000000000008ull: return "UgcInvalidActionOnNonActiveUpload";
    case 0x0007000000000009ull: return "UgcValidationError";
    case 0x000700000000000Aull: return "UgcModDataBackendUploadError";
    case 0x000700000000000Bull: return "UgcImageOrMediaBackendUploadError";
    case 0x000700000000000Cull: return "UgcFileReconstructionFailed";
    case 0x000700000000000Dull: return "UgcRequestInvalid";
    case 0x000700000000000Eull: return "UgcUserNotAllowedToAccessContent";
    case 0x000700000000000Full: return "UgcContentNameIsNotUnique";
    case 0x0007000000000010ull: return "UgcUserNotAllowedToAccessUserInfo";
    case 0x0007000000000011ull: return "UgcContentDoesNotExist";
    case 0x0007000000000012ull: return "UgcUserDoesNotExist";
    case 0x0007000000000013ull: return "UgcContentOrSubscriptionDoesNotExist";
    case 0x0007000000000014ull: return "UgcUserAlreadySubscribedToContent";
    case 0x0007000000000015ull: return "UgcUserNotSubscribedToContent";
    case 0x0007000000000016ull: return "UgcUserNotAllowedToCreateContent";
    case 0x0007000000000017ull: return "UgcUsernameOrEmailAddressAlreadyInUse";
    case 0x0007000000000018ull: return "UgcAccountCreationNotAllowed";
    case 0x0007000000000019ull: return "UgcUserNotAllowedToCreateAccounts";
    case 0x000700000000001Aull: return "UgcUserNotAllowedToManageSubscriptions";
    case 0x000700000000001Bull: return "UgcSubscriptioAlreadyExistsOrMaxSubscriptionReached";
    case 0x000700000000001Cull: return "UgcUserNotAllowedToManageProperties";
    case 0x000700000000001Dull: return "UgcUserNotAllowedToGetNotifications";
    case 0x000700000000001Eull: return "UgcInboxDoesNotExist";
    case 0x000700000000001Full: return "UgcUserNotAllowedTomarkNotificationAsRead";
    case 0x0007000000000020ull: return "UgcNotificationDoesNotExist";
    case 0x0007000000000021ull: return "UgcAddReleaseNotesBadRequest";
    case 0x0007000000000022ull: return "UgcAddReleaseNotesUnauthorized";
    case 0x0007000000000023ull: return "UgcAddReleaseNotesNotFound";
    case 0x0007000000000024ull: return "UgcGetReleaseNotesBadRequest";
    case 0x0007000000000025ull: return "UgcGetReleaseNotesUnauthorized";
    case 0x0007000000000026ull: return "UgcGetReleaseNotesNotFound";
    case 0x0007000000000027ull: return "UgcMediaEditBadRequest";
    case 0x0007000000000028ull: return "UgcMediaEditUnauthorized";
    case 0x0007000000000029ull: return "UgcMediaEditNotFound";
    case 0x000700000000002Aull: return "UgcFollowContentBadRequest";
    case 0x000700000000002Bull: return "UgcFollowContentUnauthorized";
    case 0x000700000000002Cull: return "UgcFollowContentNotFound";
    case 0x000700000000002Dull: return "UgcUnfollowContentBadRequest";
    case 0x000700000000002Eull: return "UgcUnfollowContentUnauthorized";
    case 0x000700000000002Full: return "UgcUnfollowContentNotFound";
    case 0x0007000000000030ull: return "UgcListFollowedContentBadRequest";
    case 0x0007000000000031ull: return "UgcListFollowedContentUnauthorized";
    case 0x0007000000000032ull: return "UgcListFollowedContentNotFound";
    case 0x0007000000000033ull: return "UgcFollowAuthorBadRequest";
    case 0x0007000000000034ull: return "UgcFollowAuthorUnauthorized";
    case 0x0007000000000035ull: return "UgcFollowAuthorNotFound";
    case 0x0007000000000036ull: return "UgcUserAlreadyFollowingAuthor";
    case 0x0007000000000037ull: return "UgcUnfollowAuthorBadRequest";
    case 0x0007000000000038ull: return "UgcUnfollowAuthorUnauthorized";
    case 0x0007000000000039ull: return "UgcUnfollowAuthorNotFound";
    case 0x000700000000003Aull: return "UgcUserNotFollowingAuthor";
    case 0x000700000000003Bull: return "UgcListFollowedAuthorBadRequest";
    case 0x000700000000003Cull: return "UgcListFollowedAuthorUnauthorized";
    case 0x000700000000003Dull: return "UgcListFollowedAuthorNotFound";
    case 0x000700000000003Eull: return "UgcRateContentBadRequest";
    case 0x000700000000003Full: return "UgcRateContentUnauthorized";
    case 0x0007000000000040ull: return "UgcRateContentNotFound";
    case 0x0007000000000041ull: return "UgcGetRatingBadRequest";
    case 0x0007000000000042ull: return "UgcGetRatingUnauthorized";
    case 0x0007000000000043ull: return "UgcGetRatingNotFound";
    case 0x0007000000000044ull: return "UgcCreateNotificationBadRequest";
    case 0x0007000000000045ull: return "UgcCreateNotificationUnauthorized";
    case 0x0007000000000046ull: return "UgcCreateNotificationNotFound";
    case 0x0007000000000047ull: return "UgcGetNotificationsBadRequest";
    case 0x0007000000000048ull: return "UgcGetNotificationsUnauthorized";
    case 0x0007000000000049ull: return "UgcGetNotificationsNotFound";
    case 0x000700000000004Aull: return "UgcReadNotificationBadRequest";
    case 0x000700000000004Bull: return "UgcReadNotificationUnauthorized";
    case 0x000700000000004Cull: return "UgcReadNotificationNotFound";
    case 0x000700000000004Dull: return "UgcGetCommentListBadRequest";
    case 0x000700000000004Eull: return "UgcGetCommentListUnauthorized";
    case 0x000700000000004Full: return "UgcGetCommentListNotFound";
    case 0x0007000000000050ull: return "UgcPostCommentListBadRequest";
    case 0x0007000000000051ull: return "UgcPostCommentListUnauthorized";
    case 0x0007000000000052ull: return "UgcPostCommentListNotFound";
    case 0x0007000000000053ull: return "UgcPostCommentConflict";
    case 0x0007000000000054ull: return "UgcSinglePlatformAllowed";
    case 0x0007000000000055ull: return "UgcModNotAvailable";
    case 0x0007000000000056ull: return "UgcRequiresSteamLinkedAccount";
    case 0x0007000000000057ull: return "UgcModCannotMarkPublic";
    case 0x0007000000000058ull: return "UgcWIPModeCannotBeRated";
    case 0x0007000000000059ull: return "UgcCommentDoesNotExist";
    case 0x000700000000005Aull: return "UgcUserNotAdmin";
    case 0x000700000000005Bull: return "UgcNotAuthenticated";
    case 0x000700000000005Cull: return "UgcAccessToModerateContentUnauthorized";
    case 0x000700000000005Dull: return "UgcContentNotInModeration";
    case 0x000700000000005Eull: return "UgcUnableToAccessContent";
    case 0x000700000000005Full: return "UgcRequiresValidCreationClubUser";
    case 0x0007000000000060ull: return "UgcMustBeSubscribedToRate";
    case 0x0007000000000061ull: return "UgcAuthorEmailNotCreationClubMember";
    case 0x0007000000000062ull: return "UgcAuthorEmailRequired";
    case 0x0007000000000063ull: return "UgcCannotSubscribeToCreationClubMod";
    case 0x0007000000000064ull: return "UgcCannotUnsubscribeFromCreationClubMod";
    case 0x0007000000000065ull: return "UgcPurchaseRequiredBeforeRating";
    case 0x0007000000000066ull: return "UgcInvalidAuthorEmail";
    case 0x0007000000000067ull: return "UgcUnknownImageSize";
    case 0x0007000000000068ull: return "IllegalOperationOnBriefContent";
    case 0x0007000000000069ull: return "NoFile";
    case 0x0008000000000000ull: return "NotificationTerminated";
    case 0x0008000000000001ull: return "NotificationResumed";
    case 0x0009000000000000ull: return "FriendsInternalServerError";
    case 0x0009000000000001ull: return "FriendsMissingHeader";
    case 0x0009000000000002ull: return "FriendsInvalidHeader";
    case 0x0009000000000003ull: return "FriendsMissingBodyField";
    case 0x0009000000000004ull: return "FriendsInvalidParameter";
    case 0x0009000000000005ull: return "FriendsMissingUrlParameter";
    case 0x0009000000000006ull: return "FriendsInvalidJsonBody";
    case 0x0009000000000007ull: return "FriendsConnectionErrorVerifyingBeamAccessToken";
    case 0x0009000000000008ull: return "FriendsUnspecifiedErrorVerifyingBeamAccessToken";
    case 0x0009000000000009ull: return "FriendsParameterDetailHasUnexpectedValue";
    case 0x000900000000000Aull: return "FriendsParameterStartKeysMustBeJsonObject";
    case 0x000900000000000Bull: return "FriendsParameterBuidsMustBeList";
    case 0x000900000000000Cull: return "FriendsParameterBuidsCannotBeEmptyList";
    case 0x000900000000000Dull: return "FriendsParameterBuidsMustBeJsonObject";
    case 0x000900000000000Eull: return "FriendsErrorCreatingFriendRequestForBuid";
    case 0x000900000000000Full: return "FriendsInvalidBuidFriendRequestNotSent";
    case 0x0009000000000010ull: return "FriendsPostOnPartyShouldNotHaveId";
    case 0x0009000000000011ull: return "FriendsUserCannotBlockUnblockSelf";
    case 0x0009000000000012ull: return "FriendsInvalidBuid";
    case 0x0009000000000013ull: return "FriendsDetailLevelDoesNotExist";
    case 0x0009000000000014ull: return "FriendsParameterMessagesMustBeList";
    case 0x0009000000000015ull: return "FriendsInternalErrorCreatingMessage";
    case 0x0009000000000016ull: return "FriendsParameterMessagesContainsInvalidMessage";
    case 0x0009000000000017ull: return "FriendsInvalidScheme";
    case 0x0009000000000018ull: return "FriendsInternalServiceError";
    case 0x0009000000000019ull: return "FriendsInvalidMethodOnEndpoint";
    case 0x000900000000001Aull: return "FriendsBlockedUsersNotMessaged";
    case 0x000900000000001Bull: return "FriendsPlatformDoesNotExist";
    case 0x000900000000001Cull: return "FriendsTornadoInternalError";
    case 0x000900000000001Dull: return "FriendsSearchTermTooShort";
    case 0x000900000000001Eull: return "FriendsUnspecifiedBeamError";
    case 0x000900000000001Full: return "FriendsMessageStatusDoesNotExist";
    case 0x0009000000000020ull: return "FriendsMessageDoesNotExist";
    case 0x0009000000000021ull: return "FriendsCanOnlyUpdateStatusOfOwnMessages";
    case 0x0009000000000022ull: return "FriendsInvalidMuid";
    case 0x0009000000000023ull: return "FriendsMultipleFailures";
    case 0x0009000000000024ull: return "FriendsDatabaseTimeout";
    case 0x0009000000000025ull: return "FriendsSessionIdNotFound";
    case 0x0009000000000026ull: return "FriendsMissingRequiredHeader";
    case 0x0009000000000027ull: return "FriendsParameterIdsMustBeStrings";
    case 0x0009000000000028ull: return "FriendsCanOnlyDeleteOwnMessages";
    case 0x0009000000000029ull: return "FriendsInternalTimeoutError";
    case 0x000900000000002Aull: return "FriendsInvalidProductId";
    case 0x000900000000002Bull: return "FriendsStatusTooLong";
    case 0x000900000000002Cull: return "FriendsNotAllowedOnNonFriends";
    case 0x000900000000002Dull: return "FriendsRefreshNotAllowForPlatform";
    case 0x000900000000002Eull: return "FriendsAlreadyFriend";
    case 0x000900000000002Full: return "FriendsBeamTimeout";
    case 0x0009000000000030ull: return "FriendsParameterStartKeysNotFound";
    case 0x0009000000000031ull: return "FriendsMissingRequiredBodyField";
    case 0x0009000000000032ull: return "FriendsBodyFieldMustBeString";
    case 0x0009000000000033ull: return "FriendsInvalidServerKey";
    case 0x0009000000000034ull: return "FriendsInvalidFacebookAppInfo";
    case 0x0009000000000035ull: return "FriendsUnregisteredFacebookApp";
    case 0x0009000000000036ull: return "FriendsOnlyOneArgumentAllowed";
    case 0x0009000000000037ull: return "FriendsActionNotAllowedOnOwnBuid";
    case 0x0009000000000038ull: return "FriendsConcurrentModification";
    case 0x0009000000000039ull: return "FriendsLimitOfMaxBatchReached";
    case 0x000900000000003Aull: return "FriendsBeamObjectNotFound";
    case 0x000900000000003Bull: return "FriendsFriendRequestNotFound";
    case 0x000900000000003Cull: return "FriendsFacebookAppAlreadyRegistered";
    case 0x000900000000003Dull: return "FriendsInvalidKeyId";
    case 0x000900000000003Eull: return "FriendsKeyIdNotFound";
    case 0x000900000000003Full: return "FriendsInvalidMessageInfo";
    case 0x0009000000000040ull: return "FriendsPrivacyRestriction";
    case 0x0009000000000041ull: return "FriendsFriendsLimitExceeded";
    case 0x000A000000000000ull: return "FriendsSuccess";
    case 0x000A000000000001ull: return "FriendsPartialSuccess";
    case 0x000A000000000002ull: return "FriendsBatchSuccess";
    case 0x000A000000000003ull: return "FriendsRequestCreated";
    case 0x000A000000000004ull: return "FriendsFriendshipCreated";
    case 0x000A000000000005ull: return "FriendsCreated";
    case 0x000A000000000006ull: return "FriendsNoContent";
    case 0x000B000000000000ull: return "CloudSaveNoFileToDownload";
    case 0x000B000000000001ull: return "CloudSaveDisabled";
    case 0x000B000000000002ull: return "CloudSaveInvalidConfiguration";
    case 0x000B000000000003ull: return "CloudSaveConfigurationDoesNotExist";
    case 0x000B000000000004ull: return "CloudSaveLimitExceeded";
    case 0x000B000000000005ull: return "CloudSaveInProgress";
    case 0x000B000000000006ull: return "CloudSaveRateLimitExceeded";
    case 0x000B000000000007ull: return "CloudSaveInvalidName";
    case 0x000B000000000008ull: return "CloudSaveInvalidId";
    case 0x000B000000000009ull: return "CloudSaveInvalidPlatform";
    case 0x000B00000000000Aull: return "CloudSaveFileVersionFieldEmpty";
    case 0x000C000000000000ull: return "CdpBadRequest";
    case 0x000C000000000001ull: return "CdpUnauthorized";
    case 0x000C000000000002ull: return "CdpForbidden";
    case 0x000C000000000003ull: return "CdpNotFound";
    case 0x000C000000000004ull: return "CdpInsecureRequestOrMissingAuth";
    case 0x000C000000000005ull: return "CdpAuthFailedOrMissingAuth";
    case 0x000C000000000006ull: return "CdpNotAuthorizedForThisEnvironment";
    case 0x000C000000000007ull: return "CdpNonEmptyAccountStatus";
    case 0x000C000000000008ull: return "CdpBranchNotAvailableOrNoBuildAssignedToBranch";
    case 0x000C000000000009ull: return "CdpFailedToRetrieveGamecodeFromOAuthNoClientIdSet";
    case 0x000D000000000000ull: return "PresenceUnauthorized";
    case 0x000D000000000005ull: return "PresenceInvalidStatusForUpdate";
    case 0x000D000000000004ull: return "PresenceCustomDataError";
    case 0x000D000000000003ull: return "PresenceNoGameStatusFoundForProduct";
    case 0x000D000000000002ull: return "PresenceInvalidJSONBody";
    case 0x000D000000000001ull: return "PresenceGameStatusNotFound";
    case 0x000E000000000000ull: return "VCCSMTXGenericPurchaseURLCreationFailed";
    case 0x000F000000000003ull: return "VCCSCatalogInvalidRowValues";
    case 0x000F000000000002ull: return "VCCSCatalogMissingArguments";
    case 0x000F000000000001ull: return "VCCSCatalogItemNotFound";
    case 0x000F000000000000ull: return "VCCSCatalogNotFound";
    case 0x000E000000000001ull: return "VCCSMTXGenericUnauthorizedCatalog";
    case 0x0010000000000000ull: return "VCCSWalletInvalidCurrencyId";
    case 0x0010000000000003ull: return "VCCSWalletInsufficientBalance";
    case 0x0010000000000002ull: return "VCCSWalletDuplicateTransactionId";
    case 0x0010000000000001ull: return "VCCSWalletMissingArguments";
    case 0x0011000000000000ull: return "VCCSFulfillmentNotFound";
    case 0x0011000000000001ull: return "VCCSFulfillmentIncomplete";
    case 0x0011000000000002ull: return "VCCSFulfillmentAlreadyFulfilledAndActive";
    case 0x0011000000000003ull: return "VCCSFulfillmentInvalidPlatform";
    case 0x0011000000000004ull: return "VCCSFulfillmentInvalidToken";
    case 0x0011000000000005ull: return "VCCSFulfillmentPS4ServiceUnavailable";
    case 0x0011000000000006ull: return "VCCSFulfillmentCatalogNotFound";
    case 0x0011000000000007ull: return "VCCSFulfillmentXboxProductIdNotSet";
    case 0x0012000000000000ull: return "VCCSMTXCatalogItemNotFound";
    case 0x0012000000000001ull: return "VCCSMTXCatalogPriceNotFound";
    case 0x0012000000000002ull: return "VCCSMTXCatalogItemNotPublished";
    case 0x0012000000000003ull: return "VCCSMTXNotFound";
    case 0x0012000000000004ull: return "VCCSMTXCatalogNotPublished";
    case 0x0012000000000005ull: return "VCCSMTXDatabaseConflict";
    case 0x0012000000000006ull: return "VCCSMTXCurrencyMissingArguments";
    case 0x0012000000000007ull: return "VCCSMTXCurrencyIdInvalid";
    case 0x0012000000000008ull: return "VCCSMTXUserWalletNotFound";
    case 0x0012000000000009ull: return "VCCSMTXUserWalletInsufficientBalance";
    case 0x001200000000000Aull: return "VCCSMTXFulfillmentNotFound";
    case 0x001200000000000Bull: return "VCCSMTXFulfillItemAlreadyFulfilledAndActive";
    case 0x001200000000000Cull: return "VCCSMTXDuplicateTransactionId";
    case 0x0013000000000008ull: return "TitleStorageNotFound";
    case 0x0016000000000000ull: return "DecompressionError";
    case 0x0015000000000000ull: return "DecryptionError";
    case 0x0014000000000000ull: return "GeoIpFailedToRetrieveInformation";
    case 0x0017000000000000ull: return "InvalidDownloader";
    case 0x0017000000000001ull: return "InvalidUploader";
    case 0x0017000000000002ull: return "IllegalFileOperation";
    case 0x0017000000000003ull: return "NotFound";
    case 0x0017000000000004ull: return "InvalidBranchStructure";
    case 0x0017000000000005ull: return "FileError";
    case 0x0017000000000006ull: return "InvalidChunkSize";
    case 0x0017000000000007ull: return "InvalidFileSize";
    case 0x0018000000000000ull: return "InternalSocketFailure";
    case 0x0019000000000003ull: return "InternalWebSocketDecodeExtraSizeMismatch";
    case 0x0019000000000002ull: return "InternalWebSocketInvalidHandshake";
    case 0x0019000000000001ull: return "InternalWebSocketClosed";
    case 0x0019000000000000ull: return "InternalWebSocketFailure";
    case 0x0018000000000001ull: return "InternalSocketTerminated";
    case 0x001A000000000000ull: return "InternalWindowsNotEnoughMemory";
    case 0x001A000000000001ull: return "InternalWindowsInsufficientBuffer";
    case 0x001A000000000002ull: return "InternalWindowsInvalidHandle";
    case 0x001A000000000003ull: return "InternalWindowsNoMoreFiles";
    case 0x001A000000000004ull: return "InternalWindowsNoMoreItems";
    case 0x001A000000000005ull: return "InternalWindowsNotSupported";
    case 0x001A000000000006ull: return "InternalWindowsInvalidArgument";
    case 0x001B000000000000ull: return "InternalWinHttpOutOfHandles";
    case 0x001B000000000001ull: return "InternalWinHttpInternalError";
    case 0x001B000000000002ull: return "InternalWinHttpInvalidOption";
    case 0x001B000000000003ull: return "InternalWinHttpOptionNotSettable";
    case 0x001B000000000004ull: return "InternalWinHttpShutdown";
    case 0x001B000000000005ull: return "InternalWinHttpLoginFailure";
    case 0x001B000000000006ull: return "InternalWinHttpIncorrectHandleType";
    case 0x001B000000000007ull: return "InternalWinHttpIncorrectHandleState";
    case 0x001B000000000008ull: return "InternalWinHttpConnectionError";
    case 0x001B000000000009ull: return "InternalWinHttpResendRequest";
    case 0x001B00000000000Aull: return "InternalWinHttpClientAuthCertNeeded";
    case 0x001B00000000000Bull: return "InternalWinHttpCannotCallBeforeOpen";
    case 0x001B00000000000Cull: return "InternalWinHttpCannotCallBeforeSend";
    case 0x001B00000000000Dull: return "InternalWinHttpCannotCallAfterSend";
    case 0x001B00000000000Eull: return "InternalWinHttpCannotCallAfterOpen";
    case 0x001B00000000000Full: return "InternalWinHttpHeaderNotFound";
    case 0x001B000000000010ull: return "InternalWinHttpInvalidServerResponse";
    case 0x001B000000000011ull: return "InternalWinHttpInvalidHeader";
    case 0x001B000000000012ull: return "InternalWinHttpInvalidQueryRequest";
    case 0x001B000000000013ull: return "InternalWinHttpHeaderAlreadyExists";
    case 0x001B000000000014ull: return "InternalWinHttpRedirectFailed";
    case 0x001B000000000015ull: return "InternalWinHttpAutoProxyServiceError";
    case 0x001B000000000016ull: return "InternalWinHttpBadAutoProxyScript";
    case 0x001B000000000017ull: return "InternalWinHttpUnableToDownloadScript";
    case 0x001B000000000018ull: return "InternalWinHttpUnhandledScriptType";
    case 0x001B000000000019ull: return "InternalWinHttpScriptExecutionError";
    case 0x001B00000000001Aull: return "InternalWinHttpNotInitialized";
    case 0x001B00000000001Bull: return "InternalWinHttpSecureFailure";
    case 0x001B00000000001Cull: return "InternalWinHttpSecureCertDateInvalid";
    case 0x001B00000000001Dull: return "InternalWinHttpSecureCertCnInvalid";
    case 0x001B00000000001Eull: return "InternalWinHttpSecureInvalidCa";
    case 0x001B00000000001Full: return "InternalWinHttpSecureCertRevFailed";
    case 0x001B000000000020ull: return "InternalWinHttpSecureChannelError";
    case 0x001B000000000021ull: return "InternalWinHttpSecureInvalidCert";
    case 0x001B000000000022ull: return "InternalWinHttpSecureCertRevoked";
    case 0x001B000000000023ull: return "InternalWinHttpSecureCertWrongUsage";
    case 0x001B000000000024ull: return "InternalWinHttpAutoDetectionFailed";
    case 0x001B000000000025ull: return "InternalWinHttpHeaderCountExceeded";
    case 0x001B000000000026ull: return "InternalWinHttpHeaderSizeOverflow";
    case 0x001B000000000027ull: return "InternalWinHttpChunkedEncodingHeaderSizeOverflow";
    case 0x001B000000000028ull: return "InternalWinHttpResponseDrainOverflow";
    case 0x001B000000000029ull: return "InternalWinHttpClientCertNoPrivateKey";
    case 0x001B00000000002Aull: return "InternalWinHttpClientCertNoAccessKey";
    case 0x001C000000000000ull: return "InternalWSAInvalidHandle";
    case 0x001C000000000001ull: return "InternalWSANotEnoughMemory";
    case 0x001C000000000002ull: return "InternalWSAInvalidParameter";
    case 0x001C000000000003ull: return "InternalWSAEIntr";
    case 0x001C000000000004ull: return "InternalWSAEAccess";
    case 0x001C000000000005ull: return "InternalWSAEFault";
    case 0x001C000000000006ull: return "InternalWSAEInval";
    case 0x001C000000000007ull: return "InternalWSAEMFile";
    case 0x001C000000000008ull: return "InternalWSAEWouldBlock";
    case 0x001C000000000009ull: return "InternalWSAEInProgress";
    case 0x001C00000000000Aull: return "InternalWSAEAlready";
    case 0x001C00000000000Bull: return "InternalWSAENotSock";
    case 0x001C00000000000Cull: return "InternalWSAEMsgSize";
    case 0x001C00000000000Dull: return "InternalWSAEPrototype";
    case 0x001C00000000000Eull: return "InternalWSAEProtoNoSupport";
    case 0x001C00000000000Full: return "InternalWSAESocktNosupport";
    case 0x001C000000000010ull: return "InternalWSAEAFNoSupport";
    case 0x001C000000000011ull: return "InternalWSAEAddrInUse";
    case 0x001C000000000012ull: return "InternalWSAEAddrNotAvail";
    case 0x001C000000000013ull: return "InternalWSAENetDown";
    case 0x001C000000000014ull: return "InternalWSAENetUnreach";
    case 0x001C000000000015ull: return "InternalWSAEConnAborted";
    case 0x001C000000000016ull: return "InternalWSAEConnReset";
    case 0x001C000000000017ull: return "InternalWSAENoBufS";
    case 0x001C000000000018ull: return "InternalWSAEIsConn";
    case 0x001C000000000019ull: return "InternalWSAETimedOut";
    case 0x001C00000000001Aull: return "InternalWSAEConnRefused";
    case 0x001C00000000001Bull: return "InternalWSANotInitialized";
    case 0x001C00000000001Cull: return "InternalWSAEInvalidProcTable";
    case 0x001C00000000001Dull: return "InternalWSAEInvalidProvider";
    case 0x001C00000000001Eull: return "InternalWSAEProviderFailedInit";
    case 0x001C00000000001Full: return "InternalWSATypeNotFound";
    case 0x001C000000000020ull: return "InternalWSAHostNotFound";
    case 0x001C000000000021ull: return "InternalWSATryAgain";
    case 0x001C000000000022ull: return "InternalWSANoRecovery";
    case 0x001C000000000023ull: return "InternalWSANoData";
    case 0x001D000000000000ull: return "InternalWSecurityIContextExpired";
    case 0x001D000000000001ull: return "InternalWSecurityIRenegotiate";
    case 0x001D000000000002ull: return "InternalWSecurityEInsufficientMemory";
    case 0x001D000000000003ull: return "InternalWSecurityEInvalidHandle";
    case 0x001D000000000004ull: return "InternalWSecurityEUnsupportedFunction";
    case 0x001D000000000005ull: return "InternalWSecurityETargetUnknown";
    case 0x001D000000000006ull: return "InternalWSecurityEInternalError";
    case 0x001D000000000007ull: return "InternalWSecurityESecPackageNotfound";
    case 0x001D000000000008ull: return "InternalWSecurityENotOwner";
    case 0x001D000000000009ull: return "InternalWSecurityEInvalidToken";
    case 0x001D00000000000Aull: return "InternalWSecurityEQoPNotSupported";
    case 0x001D00000000000Bull: return "InternalWSecurityELogonDenied";
    case 0x001D00000000000Cull: return "InternalWSecurityEUnknownCredentials";
    case 0x001D00000000000Dull: return "InternalWSecurityENoCredentials";
    case 0x001D00000000000Eull: return "InternalWSecurityEMessageAltered";
    case 0x001D00000000000Full: return "InternalWSecurityEOutOfSequence";
    case 0x001D000000000010ull: return "InternalWSecurityENoAuthenticatingAuthority";
    case 0x001D000000000011ull: return "InternalWSecurityEContextExpired";
    case 0x001D000000000012ull: return "InternalWSecurityEIncompleteMessage";
    case 0x001D000000000013ull: return "InternalWSecurityEBufferTooSmall";
    case 0x001D000000000014ull: return "InternalWSecurityEWrongPrincipal";
    case 0x001D000000000015ull: return "InternalWSecurityEUntrustedRoot";
    case 0x001D000000000016ull: return "InternalWSecurityEDecryptFailure";
    case 0x001D000000000017ull: return "InternalWSecurityEAlgorithmMismatch";
    case 0x001D000000000018ull: return "InternalWSecurityECryptoSystemInvalid";
    case 0x001D000000000019ull: return "InternalWSecurityEApplicationProtocolMismatch";
    case 0x001E000000000000ull: return "UserFunctionError";
    case 0x001E000000000002ull: return "DurangoXboxLiveUserNotSignedIn";
    case 0x001E000000000001ull: return "DurangoXboxLiveUserInvalid";
    case 0x001F000000000000ull: return "InternalDurangoUnknown";
    case 0x001F000000000001ull: return "InternalDurangoUnexpected";
    case 0x001F000000000002ull: return "InternalDurangoFail";
    case 0x001F000000000003ull: return "InternalDurangoInvalidArg";
    case 0x001F000000000004ull: return "InternalDurangoAccessDenied";
    case 0x001F000000000005ull: return "InternalDurangoOutOfBounds";
    case 0x001F000000000006ull: return "InternalDurangoIllegalMethodCall";
    case 0x001F000000000007ull: return "InternalDurangoINetNoSession";
    case 0x001F000000000008ull: return "InternalDurangoINetDataNotAvailable";
    case 0x001F000000000009ull: return "InternalDurangoINetDownloadFailure";
    case 0x001F00000000000Aull: return "InternalDurangoINetAuthenticationRequired";
    case 0x001F00000000000Bull: return "InternalDurangoINetNoValidMedia";
    case 0x001F00000000000Cull: return "InternalDurangoINetInvalidRequest";
    case 0x001F00000000000Dull: return "InternalDurangoINetUnknownProtocol";
    case 0x001F00000000000Eull: return "InternalDurangoINetSecurityProblem";
    case 0x001F00000000000Full: return "InternalDurangoINetCannotLoadData";
    case 0x001F000000000010ull: return "InternalDurangoINetCannotInstantiateObject";
    case 0x001F000000000012ull: return "InternalDurangoINetInvalidCertificate";
    case 0x001F000000000013ull: return "InternalDurangoINetRedirectFailed";
    case 0x001F000000000014ull: return "InternalDurangoINetRedirectToDir";
    case 0x001F000000000015ull: return "InternalDurangoINetInternetOperationCancelled";
    case 0x001F000000000016ull: return "InternalDurangoINetInternetOperationTimeout";
    case 0x001F000000000017ull: return "InternalDurangoINetInternetBadURL";
    case 0x001F000000000018ull: return "InternalDurangoINetInternetInternetServiceUnavailable";
    case 0x001F000000000019ull: return "InternalDurangoINetUnknownClose";
    case 0x0020000000000000ull: return "OrbisMissingNpAuthTokenForSession";
    case 0x0020000000000001ull: return "OrbisMissingNpAuthTokenForVCCS";
    case 0x0021000000000000ull: return "InternalOrbisInvalid";
    case 0x0021000000000001ull: return "InternalOrbisShutdownInProgress";
    case 0x0021000000000002ull: return "InternalOrbisMissingEnvironment";
    case 0x0021000000000003ull: return "InternalOrbisUserServiceNotInitialized";
    case 0x0021000000000004ull: return "InternalOrbisUserServiceOperationNotSupported";
    case 0x0021000000000005ull: return "InternalOrbisNpUserSignedOut";
    case 0x0021000000000006ull: return "InternalOrbisNpRequestMax";
    case 0x0021000000000007ull: return "InternalOrbisNpGetAuthorizationError";
    case 0x0021000000000008ull: return "InternalOrbisNetEIntr";
    case 0x0021000000000009ull: return "InternalOrbisNetEBadF";
    case 0x002100000000000Aull: return "InternalOrbisNetENotEmpty";
    case 0x002100000000000Bull: return "InternalOrbisNetEFault";
    case 0x002100000000000Cull: return "InternalOrbisNetEInval";
    case 0x002100000000000Dull: return "InternalOrbisNetEMFile";
    case 0x002100000000000Eull: return "InternalOrbisNetEPipe";
    case 0x002100000000000Full: return "InternalOrbisNetEAgain";
    case 0x0021000000000010ull: return "InternalOrbisNetEProtoType";
    case 0x0021000000000011ull: return "InternalOrbisNetEProtoNoSupport";
    case 0x0021000000000012ull: return "InternalOrbisNetEAddrInUse";
    case 0x0021000000000013ull: return "InternalOrbisNetEAddrNotAvail";
    case 0x0021000000000014ull: return "InternalOrbisNetENetDown";
    case 0x0021000000000015ull: return "InternalOrbisNetENetUnreach";
    case 0x0021000000000016ull: return "InternalOrbisNetEConnAborted";
    case 0x0021000000000017ull: return "InternalOrbisNetEConnReset";
    case 0x0021000000000018ull: return "InternalOrbisNetENotConn";
    case 0x0021000000000019ull: return "InternalOrbisNetETimedOut";
    case 0x002100000000001Aull: return "InternalOrbisNetEHostDown";
    case 0x002100000000001Bull: return "InternalOrbisNetEHostUnreach";
    case 0x002100000000001Cull: return "InternalOrbisNetEnFile";
    case 0x002100000000001Dull: return "InternalOrbisNetENameTooLong";
    case 0x002100000000001Eull: return "InternalOrbisNetConnectionRefused";
    case 0x002100000000001Full: return "InternalOrbisNetEAdHoc";
    case 0x0021000000000020ull: return "InternalOrbisNetEInactiveDisabled";
    case 0x0021000000000021ull: return "InternalOrbisNetResolverEInternal";
    case 0x0021000000000022ull: return "InternalOrbisNetResolverEBusy";
    case 0x0021000000000023ull: return "InternalOrbisNetResolverENoSpace";
    case 0x0021000000000024ull: return "InternalOrbisNetResolverEPacket";
    case 0x0021000000000025ull: return "InternalOrbisNetResolverENoDNS";
    case 0x0021000000000026ull: return "InternalOrbisNetResolverETimedOut";
    case 0x0021000000000027ull: return "InternalOrbisNetResolverENoSupport";
    case 0x0021000000000028ull: return "InternalOrbisNetResolverEFormat";
    case 0x0021000000000029ull: return "InternalOrbisNetResolverEServerFailure";
    case 0x002100000000002Aull: return "InternalOrbisNetResolverENoHost";
    case 0x002100000000002Bull: return "InternalOrbisNetResolverENotImplement";
    case 0x002100000000002Cull: return "InternalOrbisNetResolverEServerRefused";
    case 0x002100000000002Dull: return "InternalOrbisNetResolverENoRecord";
    case 0x002100000000002Eull: return "InternalOrbisNetResolverEAlignment";
    case 0x002100000000002Full: return "InternalOrbisSslOutOfSize";
    case 0x0021000000000030ull: return "InternalOrbisHttpAlreadyInit";
    case 0x0021000000000031ull: return "InternalOrbisHttpBeforeInit";
    case 0x0021000000000032ull: return "InternalOrbisHttpBusy";
    case 0x0021000000000033ull: return "InternalOrbisHttpInvalidId";
    case 0x0021000000000034ull: return "InternalOrbisHttpInvalidVersion";
    case 0x0021000000000035ull: return "InternalOrbisHttpSsl";
    case 0x0021000000000036ull: return "InternalOrbisHttpEAgain";
    case 0x0021000000000037ull: return "InternalOrbisHttpProxy";
    case 0x0021000000000038ull: return "InternalOrbisHttpOutOfSize";
    case 0x0021000000000039ull: return "InternalOrbisHttpInvalidValue";
    case 0x002100000000003Aull: return "InternalOrbisHttpInvalidCert";
    case 0x002100000000003Bull: return "InternalOrbisHttpBeforeSend";
    case 0x002100000000003Cull: return "InternalOrbisHttpAfterSend";
    case 0x002100000000003Dull: return "InternalOrbisHttpReadByHead";
    case 0x002100000000003Eull: return "InternalOrbisHttpErrorTooLargeResponseHeader";
    case 0x00210000005A1000ull: return "InternalOrbisSysModuleInvalidValue";
    case 0x00210000005A10FFull: return "InternalOrbisSysModuleFatal";
    case 0x00210000005A1001ull: return "InternalOrbisSysModuleUnloaded";
    case 0x0022000000000000ull: return "InternalPOSIXError";
    case 0x0022000000000001ull: return "InternalPOSIXErrorEPERM";
    case 0x0022000000000002ull: return "InternalPOSIXErrorENOENT";
    case 0x0022000000000003ull: return "InternalPOSIXErrorESRCH";
    case 0x0022000000000004ull: return "InternalPOSIXErrorEINTR";
    case 0x0022000000000005ull: return "InternalPOSIXErrorEIO";
    case 0x0022000000000006ull: return "InternalPOSIXErrorENXIO";
    case 0x0022000000000007ull: return "InternalPOSIXErrorE2BIG";
    case 0x0022000000000008ull: return "InternalPOSIXErrorENOEXEC";
    case 0x0022000000000009ull: return "InternalPOSIXErrorEBADF";
    case 0x0022000000000010ull: return "InternalPOSIXErrorECHILD";
    case 0x0022000000000011ull: return "InternalPOSIXErrorEAGAIN";
    case 0x0022000000000012ull: return "InternalPOSIXErrorENOMEM";
    case 0x0022000000000013ull: return "InternalPOSIXErrorEACCES";
    case 0x0022000000000014ull: return "InternalPOSIXErrorEFAULT";
    case 0x0022000000000015ull: return "InternalPOSIXErrorENOTBLK";
    case 0x0022000000000016ull: return "InternalPOSIXErrorEBUSY";
    case 0x0022000000000017ull: return "InternalPOSIXErrorEEXIST";
    case 0x0022000000000018ull: return "InternalPOSIXErrorEXDEV";
    case 0x0022000000000019ull: return "InternalPOSIXErrorENODEV";
    case 0x0022000000000020ull: return "InternalPOSIXErrorENOTDIR";
    case 0x0022000000000021ull: return "InternalPOSIXErrorEISDIR";
    case 0x0022000000000022ull: return "InternalPOSIXErrorEINVAL";
    case 0x0022000000000023ull: return "InternalPOSIXErrorENFILE";
    case 0x0022000000000024ull: return "InternalPOSIXErrorEMFILE";
    case 0x0022000000000025ull: return "InternalPOSIXErrorENOTTY";
    case 0x0022000000000026ull: return "InternalPOSIXErrorETXTBSY";
    case 0x0022000000000027ull: return "InternalPOSIXErrorEFBIG";
    case 0x0022000000000028ull: return "InternalPOSIXErrorENOSPC";
    case 0x0022000000000029ull: return "InternalPOSIXErrorESPIPE";
    case 0x0022000000000030ull: return "InternalPOSIXErrorEROFS";
    case 0x0022000000000031ull: return "InternalPOSIXErrorEMLINK";
    case 0x0022000000000032ull: return "InternalPOSIXErrorEPIPE";
    case 0x0022000000000033ull: return "InternalPOSIXErrorEDOM";
    case 0x0022000000000034ull: return "InternalPOSIXErrorERANGE";
    case 0x0022000000000100ull: return "InternalPOSIXErrorEADDRINUSE";
    case 0x0022000000000101ull: return "InternalPOSIXErrorEADDRNOTAVAIL";
    case 0x0022000000000102ull: return "InternalPOSIXErrorEAFNOSUPPORT";
    case 0x0022000000000103ull: return "InternalPOSIXErrorEALREADY";
    case 0x0022000000000104ull: return "InternalPOSIXErrorEBADMSG";
    case 0x0022000000000105ull: return "InternalPOSIXErrorECANCELED";
    case 0x0022000000000106ull: return "InternalPOSIXErrorECONNABORTED";
    case 0x0022000000000107ull: return "InternalPOSIXErrorECONNREFUSED";
    case 0x0022000000000108ull: return "InternalPOSIXErrorECONNRESET";
    case 0x0022000000000109ull: return "InternalPOSIXErrorEDESTADDRREQ";
    case 0x0022000000000110ull: return "InternalPOSIXErrorEHOSTUNREACH";
    case 0x0022000000000111ull: return "InternalPOSIXErrorEIDRM";
    case 0x0022000000000112ull: return "InternalPOSIXErrorEINPROGRESS";
    case 0x0022000000000113ull: return "InternalPOSIXErrorEISCONN";
    case 0x0022000000000114ull: return "InternalPOSIXErrorELOOP";
    case 0x0022000000000115ull: return "InternalPOSIXErrorEMSGSIZE";
    case 0x0022000000000116ull: return "InternalPOSIXErrorENETDOWN";
    case 0x0022000000000117ull: return "InternalPOSIXErrorENETRESET";
    case 0x0022000000000118ull: return "InternalPOSIXErrorENETUNREACH";
    case 0x0022000000000119ull: return "InternalPOSIXErrorENOBUFS";
    case 0x0022000000000120ull: return "InternalPOSIXErrorENODATA";
    case 0x0022000000000121ull: return "InternalPOSIXErrorENOLINK";
    case 0x0022000000000122ull: return "InternalPOSIXErrorENOMSG";
    case 0x0022000000000123ull: return "InternalPOSIXErrorENOPROTOOPT";
    case 0x0022000000000124ull: return "InternalPOSIXErrorENOSR";
    case 0x0022000000000125ull: return "InternalPOSIXErrorENOSTR";
    case 0x0022000000000126ull: return "InternalPOSIXErrorENOTCONN";
    case 0x0022000000000127ull: return "InternalPOSIXErrorENOTRECOVERABLE";
    case 0x0022000000000128ull: return "InternalPOSIXErrorENOTSOCK";
    case 0x0022000000000129ull: return "InternalPOSIXErrorENOTSUP";
    case 0x0022000000000130ull: return "InternalPOSIXErrorEOPNOTSUPP";
    case 0x0022000000000131ull: return "InternalPOSIXErrorEOTHER";
    case 0x0022000000000132ull: return "InternalPOSIXErrorEOVERFLOW";
    case 0x0022000000000133ull: return "InternalPOSIXErrorEOWNERDEAD";
    case 0x0022000000000134ull: return "InternalPOSIXErrorEPROTO";
    case 0x0022000000000135ull: return "InternalPOSIXErrorEPROTONOSUPPORT";
    case 0x0022000000000136ull: return "InternalPOSIXErrorEPROTOTYPE";
    case 0x0022000000000137ull: return "InternalPOSIXErrorETIME";
    case 0x0022000000000138ull: return "InternalPOSIXErrorETIMEDOUT";
    case 0x0022000000000140ull: return "InternalPOSIXErrorEWOULDBLOCK";
    case 0x0022000100000001ull: return "InternalPOSIXErrorEAI_ADDRFAMILY";
    case 0x0022000100000002ull: return "InternalPOSIXErrorEAI_AGAIN";
    case 0x0022000100000003ull: return "InternalPOSIXErrorEAI_BADFLAGS";
    case 0x0022000100000004ull: return "InternalPOSIXErrorEAI_FAIL";
    case 0x0022000100000005ull: return "InternalPOSIXErrorEAI_FAMILY";
    case 0x0022000100000006ull: return "InternalPOSIXErrorEAI_MEMORY";
    case 0x0022000100000007ull: return "InternalPOSIXErrorEAI_NODATA";
    case 0x0022000100000008ull: return "InternalPOSIXErrorEAI_NONAME";
    case 0x0022000100000009ull: return "InternalPOSIXErrorEAI_SERVICE";
    case 0x0022000100000010ull: return "InternalPOSIXErrorEAI_SOCKTYPE";
    case 0x0022000100000011ull: return "InternalPOSIXErrorEAI_SYSTEM";
    case 0x0022000100000012ull: return "InternalPOSIXErrorEAI_BADHINTS";
    case 0x0022000100000013ull: return "InternalPOSIXErrorEAI_PROTOCOL";
    case 0x0022000100000014ull: return "InternalPOSIXErrorEAI_OVERFLOW";
    case 0x0023000000000000ull: return "InternalMacError";
    case 0x0023000000000003ull: return "InternalMacUnexpectedStreamEndError";
    case 0x0023000000000002ull: return "InternalMacHttpParseError";
    case 0x0023000000000001ull: return "InternalMacCreateError";
    case 0x0023000000050000ull: return "InternalMacStreamSOCKSError";
    case 0x0023000000050002ull: return "InternalMacStreamSOCKSErrorBadState";
    case 0x0023000000050001ull: return "InternalMacStreamSOCKSErrorBadResponseAddr";
    case 0x0023000000050003ull: return "InternalMacStreamSOCKSErrorUnknownClientVersion";
    case 0x002300000005025Dull: return "InternalMacStreamSOCKSResponseErrorIdConflict";
    case 0x002300000005025Cull: return "InternalMacStreamSOCKSResponseErrorIdentdFailed";
    case 0x002300000005025Bull: return "InternalMacStreamSOCKSResponseErrorRequestFailed";
    case 0x0023000000050200ull: return "InternalMacStreamSOCKSResponseError";
    case 0x0023000000050100ull: return "InternalMacStreamSOCKSVersionCodeError";
    case 0x0023000000050300ull: return "InternalMacStreamSOCKSUserPassError";
    case 0x0023000000060000ull: return "InternalMacStreamNetDBError";
    case 0x0023000000050400ull: return "InternalMacStreamSOCKSMethodError";
    case 0x0023000100009800ull: return "InternalMacSSLProtocol";
    case 0x0023000100009801ull: return "InternalMacSSLNegotiation";
    case 0x0023000100009802ull: return "InternalMacSSLFatalAlert";
    case 0x0023000100009803ull: return "InternalMacSSLWouldBlock";
    case 0x0023000100009804ull: return "InternalMacSSLSessionNotFound";
    case 0x0023000100009805ull: return "InternalMacSSLClosedGraceful";
    case 0x0023000100009806ull: return "InternalMacSSLClosedAbort";
    case 0x0023000100009807ull: return "InternalMacSSLXCertChainInvalid";
    case 0x0023000100009808ull: return "InternalMacSSLBadCert";
    case 0x0023000100009809ull: return "InternalMacSSLCrypto";
    case 0x0023000100009810ull: return "InternalMacSSLInternal";
    case 0x0023000100009811ull: return "InternalMacSSLModuleAttach";
    case 0x0023000100009812ull: return "InternalMacSSLUnknownRootCert";
    case 0x0023000100009813ull: return "InternalMacSSLNoRootCert";
    case 0x0023000100009814ull: return "InternalMacSSLCertExpired";
    case 0x0023000100009815ull: return "InternalMacSSLCertNotYetValid";
    case 0x0023000100009816ull: return "InternalMacSSLClosedNoNotify";
    case 0x0023000100009817ull: return "InternalMacSSLBufferOverflow";
    case 0x0023000100009818ull: return "InternalMacSSLBadCipherSuite";
    case 0x0023000100009819ull: return "InternalMacSSLPeerUnexpectedMsg";
    case 0x0023000100009820ull: return "InternalMacSSLPeerBadRecordMac";
    case 0x0023000100009821ull: return "InternalMacSSLPeerDecryptionFail";
    case 0x0023000100009822ull: return "InternalMacSSLPeerRecordOverflow";
    case 0x0023000100009823ull: return "InternalMacSSLPeerDecompressFail";
    case 0x0023000100009824ull: return "InternalMacSSLPeerHandshakeFail";
    case 0x0023000100009825ull: return "InternalMacSSLPeerBadCert";
    case 0x0023000100009826ull: return "InternalMacSSLPeerUnsupportedCert";
    case 0x0023000100009827ull: return "InternalMacSSLPeerCertRevoked";
    case 0x0023000100009828ull: return "InternalMacSSLPeerCertExpired";
    case 0x0023000100009829ull: return "InternalMacSSLPeerCertUnknown";
    case 0x0023000100009830ull: return "InternalMacSSLIllegalParam";
    case 0x0023000100009831ull: return "InternalMacSSLPeerUnknownCA";
    case 0x0023000100009832ull: return "InternalMacSSLPeerAccessDenied";
    case 0x0023000100009833ull: return "InternalMacSSLPeerDecodeError";
    case 0x0023000100009834ull: return "InternalMacSSLPeerDecryptError";
    case 0x0023000100009835ull: return "InternalMacSSLPeerExportRestriction";
    case 0x0023000100009836ull: return "InternalMacSSLPeerProtocolVersion";
    case 0x0023000100009837ull: return "InternalMacSSLPeerInsufficientSecurity";
    case 0x0023000100009838ull: return "InternalMacSSLPeerInternalError";
    case 0x0023000100009839ull: return "InternalMacSSLPeerUserCancelled";
    case 0x0023000100009840ull: return "InternalMacSSLPeerNoRenegotiation";
    case 0x0023000100009841ull: return "InternalMacSSLServerAuthCompleted";
    case 0x0023000100009842ull: return "InternalMacSSLClientCertRequested";
    case 0x0023000100009843ull: return "InternalMacSSLHostNameMismatch";
    case 0x0023000100009844ull: return "InternalMacSSLConnectionRefused";
    case 0x0023000100009845ull: return "InternalMacSSLDecryptionFail";
    case 0x0023000100009846ull: return "InternalMacSSLBadRecordMac";
    case 0x0023000100009847ull: return "InternalMacSSLRecordOverflow";
    case 0x0023000100009848ull: return "InternalMacSSLBadConfiguration";
    case 0x0023000100009849ull: return "InternalMacSSLLast";
    case 0x0024000000000000ull: return "GspInvalidSessionToken";
    case 0x0024000000000001ull: return "GspForbidden";
    case 0x0024000000000002ull: return "GspInvalidData";
    case 0x0024000000000003ull: return "GspInvalidDataOperation";
    case 0x0024000000000004ull: return "GspMaxProfileFiles";
    case 0x0024000000000005ull: return "GspUnprocessableRequestBody";
    case 0x0024000000000006ull: return "GspNotFound";
    case 0x0025000000000000ull: return "InternalLinuxError";
    case 0x0025000000000001ull: return "InternalLinuxUnsupportedProtocol";
    case 0x0025000000000002ull: return "InternalLinuxFailedInit";
    case 0x0025000000000003ull: return "InternalLinuxURLMalformed";
    case 0x0025000000000004ull: return "InternalLinuxCouldntResolveProxy";
    case 0x0025000000000005ull: return "InternalLinuxCouldntResolveHost";
    case 0x0025000000000006ull: return "InternalLinuxCouldntConnect";
    case 0x0025000000000007ull: return "InternalLinuxUnexpectedServerReply";
    case 0x0025000000000008ull: return "InternalLinuxRemoteAccessDenied";
    case 0x0025000000000009ull: return "InternalLinuxHttp2Error";
    case 0x002500000000000Aull: return "InternalLinuxQuoteError";
    case 0x002500000000000Bull: return "InternalLinuxHttpReturnedError";
    case 0x002500000000000Cull: return "InternalLinuxOutOfMemory";
    case 0x002500000000000Dull: return "InternalLinuxOperationTimeout";
    case 0x002500000000000Eull: return "InternalLinuxRangeError";
    case 0x002500000000000Full: return "InternalLinuxHttpPostError";
    case 0x0025000000000011ull: return "InternalLinuxSSLConnectError";
    case 0x0025000000000012ull: return "InternalLinuxFunctionNotFound";
    case 0x0025000000000013ull: return "InternalLinuxAbortedByCallback";
    case 0x0025000000000014ull: return "InternalLinuxBadFunctionError";
    case 0x0025000000000015ull: return "InternalLinuxInterfaceFailed";
    case 0x0025000000000016ull: return "InternalLinuxTooManyRedirects";
    case 0x0025000000000017ull: return "InternalLinuxPeerFailedVerification";
    case 0x0025000000000018ull: return "InternalLinuxSendError";
    case 0x0025000000000019ull: return "InternalLinuxReceiveError";
    case 0x002500000000001Aull: return "InternalLinuxSSLCertProblem";
    case 0x002500000000001Bull: return "InternalLinuxSSLCipher";
    case 0x002500000000001Cull: return "InternalLinuxSSLCACert";
    case 0x002500000000001Dull: return "InternalLinuxInvalidContentEncoding";
    case 0x002500000000001Eull: return "InternalLinuxSendFailRewind";
    case 0x002500000000001Full: return "InternalLinuxSSLEngineInitFailed";
    case 0x0025000000000020ull: return "InternalLinuxLoginDenied";
    case 0x0025000000000021ull: return "InternalLinuxConversionFailed";
    case 0x0025000000000022ull: return "InternalLinuxConversionRequired";
    case 0x0025000000000023ull: return "InternalLinuxSSLCACertInvalid";
    case 0x0025000000000024ull: return "InternalLinuxSSLShutdownFailed";
    case 0x0025000000000025ull: return "InternalLinuxSSLCRLInvalid";
    case 0x0025000000000026ull: return "InternalLinuxSSLIssuerError";
    case 0x0025000000000027ull: return "InternalLinuxNoConnectionAvailable";
    case 0x0025000000000028ull: return "InternalLinuxPinnedPublicKeyDoesntMatch";
    case 0x0025000000000029ull: return "InternalLinuxInvalidCertStatus";
    case 0x002500000000002Aull: return "InternalLinuxHTTP2StreamError";
    case 0x0026000000000000ull: return "GenericLoggingTooManyMessages";
    case 0x0026000000000001ull: return "GenericLoggingZeroMessages";
    default: return "Missing enum name";
    }
}
}   // namespace f4m_142679dc0
