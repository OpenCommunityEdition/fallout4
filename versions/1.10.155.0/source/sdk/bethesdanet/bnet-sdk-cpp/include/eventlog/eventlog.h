#pragma once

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

}  // namespace EventLogType

}  // namespace bnet
