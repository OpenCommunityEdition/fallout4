#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

namespace Session {

class Token {
public:
    typedef std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > TimePointT;
    typedef _impl::FixedString<2000> SessionIdStringT;
    Token();
    bool IsSet() const;
    const char *GetSessionId() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetRefreshTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetExpirationTime() const;
private:
    _impl::FixedString<2000> m_sessionId;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_expirationTime;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_refreshTime;
};

}  // namespace Session

}  // namespace bnet
