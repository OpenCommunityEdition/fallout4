#include <chrono>
#include <stdarg.h>
#include "bscore/bsstring.h"
#include "bsmain/bslog.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsplatform/bsasyncrequest.h"
#include "bsplatform/bsbdkhelpers.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetlogger.h"
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accountauthenticationstatus.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/bneterror.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/bneterrorcallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/eventlog/eventlog.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"

extern SettingT<INISettingCollection> bEnableLocalLogging;
namespace { extern const char *szLogFileFolder; }
namespace { extern const char *szLogFileTitle; }
namespace BSPlatform {
const char *GetBNetResultString(BNetResult aeResult);
int QBizIntPlatformId();
}

SettingT<INISettingCollection> bEnableLocalLogging("bEnableLocalLogging:Bethesda.net", false);

namespace {

bool WriteLocalLogMessage(const char *apMessage, bool bShouldOutputToDebugConsole) {
    if (bEnableLocalLogging.Bool() && apMessage && *apMessage != 0) {
        static BSLog tLog(szLogFileTitle, szLogFileFolder, true, 4, 2048);
        return tLog.WriteEntry(apMessage, false);
    }
    return true;
}

bnet::EventLogType::Environment QEventLoggingEnv() {
    return BSPlatform::BSBNetLogger::QIsLiveEventLogging() ? bnet::EventLogType::LIVE : bnet::EventLogType::DEV;
}

}  // namespace

namespace BSPlatform {

int BSBNetLogger::QBizIntProductId() {
    return BSBethesdaPlatform::QInstance().Environment.QLoggingProductId();
}

bool BSBNetLogger::QIsLoggingEnabled() {
    return BSBethesdaPlatform::QInstance().Environment.QEnableLogging();
}

bool BSBNetLogger::QIsEventLoggingEnabled() {
    return BSBethesdaPlatform::QInstance().Environment.QEnableEventLogging() && !BSBethesdaPlatform::QInstance().IsEditor();
}

bool BSBNetLogger::QIsLiveEventLogging() {
    return BSBethesdaPlatform::QInstance().Environment.QIsLiveEventLogging();
}

__int64 BSBNetLogger::GetCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
}

void BSBNetLogger::BdkLoggerFn(bnet::LoggerSeverity aeLogLevel, bnet::LoggerChannel aeChannel, const char *apMessage) {}

void BSBNetLogger::SubmitRequestForLogging(unsigned __int64 aRequestId, const char *apRequestName) {
    if (QIsLoggingEnabled()) {
        BSAsyncRequestBase *asyncReq = BSBethesdaPlatform::QInstance().GetRequest(aRequestId);
        if (asyncReq)
            asyncReq->SetName(apRequestName);
    }
}

void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                            const bnet::BNetErrorResult &aErrorResult) {
    if (QIsLoggingEnabled()) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        if (ShouldLogBNetResult(eResult)) {
            char szLocalMessage[768] = "";
#ifdef BETAVERSION
            BSsprintf(szLocalMessage, sizeof(szLocalMessage), "BDK Internal Error: %s [Error: %s]", aErrorResult.GetMessage(),
                      GetBNetResultString(eResult));
#endif

            BSErrorLogInfo logErrorInfo(ErrorLogType::BdkInternal, 0, 0, 0, 0, 0, aeErrorCode, eResult, aOperationId);
            LogErrorToBNet(logErrorInfo, szLocalMessage);
        }
    }
}

#ifndef BETAVERSION
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                            const bnet::AccountAuthenticationStatus &arAuthenticationStatus) {
    if (QIsLoggingEnabled()) {
        unsigned int bdkCallCrc32 = 0;
        __int64 iTimestamp = 0;
        char szLocalMessage[768] = "";

        BSAsyncRequestBase *asyncReq = BSBethesdaPlatform::QInstance().GetRequest(aOperationId);
        if (asyncReq) {
            bdkCallCrc32 = asyncReq->GetNameCrc32();
            iTimestamp = asyncReq->GetCreateTime();
        }

        for (unsigned __int64 ndx = 0; ndx < bnet::AccountAuthenticationStatus::Count; ++ndx) {
            const bnet::AccountAuthenticationStatus::System &system =
                arAuthenticationStatus.GetSystem(static_cast<bnet::AccountAuthenticationStatus::SystemIndex>(ndx));

            if (system.GetSystemStatus() == bnet::AccountAuthenticationStatus::System::FailedActivation ||
                (system.GetSystemStatus() == bnet::AccountAuthenticationStatus::System::Activated &&
                 system.GetHttpStatus() >= BSBethesdaPlatform::QInstance().Environment.QMinHttpResonseStatusToLog())) {
                BNetResult eResult = GetBNetResult(system.GetError());
                if (ShouldLogBNetResult(eResult)) {
#ifdef BETAVERSION
                    const char *pRequestName = asyncReq ? asyncReq->GetName() : "";
                    BSsprintf(szLocalMessage, sizeof(szLocalMessage), "BDK Auth (%s) Request: %s [Error: %s] [Message: %s] [Info: %s]",
                              QSystemName(ndx), pRequestName, GetBNetResultString(eResult), system.GetServerMessage(),
                              system.GetAdditionalInformation());
#endif

                    BSErrorLogInfo logErrorInfo(ErrorLogType::BdkAuth, ndx, bdkCallCrc32, iTimestamp, system.GetHttpStatus(), system.GetHttpCode(),
                                                system.GetError(), eResult, aOperationId);
                    LogErrorToBNet(logErrorInfo, szLocalMessage);
                }
            }
        }
    }
}
#endif

