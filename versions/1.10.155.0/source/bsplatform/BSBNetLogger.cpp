#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1425c3180
// BSPlatform::BSBNetLogger::GetCurrentTimestamp   bsbnetlogger.cpp:153
namespace f4m_1425c3190 {
extern "C" __declspec(dllimport) uint64_t _Xtime_get_ticks(void);

int64_t BSPlatform_BSBNetLogger_GetCurrentTimestamp()
{
    return (int64_t)_Xtime_get_ticks() / 10000;
}
}   // namespace f4m_1425c3190

// @f4 0x1425c31d0
// BSPlatform::BSBNetLogger::SubmitRequestForLogging   bsbnetlogger.cpp:193
namespace f4m_1425c31e0 {
extern "C" void* DAT_145a679f0;
extern "C" void* BSPlatform_BSBethesdaPlatform_GetRequest(void* self, void* arg);
extern "C" void BSPlatform_BSAsyncRequestBase_SetName(void* self, void* arg);

extern "C" void BSPlatform_BSBNetLogger_SubmitRequestForLogging(void* arg1, void* arg2)
{
    void* obj = DAT_145a679f0;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x54) != 0) {
        void* result = BSPlatform_BSBethesdaPlatform_GetRequest(obj, arg1);
        if (result != nullptr) {
            BSPlatform_BSAsyncRequestBase_SetName(result, arg2);
        }
    }
}
}   // namespace f4m_1425c31e0

// @f4 0x1425c3210
// BSPlatform::BSBNetLogger::SubmitResponseForLogging   bsbnetlogger.cpp:211
namespace f4m_1425c3220 {
namespace bnet
{
    enum BNetError : uint64_t { BNetError_None };
}

namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    struct BSErrorLogInfo
    {
        BSErrorLogInfo(uint64_t errorCode, uint32_t resultCode, void* sourceObject) throw()
            : kind(1), a08(0), a10(0), a18(0), a20(0), error(errorCode), result(resultCode), source(sourceObject),
              a40(0), a48(0), a50(0), a58(0), a60(0)
        {
        }
        uint32_t kind;          // 0x00
        uint64_t a08;           // 0x08
        uint32_t a10;           // 0x10
        uint64_t a18;           // 0x18
        uint64_t a20;           // 0x20
        uint64_t error;         // 0x28
        uint32_t result;        // 0x30
        void* source;           // 0x38
        uint64_t a40;           // 0x40
        uint64_t a48;           // 0x48
        uint64_t a50;           // 0x50
        uint64_t a58;           // 0x58
        uint64_t a60;           // 0x60
    };

    class BSBNetEnvironment
    {
    public:
        int QMinHttpResonseStatusToLog() const;
        char data[0x44];
    };

    BNetResult GetBNetResult(bnet::BNetError error);
    void LogErrorToBNet(const BSErrorLogInfo& info, const char* message);
}

struct EnvHolder_1425c3220
{
    char pad00[0x10];
    BSPlatform::BSBNetEnvironment env;      // 0x10
    uint8_t enabled;                        // 0x54
};

extern EnvHolder_1425c3220* DAT_145a679f0;

void BSPlatform_BSBNetLogger_SubmitResponseForLogging(void* source, bnet::BNetError error)
{
    if (DAT_145a679f0->enabled)
    {
        BSPlatform::BNetResult result = BSPlatform::GetBNetResult(error);
        if (DAT_145a679f0->env.QMinHttpResonseStatusToLog() < 0 || (result != 0x6b && result != 0xf && result != 0x78))
        {
            char message[0x300] = { 0 };
            BSPlatform::BSErrorLogInfo info(error, result, source);
            BSPlatform::LogErrorToBNet(info, message);
        }
    }
}
}   // namespace f4m_1425c3220

