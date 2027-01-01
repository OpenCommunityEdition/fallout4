#pragma once

namespace bnet { class AsyncOperationProxy; }

namespace bnet {

namespace EventLogType {

enum EventType : unsigned __int64 {
    GameStart,
    GameStop,
    UserLogin,
    UserLogout,
    GameHeartbeat,
};

enum GameStartReason : unsigned __int64 {
    GameStarted = 1,
    GameResumed,
};

enum GameStopReason : unsigned __int64 {
    GameShutdown = 1,
    GameSuspended,
};

enum Environment {
    DEV,
    LIVE,
};

const char *EnvironmentEnumToString(Environment environment);

}  // namespace EventLogType

namespace EventLog {

AsyncOperationProxy CollectErrorData(const char *data);
AsyncOperationProxy CollectLogData(const char *eventType, EventLogType::Environment environment, const char *header, const char *payload);

}  // namespace EventLog

}  // namespace bnet
