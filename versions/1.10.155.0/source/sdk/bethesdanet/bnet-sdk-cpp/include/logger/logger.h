#pragma once
#include <stdarg.h>
#include "bsplatform/bsplatformenums.h"

// Writes a line to one of the logs below, when the game has a log and wants lines of this severity.
#define BNET_LOG(LogT, severity, ...) \
    do { \
        if (bnet::Logger::HasLogFct() && severity >= bnet::Logger::s_minSeverity && bnet::Logger::Normal <= bnet::Logger::s_maxDetail) \
            bnet::Logger::Log<LogT>(severity, __VA_ARGS__); \
    } while (0)

// The same with the contents of something when the game wants the details, which the second format shows.
#define BNET_LOG_DUMP(LogT, severity, format, formatDump, ...) \
    do { \
        if (bnet::Logger::HasLogFct() && severity >= bnet::Logger::s_minSeverity) { \
            if (bnet::Logger::s_maxDetail < bnet::Logger::High) \
                bnet::Logger::Log<LogT>(severity, format); \
            else \
                bnet::Logger::Log<LogT>(severity, formatDump, __VA_ARGS__); \
        } \
    } while (0)

namespace bnet {

class Logger;

class BdkAssertLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class BdkNetworkLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class BdkMemoryLogT {
public:
    static const char *GetName() { return "BDK Memory"; }

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class BdkTestLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class BeamLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class CdpLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class FriendsLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class UslLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class UgcLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class EventLoggingLogT {
public:
    static const char *GetName();

private:
    friend class Logger;

    static bool s_isEnabled;
    static LoggerChannel s_channel;
};

class Logger {
public:
    enum Detail {
        Normal,
        High,
    };

    typedef LoggerSeverity Severity;
    typedef LoggerChannel Channel;

    static void Initialize(void (*logFct)(LoggerSeverity, LoggerChannel, const char *), LoggerSeverity minSeverity);

    static bool HasLogFct() {
        return s_logFct != nullptr;
    }

    template <class LogT>
    static void Log(LoggerSeverity logLevel, const char *format, ...) {
        if (LogT::s_isEnabled) {
            va_list args;
            va_start(args, format);
            Log(logLevel, LogT::s_channel, LogT::GetName(), format, args);
            va_end(args);
        }
    }

private:
    static void Log(LoggerSeverity logLevel, LoggerChannel channel, const char *name, const wchar_t *format, va_list args);
    static void Log(LoggerSeverity logLevel, LoggerChannel channel, const char *name, const char *format, va_list args);

    Logger();

    static void sLog(LoggerSeverity logLevel, LoggerChannel channel, const wchar_t *message);
    static void sLog(LoggerSeverity logLevel, LoggerChannel channel, const char *message);
    static void vLog(LoggerSeverity logLevel, LoggerChannel channel, const wchar_t *name, unsigned __int64 size, const wchar_t *format,
                     va_list args);
    static void vLog(LoggerSeverity logLevel, LoggerChannel channel, const char *name, unsigned __int64 size, const char *format,
                     va_list args);

public:
    static LoggerSeverity s_minSeverity;
    static Detail s_maxDetail;

private:
    static void (*s_logFct)(LoggerSeverity, LoggerChannel, const char *);
};

}  // namespace bnet