// @f4 0x1425c3310
// BSPlatform::BSBNetLogger::SubmitResponseForLogging   bsbnetlogger.cpp:247
namespace f4m_1425c3320 {
namespace bnet {
enum BNetError { BNET_OK = 0 };
}

namespace BSPlatform {
enum BNetResult {};

struct BSErrorLogInfo {
  unsigned int eType;
  unsigned __int64 uiId;
  unsigned int uiCode;
  __int64 iTimestamp;
  int iHttpStatus;
  int iDetail;
  __int64 iBNetError;
  BNetResult eResult;
  unsigned __int64 uiOperationId;
  unsigned __int64 Parameters[5];
};

struct AsyncRequest {
  char pad00[0x28];
  __int64 iTimestamp;
  char pad30[0x8];
  unsigned int uiCode;
};

struct ResponseStatus {
  int eState;
  __int64 iBNetError;
  int iHttpStatus;
  int iDetail;
  char pad18[0x258 - 0x18];
};

struct AccountAuthenticationStatus {
  ResponseStatus Responses[5];
};

struct BSBNetEnvironment {
  char pad[1];
};

struct BSBethesdaPlatform {
  char pad00[0x10];
  BSBNetEnvironment Environment;
  char pad11[0x54 - 0x11];
  bool bInitialized;
};

struct BSBNetLogger {
  static void SubmitResponseForLogging(
      unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
      const AccountAuthenticationStatus &arAuthenticationStatus);
};
} // namespace BSPlatform

extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;
extern BSPlatform::AsyncRequest *BSPlatform_BSBethesdaPlatform_GetRequest(
    BSPlatform::BSBethesdaPlatform *self, unsigned __int64 auiRequestId);
extern int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(BSPlatform::BSBNetEnvironment *self);
extern BSPlatform::BNetResult BSPlatform_GetBNetResult(__int64 aeErrorCode);
extern void BSPlatform_LogErrorToBNet(const BSPlatform::BSErrorLogInfo &aErrorInfo,
                          const char *apLocalOnlyMessage);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c3320
void BSBNetLogger::SubmitResponseForLogging(
    unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
    const AccountAuthenticationStatus &arAuthenticationStatus) {
  if (!DAT_145a679f0->bInitialized)
    return;
  unsigned int uiCode = 0;
  __int64 iTimestamp = 0;
  char szLocalMessage[768] = "";
  AsyncRequest *pRequest = BSPlatform_BSBethesdaPlatform_GetRequest(DAT_145a679f0, aOperationId);
  if (pRequest) {
    uiCode = pRequest->uiCode;
    iTimestamp = pRequest->iTimestamp;
  }
  for (unsigned __int64 i = 0; i < 5; ++i) {
    const ResponseStatus &rResponse =
        arAuthenticationStatus.Responses[(int)i];
    int eState = rResponse.eState;
    if (eState != 1) {
      if (eState != 0)
        continue;
      int iHttpStatus = rResponse.iHttpStatus;
      if (iHttpStatus < BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&DAT_145a679f0->Environment))
        continue;
    }
    {
      BNetResult eResult = BSPlatform_GetBNetResult(rResponse.iBNetError);
      if (BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&DAT_145a679f0->Environment) < 0 ||
          (eResult != 0x6b && eResult != 0xf && eResult != 0x78)) {
        BSErrorLogInfo logErrorInfo = {2,
                                       i,
                                       uiCode,
                                       iTimestamp,
                                       rResponse.iHttpStatus,
                                       rResponse.iDetail,
                                       rResponse.iBNetError,
                                       eResult,
                                       aOperationId};
        BSPlatform_LogErrorToBNet(logErrorInfo, szLocalMessage);
      }
    }
  }
}
} // namespace BSPlatform
}   // namespace f4m_1425c3320

