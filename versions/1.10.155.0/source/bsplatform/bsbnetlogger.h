#pragma once
#include "bscore/bsstring.h"
#include "bsplatform/bsplatformenums.h"
#include "game/gameenums.h"

template <class T, int U> class DynamicMemoryManagementPol;
namespace bnet { class AccountAuthenticationStatus; class BNetErrorResult; class HttpResponseInfo; }

namespace BSPlatform {

enum class EventLogType : unsigned int {
    Unknown,
    ClientSpecific = 99,
};

struct BSErrorLogInfo {
    BSErrorLogInfo(BSPlatform::ErrorLogType aeErrorType, __int64 aiErrorTypeParam, unsigned int auCallNameCrc32, __int64 aiOperationTimestamp, __int64 aParam0, __int64 aParam1, __int64 aParam2, __int64 aParam3, __int64 aParam4) :
        eErrorType(aeErrorType),
        iErrorTypeParam(aiErrorTypeParam),
        uCallNameCrc32(auCallNameCrc32),
        iOperationTimestamp(aiOperationTimestamp),
        iBdkHttpStatus(0),
        iBdkHttpCode(0),
        eBdkErrorCode(bnet::BNetError::Success),
        eBdkResult(BNET_SUCCESS),
        uBdkOperationId(0) {
        clientParamArray[0] = aParam0;
        clientParamArray[1] = aParam1;
        clientParamArray[2] = aParam2;
        clientParamArray[3] = aParam3;
        clientParamArray[4] = aParam4;
    }
    BSErrorLogInfo(BSPlatform::ErrorLogType aeErrorType, __int64 aiErrorTypeParam, unsigned int auCallNameCrc32, __int64 aiOperationTimestamp, int aParam0, int aParam1, bnet::BNetError aParam2, BSPlatform::BNetResult aParam3, unsigned __int64 aParam4) :
        eErrorType(aeErrorType),
        iErrorTypeParam(aiErrorTypeParam),
        uCallNameCrc32(auCallNameCrc32),
        iOperationTimestamp(aiOperationTimestamp),
        iBdkHttpStatus(aParam0),
        iBdkHttpCode(aParam1),
        eBdkErrorCode(aParam2),
        eBdkResult(aParam3),
        uBdkOperationId(aParam4) {
        BSmemset(clientParamArray, 0, sizeof(clientParamArray));
    }
    BSErrorLogInfo();
    static const unsigned int uClientParamCount;
    BSPlatform::ErrorLogType eErrorType;  // 0x0
    __int64 iErrorTypeParam;  // 0x8
    unsigned int uCallNameCrc32;  // 0x10
    __int64 iOperationTimestamp;  // 0x18
    int iBdkHttpStatus;  // 0x20
    int iBdkHttpCode;  // 0x24
    bnet::BNetError eBdkErrorCode;  // 0x28
    BSPlatform::BNetResult eBdkResult;  // 0x30
    unsigned __int64 uBdkOperationId;  // 0x38
    __int64 clientParamArray[5];  // 0x40
};

struct BSEventLogInfo {
    BSEventLogInfo(BSPlatform::EventLogType aeEventType, __int64 aiTimestamp) : eEventType(aeEventType), iTimestamp(aiTimestamp) {}
    BSEventLogInfo();
    BSPlatform::EventLogType eEventType;  // 0x0
    __int64 iTimestamp;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sSessionId;  // 0x10
    BSStringT<char, -1, DynamicMemoryManagementPol> sBizIntEventType;  // 0x20
    BSStringT<char, -1, DynamicMemoryManagementPol> sPayload;  // 0x30
};

class BSBNetLogger {
public:
    static int QBizIntProductId();
    static bool QIsLoggingEnabled();
    static bool QIsEventLoggingEnabled();
    static bool QIsLiveEventLogging();
    static __int64 GetCurrentTimestamp();
    static void BdkLoggerFn(bnet::LoggerSeverity aeLogLevel, bnet::LoggerChannel aeChannel, const char * apMessage);
    static void SubmitRequestForLogging(unsigned __int64 aRequestId, const char * apRequestName);
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, BSPlatform::BNetResult aeErrorCode, const char * aErrorResult);
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo & aErrorResult);
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus & aErrorResult);
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::BNetErrorResult & aErrorResult);
private:
    static bool ShouldLogBNetResult(BSPlatform::BNetResult aeResult);
};

void LogErrorToBNet(const BSErrorLogInfo &aErrorInfo, const char *apLocalOnlyMessage);
void LogEventToBNet(const BSEventLogInfo &aEventInfo, const char *apLocalOnlyMessage);
void LogLocalOnlyMessage(const char *apFormat, ...);

}  // namespace BSPlatform
