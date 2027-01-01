#pragma once
#include <chrono>
#include <ratio>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/session/sessionexternalaccountinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/session/sessiontype.h"

namespace bnet { class SessionValidateResult; template <class T> class UniquePtr; }

namespace bnet {

class SessionValidateResult {
public:
    SessionValidateResult(UniquePtr<SessionValidateResult>);
    SessionValidateResult();
    const char *GetId() const;
    const char *GetMasterAccountId() const;
    const char *GetUsername() const;
    const char *GetClientId() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetRefreshTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetExpirationTime() const;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > GetAbsoluteExpirationTime() const;
    Language GetLanguage() const;
    SessionType::AccountScope GetAccountScope() const;
    const SessionExternalAccountInfo &GetSessionExternalAccountInfo() const;
private:
    _impl::FixedString<40> m_userId;
    _impl::FixedString<40> m_masterAccountId;
    _impl::FixedString<64> m_username;
    _impl::FixedString<64> m_clientId;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_expirationTime;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_absoluteExpirationTime;
    std::chrono::time_point<std::chrono::system_clock, std::chrono::duration<__int64, std::ratio<1, 10000000> > > m_refreshTime;
    Language m_language;
    SessionType::AccountScope m_accountScope;
    SessionExternalAccountInfo m_sessionExternalAccountInfo;
};

}  // namespace bnet
