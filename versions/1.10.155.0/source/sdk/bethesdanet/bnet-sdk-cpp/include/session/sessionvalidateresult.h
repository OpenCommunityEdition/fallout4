#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/session/sessionexternalaccountinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/session/sessiontype.h"

namespace bnet { class SessionValidateResult; template <class T> class UniquePtr; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class SessionValidateResult {
public:
    SessionValidateResult(bnet::UniquePtr<bnet::SessionValidateResult>);
    SessionValidateResult();
    const char * GetId() const;
    const char * GetMasterAccountId() const;
    const char * GetUsername() const;
    const char * GetClientId() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetRefreshTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetExpirationTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetAbsoluteExpirationTime() const;
    bnet::Language GetLanguage() const;
    bnet::SessionType::AccountScope GetAccountScope() const;
    const bnet::SessionExternalAccountInfo & GetSessionExternalAccountInfo() const;
private:
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_userId;  // 0x0
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_masterAccountId;  // 0x48
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_username;  // 0x90
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_clientId;  // 0xf0
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_expirationTime;  // 0x150
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_absoluteExpirationTime;  // 0x158
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_refreshTime;  // 0x160
    bnet::Language m_language;  // 0x168
    bnet::SessionType::AccountScope m_accountScope;  // 0x16c
    bnet::SessionExternalAccountInfo m_sessionExternalAccountInfo;  // 0x170
};

}  // namespace bnet