// @f4 0x1425c34a0
// BSPlatform::BSBNetLogger::SubmitResponseForLogging   bsbnetlogger.cpp:309
namespace f4m_1425c34b0 {
namespace bnet {
enum BNetError : __int64 { BNET_OK = 0 };

class HttpResponseInfo {
public:
  int iHttpStatus;
  int iDetail;
};
} // namespace bnet

namespace BSPlatform {
enum BNetResult {};

struct BSErrorLogInfo {
  unsigned int eType;
  unsigned __int64 uiId;
  unsigned int uiCode;
  __int64 iTimestamp;
  int iHttpStatus;
  int iDetail;
  __int64 iBNetError;
  BNetResult eResult;
  unsigned __int64 uiOperationId;
  unsigned __int64 Parameters[5];
};

struct AsyncRequest {
  char pad00[0x28];
  __int64 iTimestamp;
  char pad30[0x8];
  unsigned int uiCode;
};

struct BSBNetEnvironment {
  char pad[1];
};

struct BSBethesdaPlatform {
  char pad00[0x10];
  BSBNetEnvironment Environment;
  char pad11[0x54 - 0x11];
  bool bInitialized;
};

struct BSBNetLogger {
  static void SubmitResponseForLogging(unsigned __int64 aOperationId,
                                       bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo &arHttpResponseInfo);
};
} // namespace BSPlatform

extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;
extern BSPlatform::AsyncRequest *BSPlatform_BSBethesdaPlatform_GetRequest(BSPlatform::BSBethesdaPlatform *self,
                                               unsigned __int64 auiRequestId);
extern int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(BSPlatform::BSBNetEnvironment *self);
extern BSPlatform::BNetResult BSPlatform_GetBNetResult(bnet::BNetError aeErrorCode);
extern void BSPlatform_LogErrorToBNet(const BSPlatform::BSErrorLogInfo &aErrorInfo,
                          const char *apLocalOnlyMessage);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c34b0
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId,
                                            bnet::BNetError aeErrorCode,
                                            const bnet::HttpResponseInfo &arHttpResponseInfo) {
  if (!DAT_145a679f0->bInitialized)
    return;
  if (aeErrorCode == 0) {
    int iHttpStatus = arHttpResponseInfo.iHttpStatus;
    if (iHttpStatus < BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&DAT_145a679f0->Environment))
      return;
  }
  BNetResult eResult = BSPlatform_GetBNetResult(aeErrorCode);
  if (BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&DAT_145a679f0->Environment) >= 0 &&
      (eResult == 0x6b || eResult == 0xf || eResult == 0x78))
    return;
  unsigned int uiCode = 0;
  __int64 iTimestamp = 0;
  char szLocalMessage[768] = "";
  AsyncRequest *pRequest = BSPlatform_BSBethesdaPlatform_GetRequest(DAT_145a679f0, aOperationId);
  if (pRequest) {
    uiCode = pRequest->uiCode;
    iTimestamp = pRequest->iTimestamp;
  }
  BSErrorLogInfo logErrorInfo = {3,
                                 0,
                                 uiCode,
                                 iTimestamp,
                                 arHttpResponseInfo.iHttpStatus,
                                 arHttpResponseInfo.iDetail,
                                 aeErrorCode,
                                 eResult,
                                 aOperationId};
  BSPlatform_LogErrorToBNet(logErrorInfo, szLocalMessage);
}
} // namespace BSPlatform
}   // namespace f4m_1425c34b0

