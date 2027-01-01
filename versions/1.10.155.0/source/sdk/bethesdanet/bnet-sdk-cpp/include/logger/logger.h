#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet {

class BdkAssertLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class BdkNetworkLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class BdkMemoryLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class BdkTestLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class BeamLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class CdpLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class FriendsLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class UslLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class UgcLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class EventLoggingLogT {
public:
    static const char * GetName();
private:
    static bool s_isEnabled;
    static bnet::LoggerChannel s_channel;
};

class Logger {
public:
    enum Detail {
        Normal,
        High,
    };
    typedef bnet::LoggerSeverity Severity;
    typedef bnet::LoggerChannel Channel;
    static void Initialize(void (*)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *), bnet::LoggerSeverity);
    static bool HasLogFct();
private:
    static void Log(bnet::LoggerSeverity, bnet::LoggerChannel, const char *, const wchar_t *, char *);
    static void Log(bnet::LoggerSeverity, bnet::LoggerChannel, const char *, const char *, char *);
    Logger();
    static void sLog(bnet::LoggerSeverity, bnet::LoggerChannel, const wchar_t *);
    static void sLog(bnet::LoggerSeverity, bnet::LoggerChannel, const char *);
    static void vLog(bnet::LoggerSeverity, bnet::LoggerChannel, const wchar_t *, unsigned __int64, const wchar_t *, char *);
    static void vLog(bnet::LoggerSeverity, bnet::LoggerChannel, const char *, unsigned __int64, const char *, char *);
public:
    static bnet::LoggerSeverity s_minSeverity;
    static bnet::Logger::Detail s_maxDetail;
private:
    static void (*s_logFct)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *);
};

}  // namespace bnet