void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                            const bnet::HttpResponseInfo &arHttpResponseInfo) {
    if (QIsLoggingEnabled()) {
        if (aeErrorCode != bnet::BNetError::Success ||
            arHttpResponseInfo.GetStatus() >= BSBethesdaPlatform::QInstance().Environment.QMinHttpResonseStatusToLog()) {
            BNetResult eResult = GetBNetResult(aeErrorCode);
            if (ShouldLogBNetResult(eResult)) {
                unsigned int bdkCallCrc32 = 0;
                __int64 iTimestamp = 0;
                char szLocalMessage[768] = "";

                BSAsyncRequestBase *asyncReq = BSBethesdaPlatform::QInstance().GetRequest(aOperationId);
                if (asyncReq) {
                    bdkCallCrc32 = asyncReq->GetNameCrc32();
                    iTimestamp = asyncReq->GetCreateTime();
                }

#ifdef BETAVERSION
                BSsprintf(szLocalMessage, sizeof(szLocalMessage), "BDK Request: %s [Error: %s] [Message: %s] [Info: %s]",
                          asyncReq ? asyncReq->GetName() : "", GetBNetResultString(eResult), arHttpResponseInfo.GetServerMessage(),
                          arHttpResponseInfo.GetAdditionalInformation());
#endif

                BSErrorLogInfo logErrorInfo(ErrorLogType::BdkStandardHttp, 0, bdkCallCrc32, iTimestamp, arHttpResponseInfo.GetStatus(),
                                            arHttpResponseInfo.GetCode(), aeErrorCode, eResult, aOperationId);
                LogErrorToBNet(logErrorInfo, szLocalMessage);
            }
        }
    }
}

void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char *apResponseMessage) {
    if (QIsLoggingEnabled()) {
        if (ShouldLogBNetResult(aeResult)) {
            unsigned int bdkCallCrc32 = 0;
            __int64 iTimestamp = 0;
            char szLocalMessage[768] = "";

            BSAsyncRequestBase *asyncReq = BSBethesdaPlatform::QInstance().GetRequest(aOperationId);
            if (asyncReq) {
                bdkCallCrc32 = asyncReq->GetNameCrc32();
                iTimestamp = asyncReq->GetCreateTime();
            }

#ifdef BETAVERSION
            BSsprintf(szLocalMessage, sizeof(szLocalMessage), "BDK Request: %s [Error: %s] [Message: %s]", asyncReq ? asyncReq->GetName() : "",
                      GetBNetResultString(aeResult), apResponseMessage);
#endif

            BSErrorLogInfo logErrorInfo(ErrorLogType::BdkStandardHttp, 0, bdkCallCrc32, iTimestamp, 0, 0, bnet::BNetError::Unknown, aeResult,
                                        aOperationId);
            LogErrorToBNet(logErrorInfo, szLocalMessage);
        }
    }
}

bool BSBNetLogger::ShouldLogBNetResult(BNetResult aeResult) {
    bool bresult = true;
    if (BSBethesdaPlatform::QInstance().Environment.QMinHttpResonseStatusToLog() >= 0) {
        switch (aeResult) {
        case BNET_CANCELLED:
        case BNET_ACCOUNT_NOT_LINKED:
        case BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN:
            bresult = false;
            break;
        }
    }
    return bresult;
}