// @f4 0x1425c3600
// BSPlatform::BSBNetLogger::SubmitResponseForLogging   bsbnetlogger.cpp:360
namespace f4m_1425c3610 {
namespace BSPlatform {
struct BSBethesdaPlatform;
}
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
namespace BSPlatform {
enum BNetResult { BNET_RESULT_NONE = 0 };

class BSAsyncRequestBase {
public:
	char pad[0x28];
	const char* url;
	char pad2[0x8];
	int requestType;
};

struct BSErrorLogInfo {
	int severity;
	void* context;
	int requestType;
	const char* url;
	const char* reserved;
	unsigned __int64 flags;
	int result;
	unsigned __int64 operationId;
	unsigned __int64 extra[5];
};

struct BSBNetEnvironment {
	int QMinHttpResonseStatusToLog() const;
};

struct BSBethesdaPlatform {
	char pad[0x10];
	char envStorage[0x44];
	bool loggingEnabled;
	friend struct BSBNetLogger;
private:
	BSAsyncRequestBase* GetRequest(unsigned __int64 id) const;
};


void LogErrorToBNet(const BSErrorLogInfo& info, const char* msg);

struct BSBNetLogger {
	static void SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char* apResponseMessage);
};

// src: PC_PDB_2019 0x1425c3610
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char* apResponseMessage)
{
	if (!DAT_145a679f0->loggingEnabled)
		return;
	if (reinterpret_cast<const BSBNetEnvironment*>(DAT_145a679f0->envStorage)->QMinHttpResonseStatusToLog() >= 0 && (aeResult == 0x6b || aeResult == 0xf || aeResult == 0x78))
		return;
	int requestType = 0;
	const char* url = 0;
	char szLocalMessage[0x300];
	szLocalMessage[0] = 0;
	memset(szLocalMessage + 1, 0, 0x2ff);
	BSAsyncRequestBase* request = DAT_145a679f0->GetRequest(aOperationId);
	if (request) {
		requestType = request->requestType;
		url = request->url;
	}
	BSErrorLogInfo logErrorInfo;
	logErrorInfo.flags = 0x1000000000000ull;
	logErrorInfo.severity = 3;
	logErrorInfo.context = 0;
	logErrorInfo.requestType = requestType;
	logErrorInfo.url = url;
	logErrorInfo.reserved = 0;
	memset(logErrorInfo.extra, 0, sizeof(logErrorInfo.extra));
	logErrorInfo.result = aeResult;
	logErrorInfo.operationId = aOperationId;
	LogErrorToBNet(logErrorInfo, szLocalMessage);
}
}
}   // namespace f4m_1425c3610

