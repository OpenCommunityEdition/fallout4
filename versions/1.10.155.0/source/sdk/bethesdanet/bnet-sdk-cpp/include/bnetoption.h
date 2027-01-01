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
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class BNetOption {
public:
    class PlatformOptions {
    public:
        PlatformOptions();
        bnet::BNetOption::PlatformOptions & SetWSAVersion(unsigned short);
        bool GetWSAInitialize() const;
        unsigned short GetWSAVersion() const;
    private:
        unsigned short m_wsaVersion;  // 0x0
    };
    typedef unsigned __int64 ThreadAffinityT;
    typedef int ThreadPriorityT;
    typedef int ThreadSleepTimeT;
    typedef bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64> > AffinityArrayT;
    typedef bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int> > PriorityArrayT;
    typedef bnet::_impl::FixedString<257, 0, 1, bnet::_impl::StdAllocator<char> > PersistentUserIdStringT;
    typedef bnet::_impl::FixedString<16, 0, 1, bnet::_impl::StdAllocator<char> > FormatCodeStringT;
    BNetOption(const bnet::Allocator &, void (*)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *), unsigned int, bool);
    BNetOption();
    const bnet::Allocator & GetAllocator() const;
    bnet::BNetOption & SetAllocator(const bnet::Allocator &);
    void (*GetLogFct())(bnet::LoggerSeverity, bnet::LoggerChannel, const char *) const;
    bnet::BNetOption & SetLogFct(void (*logFct)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *));
    bnet::LoggerSeverity GetLogMinSeverity() const;
    bnet::BNetOption & SetLogMinSeverity(bnet::LoggerSeverity logMinSeverity);
    bool (*GetAssertFct())(const char *, const char *, const char *, int) const;
    bnet::BNetOption & SetAssertFct(bool (*)(const char *, const char *, const char *, int));
    bnet::BNetOption & SetSystemEnabled(bnet::BNetServer, bool);
    bool IsSystemEnabled(bnet::BNetServer) const;
    bool IsAnySystemEnabled() const;
    const std::bitset<20> & GetSystemActivationSettings() const;
    unsigned int GetJobThreadCount() const;
    bnet::BNetOption & SetJobThreadCount(unsigned int);
    bnet::BNetOption & SetJobThreadAffinity(unsigned __int64, unsigned __int64);
    const bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64> > & GetJobThreadAffinities() const;
    bnet::BNetOption & SetJobThreadPriority(unsigned __int64, int);
    const bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int> > & GetJobThreadPriorities() const;
    bnet::BNetOption & SetJobThreadSleepTime(int);
    int GetJobThreadSleepTime() const;
    bool IsSslCertificateIgnored() const;
    void SetIgnoreSslCertificate(bool);
    const bnet::Optional<std::chrono::duration<__int64, std::ratio<1, 1000> >, 1> GetHttpRequestTimeout() const;
    void SetHttpRequestTimeout(bnet::Optional<std::chrono::duration<__int64, std::ratio<1, 1000> >, 1>);
    const char * GetPersistentUserId() const;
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
    const bnet::BNetOption::PlatformOptions & GetPlatformOptions() const;
    bnet::BNetOption::PlatformOptions & GetPlatformOptions();
    bnet::BNetOption & SetDefaultLegalDocumentFormat(const char *);
    bnet::BNetOption & SetDefaultLegalDocumentFormat(const bnet::Legal::DefaultFormat);
    bool HasDefaultLegalDocumentFormat() const;
    const char * GetDefaultLegalDocumentFormat() const;
    bnet::Country GetCountry() const;
    bnet::BNetOption & SetCountry(bnet::Country);
    bnet::Platform GetPlatform() const;
    void SetPlatform(bnet::Platform);
private:
    void UpdateArraySizes();
    void ResetActiveSystems();
    void UpdateSystemDependencies(bnet::BNetServer);
public:
    static const unsigned int DEFAULT_JOB_THREAD_COUNT;
    static const unsigned int MAX_JOB_THREAD_COUNT;
    static const unsigned __int64 THREAD_DEFAULT_AFFINITY;
    static const int THREAD_DEFAULT_PRIORITY;
    static const int THREAD_DEFAULT_SLEEP_TIME;
    static const unsigned __int64 MAX_FORMAT_SIZE;
    static const unsigned __int64 MAX_PERSISTENT_USER_ID_SIZE;
private:
    bnet::Allocator m_allocator;  // 0x0
    std::bitset<20> m_userActivationSettings;  // 0x10
    std::bitset<20> m_systemActivationSettings;  // 0x14
    void (*m_logFct)(bnet::LoggerSeverity, bnet::LoggerChannel, const char *);  // 0x18
    bnet::LoggerSeverity m_logMinSeverity;  // 0x20
    bool (*m_assertFct)(const char *, const char *, const char *, int);  // 0x28
    unsigned int m_jobThreadCount;  // 0x30
    bnet::_impl::FixedVector<unsigned __int64, 32, 0, bnet::_impl::StdAllocator<unsigned __int64> > m_threadAffinities;  // 0x38
    bnet::_impl::FixedVector<int, 32, 0, bnet::_impl::StdAllocator<int> > m_threadPriorities;  // 0x140
    int m_threadSleepTime;  // 0x1c8
    bnet::BNetOption::PlatformOptions m_platformOptions;  // 0x1cc
    bnet::_impl::FixedString<16, 0, 1, bnet::_impl::StdAllocator<char> > m_formatCode;  // 0x1d0
    bool m_ignoreSslCertificate;  // 0x1f0
    bnet::Optional<std::chrono::duration<__int64, std::ratio<1, 1000> >, 1> m_timeout;  // 0x1f8
    bnet::Country m_country;  // 0x208
    bnet::_impl::FixedString<257, 0, 1, bnet::_impl::StdAllocator<char> > m_persistentUserId;  // 0x210
    bool m_enableSimulatedNetworkFailures;  // 0x328
    double m_requestFailureRate;  // 0x330
    double m_requestDelayRate;  // 0x338
    double m_minimumRequestDelay;  // 0x340
    double m_maximumRequestDelay;  // 0x348
    bnet::Platform m_platform;  // 0x350
};

}  // namespace bnet
