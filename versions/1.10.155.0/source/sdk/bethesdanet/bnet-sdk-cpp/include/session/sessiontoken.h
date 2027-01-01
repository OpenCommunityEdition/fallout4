#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace Session {

class Token {
public:
    typedef std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > TimePointT;
    typedef bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> > SessionIdStringT;
    Token();
    bool IsSet() const;
    const char * GetSessionId() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetRefreshTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetExpirationTime() const;
private:
    bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> > m_sessionId;  // 0x0
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_expirationTime;  // 0x7f0
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_refreshTime;  // 0x7f8
};

}  // namespace Session

}  // namespace bnet