// @f4 0x1425c3730
// BSPlatform::BSBNetLogger::ShouldLogBNetResult   bsbnetlogger.cpp:406
namespace f4m_1425c3740 {
extern "C" void* DAT_145a679f0;
extern "C" int32_t BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(void* self);

extern "C" bool BSPlatform_BSBNetLogger_ShouldLogBNetResult(uint32_t code)
{
    int32_t result = BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(reinterpret_cast<uint8_t*>(DAT_145a679f0) + 0x10);
    if (result >= 0) {
        if (code == 0xF || code == 0x6B || code == 0x78) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1425c3740

// @f4 0x1425c3780
// BSPlatform::LogErrorToBNet   bsbnetlogger.cpp:434
namespace f4m_1425c3790 {
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks();

struct BNetState {
  char startup[10];
  bool initialized;
  char configuration[73];
  bool logErrors;
};
extern BNetState *DAT_145a679f0;
struct BNetError {
  unsigned type;
  __int64 id;
  unsigned code;
  __int64 timestamp;
  int result, detail;
  unsigned service;
  unsigned requestInfo;
  unsigned request;
  unsigned __int64 identifier;
  unsigned __int64 parameters[5];
};
struct LogRequest {
  void *entry, *context, *owner;
};
extern void BSPlatform_LogLocalOnlyMessage(const char *);
extern void BSsprintf(char *, size_t, const char *, ...);
extern void bnet_EventLog_CollectErrorData(LogRequest *, const char *);
extern void impl_Observer_Release(LogRequest *);
extern void WriteLocalLogMessage_f(const char *, bool);

// src: LogErrorToBNet diagnostic and serialized error formats
void BSPlatform_LogErrorToBNet(const BNetError &error, const char *message) {
  if (!DAT_145a679f0->initialized)
    BSPlatform_LogLocalOnlyMessage("LogErrorToBNet: BNet not initialized");
  if (!DAT_145a679f0->logErrors)
    return;
  char report[1280] = "";
  __int64 timestamp =
      error.timestamp ? error.timestamp : _Xtime_get_ticks() / 10000;
  switch (error.type) {
  case 1:
  case 2:
  case 3:
    BSsprintf(report, sizeof(report),
                  "%u.%u.%I64i.%u.%d.%d.%u.%u.%I64u.%I64i", 1u, error.type,
                  error.id, error.code, error.result, error.detail,
                  error.service, error.request, error.identifier, timestamp);
    break;
  case 99:
    BSsprintf(report, sizeof(report),
                  "%u.%u.%I64i.%u.%I64u.%I64u.%I64u.%I64u.%I64u.%I64i", 1u,
                  error.type, error.id, error.code, error.parameters[0],
                  error.parameters[1], error.parameters[2], error.parameters[3],
                  error.parameters[4], timestamp);
    break;
  }
  if (report[0]) {
    LogRequest request;
    bnet_EventLog_CollectErrorData(&request, report);
    impl_Observer_Release(&request);
    if (message && *message) {
      char description[1280] = "";
      strcat_s(description, sizeof(description), message);
      strcat_s(description, sizeof(description), " (");
      strcat_s(description, sizeof(description), report);
      strcat_s(description, sizeof(description), ")");
      WriteLocalLogMessage_f(description, true);
    } else {
      WriteLocalLogMessage_f(report, true);
    }
  }
}
}   // namespace f4m_1425c3790

// @f4 0x1425c39b0
// BSPlatform::LogEventToBNet   bsbnetlogger.cpp:522
namespace f4m_1425c39c0 {
namespace BSPlatform {
struct BSEventLogInfo {
  int type;
  __int64 timestamp;
  const char *sessionId;
  const char *category;
  const char *eventType;
  const char *source;
  const char *payload;
};
struct LogState {
  char platformState[10];
  bool initialized;
  bool disabled;
  char productState[68];
  int productId;
  char environmentState[8];
  bool loggingEnabled;
  bool production;
};
struct LogRequest {
  void *request;
  void *owner;
  void *state;
};
} // namespace BSPlatform
extern BSPlatform::LogState * __restrict DAT_145a679f0;
extern void BSPlatform_LogLocalOnlyMessage(const char *);
extern int BSPlatform_QBizIntPlatformId();
extern const char *bnet_EventLogType_EnvironmentEnumToString(uint32_t);
extern void bnet_EventLog_CollectLogData(BSPlatform::LogRequest *, const char *, unsigned int,
                          const char *, const char *);
extern void impl_Observer_Release(BSPlatform::LogRequest *);
extern void WriteLocalLogMessage_f(const char *, uint8_t);
int FormatTextBuffer(char *, size_t, const char *, ...);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c39c0
void LogEventToBNet(const BSEventLogInfo &aEventInfo,
                    const char *apLocalOnlyMessage) {
  if (!DAT_145a679f0->initialized)
    BSPlatform_LogLocalOnlyMessage("LogEventToBNet: BNet not initialized");
  if (DAT_145a679f0->loggingEnabled && !DAT_145a679f0->disabled) {
    __int64 timestamp = aEventInfo.timestamp;
    if (!timestamp)
      timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::system_clock::now().time_since_epoch())
                      .count();
    if (aEventInfo.type == 99) {
      char szHeader[2048] = "";
      char szSessionId[260] = "null";
      if (aEventInfo.sessionId && *aEventInfo.sessionId)
        FormatTextBuffer(szSessionId, sizeof(szSessionId), "\"%s\"",
                         aEventInfo.sessionId);
      bool production = DAT_145a679f0->production;
      int productId = DAT_145a679f0->productId;
      __int64 milliseconds;
      const char *eventType = aEventInfo.eventType ? aEventInfo.eventType : "";
      milliseconds = timestamp % 1000;
      FormatTextBuffer(
          szHeader, sizeof(szHeader),
          "{ \"event_type\": \"%s\", \"product_id\": %d, \"environment\": "
          "\"%s\", \"platform_id\": %d, \"player_ip\": null, \"server_ip\": "
          "null, \"server_source\": null, \"server_version\": null, "
          "\"game_version\": \"%s\", \"timestamp\": %I64i, \"timestamp_ms\": "
          "%I64i, \"session_id\": %s }",
          eventType, productId, bnet_EventLogType_EnvironmentEnumToString(production ? 1 : 0),
          BSPlatform_QBizIntPlatformId(), "1.10.163.0", (timestamp / 1000), milliseconds, szSessionId);
      const char * data;
      auto t1 = aEventInfo.payload;
      data = aEventInfo.payload ? t1 : "";
      bool live = DAT_145a679f0->production;
      const char *name = aEventInfo.eventType ? aEventInfo.eventType : "";
      LogRequest request;
      bnet_EventLog_CollectLogData(&request, name, live ? 1 : 0, szHeader, data);
      impl_Observer_Release(&request);
    }
    WriteLocalLogMessage_f(apLocalOnlyMessage, true);
  }
}
} // namespace BSPlatform
}   // namespace f4m_1425c39c0

// @f4 0x1425c3c40
// BSPlatform::LogLocalOnlyMessage   bsbnetlogger.cpp:586
namespace f4m_1425c3c50 {
extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char*, size_t, const char*, va_list);

extern const char* DAT_1438b2890;
extern const char* DAT_1438b2898;
extern bool DAT_1438b28b8;

// src: PC_PDB_2019 0x141cf37f0
class BSLog
{
public:
    bool WriteEntry(const char*, bool);
};

extern BSLog* BSLog_ctor(BSLog*, const char*, const char*, bool, unsigned int, unsigned int);
extern BSLog tLog_f;
extern "C" void WriteLocalLogMessage_5_destroy_tLog();

namespace
{
    // src: reasoned from the local log constructor and exit registration
    struct LocalLogRegistration
    {
        LocalLogRegistration()
        {
            BSLog_ctor(&tLog_f, DAT_1438b2890, DAT_1438b2898, true, 4, 2048);
            atexit(WriteLocalLogMessage_5_destroy_tLog);
        }
    };