void LogErrorToBNet(const BSErrorLogInfo &aErrorInfo, const char *apLocalOnlyMessage) {
    if (!BSBethesdaPlatform::QInstance().IsInitialized())
        LogLocalOnlyMessage("LogErrorToBNet: BNet not initialized");

    if (BSBNetLogger::QIsLoggingEnabled()) {
        char szBuffer[1280] = "";

        __int64 iTimestamp = aErrorInfo.iOperationTimestamp;
        if (!iTimestamp)
            iTimestamp = BSBNetLogger::GetCurrentTimestamp();

        const int iVersion = 1;
        switch (aErrorInfo.eErrorType) {
        case ErrorLogType::BdkInternal:
        case ErrorLogType::BdkAuth:
        case ErrorLogType::BdkStandardHttp:
            BSsprintf(szBuffer, sizeof(szBuffer), "%u.%u.%I64i.%u.%d.%d.%u.%u.%I64u.%I64i", iVersion, aErrorInfo.eErrorType,
                      aErrorInfo.iErrorTypeParam, aErrorInfo.uCallNameCrc32, aErrorInfo.iBdkHttpStatus, aErrorInfo.iBdkHttpCode,
                      static_cast<unsigned int>(aErrorInfo.eBdkErrorCode), aErrorInfo.eBdkResult, aErrorInfo.uBdkOperationId, iTimestamp);
            break;
        case ErrorLogType::ClientSpecific:
            BSsprintf(szBuffer, sizeof(szBuffer), "%u.%u.%I64i.%u.%I64u.%I64u.%I64u.%I64u.%I64u.%I64i", iVersion, aErrorInfo.eErrorType,
                      aErrorInfo.iErrorTypeParam, aErrorInfo.uCallNameCrc32, aErrorInfo.clientParamArray[0], aErrorInfo.clientParamArray[1],
                      aErrorInfo.clientParamArray[2], aErrorInfo.clientParamArray[3], aErrorInfo.clientParamArray[4], iTimestamp);
            break;
        }

        if (!BSstrempty(szBuffer)) {
            bnet::EventLog::CollectErrorData(szBuffer);

            if (!BSstrempty(apLocalOnlyMessage)) {
                char szLocalBuffer[1280] = "";
                strcat_s(szLocalBuffer, sizeof(szLocalBuffer), apLocalOnlyMessage);
                strcat_s(szLocalBuffer, sizeof(szLocalBuffer), " (");
                strcat_s(szLocalBuffer, sizeof(szLocalBuffer), szBuffer);
                strcat_s(szLocalBuffer, sizeof(szLocalBuffer), ")");

                WriteLocalLogMessage(szLocalBuffer, true);
            } else {
                WriteLocalLogMessage(szBuffer, true);
            }
        }
    }
}

#ifndef BETAVERSION
void LogEventToBNet(const BSEventLogInfo &aEventInfo, const char *apLocalOnlyMessage) {
    if (!BSBethesdaPlatform::QInstance().IsInitialized())
        LogLocalOnlyMessage("LogEventToBNet: BNet not initialized");

    if (BSBNetLogger::QIsEventLoggingEnabled()) {
        __int64 iTimestamp = aEventInfo.iTimestamp;
        if (!iTimestamp)
            iTimestamp = BSBNetLogger::GetCurrentTimestamp();

        if (aEventInfo.eEventType == EventLogType::ClientSpecific) {
            char szHeader[2048] = "";
            char szSessionId[260] = "null";

            if (!BSstrempty(aEventInfo.sSessionId.QString()))
                BSsprintf(szSessionId, sizeof(szSessionId), "\"%s\"", aEventInfo.sSessionId.QString());

            BSsprintf(szHeader, sizeof(szHeader),
                      "{ \"event_type\": \"%s\", \"product_id\": %d, \"environment\": \"%s\", \"platform_id\": %d, \"player_ip\": null, "
                      "\"server_ip\": null, \"server_source\": null, \"server_version\": null, \"game_version\": \"%s\", \"timestamp\": %I64i, "
                      "\"timestamp_ms\": %I64i, \"session_id\": %s }",
                      aEventInfo.sBizIntEventType.QString(), BSBNetLogger::QBizIntProductId(),
                      bnet::EventLogType::EnvironmentEnumToString(QEventLoggingEnv()), QBizIntPlatformId(), "1.10.155.0", iTimestamp / 1000,
                      iTimestamp % 1000, szSessionId);

            bnet::EventLog::CollectLogData(aEventInfo.sBizIntEventType.QString(), QEventLoggingEnv(), szHeader, aEventInfo.sPayload.QString());
        }

        WriteLocalLogMessage(apLocalOnlyMessage, true);
    } else {
#ifdef BETAVERSION
        BSCoreMessage::DebugString("LogEventToBNet: Event logging disabled. Skipping event send.");
#endif
    }
}
#endif

void LogLocalOnlyMessage(const char *apFormat, ...) {
    if (BSBNetLogger::QIsLoggingEnabled() || !BSBethesdaPlatform::QInstance().IsInitialized()) {
        char szBuffer[1280] = "";

        va_list args;
        va_start(args, apFormat);
        vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
        va_end(args);

        WriteLocalLogMessage(szBuffer, true);
    }
}

}  // namespace BSPlatform
