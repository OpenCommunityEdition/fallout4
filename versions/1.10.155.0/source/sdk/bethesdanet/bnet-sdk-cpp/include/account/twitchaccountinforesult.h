#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class TwitchAccountInfoResult; template <class T> class UniquePtr; }

namespace bnet {

class TwitchAccountInfoResult {
    TwitchAccountInfoResult();
public:
    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult>);
    const char *GetTwitchUserName() const;
    const char *GetTwitchUserId() const;
    const char *GetTwitchUserEmail() const;
    bool GetTwitchDataIsValid() const;
private:
    _impl::FixedString<40> m_userId;
    _impl::FixedString<64> m_userName;
    _impl::FixedString<96> m_userEmail;
    bool m_dataValid;
};

}  // namespace bnet