    // src: PC_PDB_2019 0x1425c3c50
    bool WriteLocalLogMessage(const char* apMessage, bool abFlush)
    {
        if (DAT_1438b28b8 && *apMessage) {
            static LocalLogRegistration registration;
            return tLog_f.WriteEntry(apMessage, abFlush);
        }
        return false;
    }
}

namespace BSPlatform
{
    // src: reasoned from the two flags that gate local logging
    class BSBethesdaPlatform
    {
    public:
        uint64_t unk00;
        uint16_t unk08;
        bool suppressLocalLog;
        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint32_t unk50;
        bool forceLocalLog;
    };
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

namespace BSPlatform
{
    // src: PC_PDB_2019 0x1425c3c50
    void LogLocalOnlyMessage(const char* apFormat, ...)
    {
        BSBethesdaPlatform* pinstanceS = DAT_145a679f0;
        if (pinstanceS->forceLocalLog || !pinstanceS->suppressLocalLog) {
            char szBuffer[1280] = { 0 };
            va_list ap;
            va_start(ap, apFormat);
            vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, ap);
            va_end(ap);
            WriteLocalLogMessage(szBuffer, false);
        }
    }
}
}   // namespace f4m_1425c3c50

// @f4 0x1425c3d40
// `anonymous namespace'::WriteLocalLogMessage   bsbnetlogger.cpp:61
namespace f4m_1425c3d50 {
// src: PC_PDB_2019 0x1425c3d50

extern unsigned char DAT_1438b28b8;
extern const char* DAT_1438b2890;
extern const char* DAT_1438b2898;
extern "C" void WriteLocalLogMessage_5_destroy_tLog();
extern void* BSLog_ctor(void*, const char*, const char*, bool, unsigned int, unsigned int);
extern "C" bool BSLog_WriteEntry(void*, const char*, bool);

class BSLog
{
public:
    BSLog(const char* title, const char* folder, bool append, unsigned int maxLogs, unsigned int bufferSize)
    {
        BSLog_ctor(this, title, folder, append, maxLogs, bufferSize);
        atexit(WriteLocalLogMessage_5_destroy_tLog);
    }

private:
    std::aligned_storage<0x58, 8>::type m_storage;
};

namespace
{
    // src: PC_PDB_2019 0x1425c3d50
    bool DAT_1465a33e8(const char* apMessage, bool bShouldOutputToDebugConsole)
    {
        if (DAT_1438b28b8 && apMessage && *apMessage) {
            static BSLog tLog_f(DAT_1438b2890, DAT_1438b2898, true, 4, 0x800);
            return BSLog_WriteEntry(&tLog_f, apMessage, false);
        }
        return true;
    }
}
}   // namespace f4m_1425c3d50

