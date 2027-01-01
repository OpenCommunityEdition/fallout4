#pragma once
#include <bitset>
#include <chrono>
#include <ratio>
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { class BNetOption; }

namespace bnet {

class BNetOption {
public:
    class PlatformOptions {
    public:
        PlatformOptions();
        BNetOption::PlatformOptions &SetWSAVersion(unsigned short);
        bool GetWSAInitialize() const;
        unsigned short GetWSAVersion() const;
    private:
        unsigned short m_wsaVersion;
    };
    typedef unsigned __int64 ThreadAffinityT;
    typedef int ThreadPriorityT;
    typedef int ThreadSleepTimeT;
    typedef _impl::FixedVector<unsigned __int64, 32, false> AffinityArrayT;
    typedef _impl::FixedVector<int, 32, false> PriorityArrayT;
    typedef _impl::FixedString<257, false> PersistentUserIdStringT;
    typedef _impl::FixedString<16, false> FormatCodeStringT;
    BNetOption(const Allocator &, void (*)(LoggerSeverity, LoggerChannel, const char *), unsigned int, bool);
    BNetOption();
    const Allocator &GetAllocator() const;
    BNetOption &SetAllocator(const Allocator &);
    void (*GetLogFct() const)(LoggerSeverity, LoggerChannel, const char *);
    BNetOption &SetLogFct(void (*logFct)(LoggerSeverity, LoggerChannel, const char *));
    LoggerSeverity GetLogMinSeverity() const;
    BNetOption &SetLogMinSeverity(LoggerSeverity logMinSeverity);
    bool (*GetAssertFct() const)(const char *, const char *, const char *, int);
    BNetOption &SetAssertFct(bool (*)(const char *, const char *, const char *, int));
    BNetOption &SetSystemEnabled(BNetServer, bool);
    bool IsSystemEnabled(BNetServer) const;
    bool IsAnySystemEnabled() const;
    const std::bitset<20> &GetSystemActivationSettings() const;
    unsigned int GetJobThreadCount() const;
    BNetOption &SetJobThreadCount(unsigned int);
    BNetOption &SetJobThreadAffinity(unsigned __int64, unsigned __int64);
    const _impl::FixedVector<unsigned __int64, 32, false> &GetJobThreadAffinities() const;
    BNetOption &SetJobThreadPriority(unsigned __int64, int);
    const _impl::FixedVector<int, 32, false> &GetJobThreadPriorities() const;
    BNetOption &SetJobThreadSleepTime(int);
    int GetJobThreadSleepTime() const;
    bool IsSslCertificateIgnored() const;
    void SetIgnoreSslCertificate(bool);
    const Optional<std::chrono::duration<__int64, std::ratio<1, 1000> >, 1> GetHttpRequestTimeout() const;
    void SetHttpRequestTimeout(Optional<std::chrono::duration<__int64, std::ratio<1, 1000> >, 1>);
    const char *GetPersistentUserId() const;
    void SetPersistentUserId(const char *);
    bool IsSimulatedNetworkFailuresEnabled() const;
    void EnableSimulatedNetworkFailures(bool);
    double GetRequestFailureRate() const;
    void SetRequestFailureRate(double);
    double GetRequestDelayRate() const;
    void SetRequestDelayRate(double);
    double GetMinimumRequestDelay() const;
    void SetMinimumRequestDelay(double);
    double GetMaximumRequestDelay() const;
    void SetMaximumRequestDelay(double);
    const BNetOption::PlatformOptions &GetPlatformOptions() const;
    BNetOption::PlatformOptions &GetPlatformOptions();
    BNetOption &SetDefaultLegalDocumentFormat(const char *);
    BNetOption &SetDefaultLegalDocumentFormat(const Legal::DefaultFormat);
    bool HasDefaultLegalDocumentFormat() const;
    const char *GetDefaultLegalDocumentFormat() const;
    Country GetCountry() const;
    BNetOption &SetCountry(Country);
    Platform GetPlatform() const;
    void SetPlatform(Platform);
private:
    void UpdateArraySizes();
    void ResetActiveSystems();
    void UpdateSystemDependencies(BNetServer);
public:
    static const unsigned int DEFAULT_JOB_THREAD_COUNT;
    static const unsigned int MAX_JOB_THREAD_COUNT;
    static const unsigned __int64 THREAD_DEFAULT_AFFINITY;
    static const int THREAD_DEFAULT_PRIORITY;
    static const int THREAD_DEFAULT_SLEEP_TIME;
    static const unsigned __int64 MAX_FORMAT_SIZE;
    static const unsigned __int64 MAX_PERSISTENT_USER_ID_SIZE;
private:
    Allocator m_allocator;
    std::bitset<20> m_userActivationSettings;
    std::bitset<20> m_systemActivationSettings;
    void (*m_logFct)(LoggerSeverity, LoggerChannel, const char *);
    LoggerSeverity m_logMinSeverity;
    bool (*m_assertFct)(const char *, const char *, const char *, int);
    unsigned int m_jobThreadCount;
    _impl::FixedVector<unsigned __int64, 32, false> m_threadAffinities;
    _impl::FixedVector<int, 32, false> m_threadPriorities;
    int m_threadSleepTime;
    BNetOption::PlatformOptions m_platformOptions;
    _impl::FixedString<16, false> m_formatCode;
    bool m_ignoreSslCertificate;
    Optional<std::chrono::duration<__int64, std::ratio<1, 1000> >, 1> m_timeout;
    Country m_country;
    _impl::FixedString<257, false> m_persistentUserId;
    bool m_enableSimulatedNetworkFailures;
    double m_requestFailureRate;
    double m_requestDelayRate;
    double m_minimumRequestDelay;
    double m_maximumRequestDelay;
    Platform m_platform;
};

}  // namespace bnet