// @f4 0x1425c3ef0
// BSPlatform::BSAsyncRequestBase::SetName   bsasyncrequest.h:140
namespace f4m_1425c3f00 {
// src: PC_PDB_2019 0x1425c3f00

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

namespace BSCRC32 {
    enum ForceCaseMode {
        FORCE_NONE = 0
    };
    uint32_t GenerateCRC(uint32_t& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, uint32_t auiSeed);
}

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    void SetName(const char* apName);

private:
    uint8_t reserved08[0x28];
    BSFixedString strName;      // 0x30
    uint32_t uiNameCRC;         // 0x38
};

// Stores the request name and caches its CRC for fast lookups.
void BSAsyncRequestBase::SetName(const char* apName) {
    strName = BSFixedString(apName);
    const char* pName = strName.QString();
    BSCRC32::GenerateCRC(uiNameCRC, pName, BSCRC32::FORCE_NONE, 0);
}

}
}   // namespace f4m_1425c3f00

// @f4 0x142b42ab0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b42ac0 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b42ac0()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b42ac0

// @f4 0x142b42ac0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b42ad0 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b42ad0

// @f4 0x142b42ae0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b42af0 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b42af0

// @f4 0x142b42b00
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b42b10 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b42b10

// @f4 0x142b42b20
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b42b30 {
extern float DEG_1_f;
extern float DEG_150_f;

void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b42b30

// @f4 0x142b42b40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b42b50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b42b50

// @f4 0x142b42b60
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b42b70 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b42b70

// @f4 0x142b42b80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b42b90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b42b90

// @f4 0x142b42ba0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b42bb0 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b42bb0

// @f4 0x142b42bc0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b42bd0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b42bd0

// @f4 0x142b42be0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b42bf0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b42bf0

// @f4 0x142b42c00
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b42c10 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b42c10

// @f4 0x142b42c20
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b42c30 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b42c30

// @f4 0x142b42c40
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b42c50 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b42c50

// @f4 0x142b42c60
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b42c70 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b42c70

// @f4 0x142b42c80
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b42c90 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b42c90

// @f4 0x142b42ca0
// `dynamic initializer for 'bEnableLocalLogging''   bsbnetlogger.cpp:38
namespace f4m_142b42cb0 {
// src: placeholder name init_bEnableLocalLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42cb0)

extern SettingT<INISettingCollection> bEnableLocalLogging_f;
extern void destroy_bEnableLocalLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&bEnableLocalLogging_f);
    }
};

int init_bEnableLocalLogging()
{
    reinterpret_cast<SettingInit &>(bEnableLocalLogging_f).SettingInit::SettingInit();
    return atexit(destroy_bEnableLocalLogging);
}
}   // namespace f4m_142b42cb0

// @f4 0x142c04b10
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c04b20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c04b20

// @f4 0x142c04b20
// `dynamic atexit destructor for 'bEnableLocalLogging''
namespace f4m_142c04b30 {
extern SettingT<INISettingCollection> bEnableLocalLogging_f;

// Atexit destructor of the INI setting bEnableLocalLogging (BSBNetLogger.cpp).
// src: PC_PDB_2019 0x142c04b30
void destroy_bEnableLocalLogging()
{
    bEnableLocalLogging_f.~SettingT();
}
}   // namespace f4m_142c04b30

// @f4 0x142c04b70
// ``anonymous namespace'::WriteLocalLogMessage'::`5'::`dynamic atexit destructor for 'tLog''
namespace f4m_142c04b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tLog_f;
void BSLog_dtor(void *object);

void WriteLocalLogMessage_5_destroy_tLog_2() { BSLog_dtor(&tLog_f); }
}   // namespace f4m_142c04b80
