#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class TwitchAccountInfoResult; template <class T> class UniquePtr; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class TwitchAccountInfoResult {
    TwitchAccountInfoResult();
public:
    TwitchAccountInfoResult(bnet::UniquePtr<bnet::TwitchAccountInfoResult>);
    const char * GetTwitchUserName() const;
    const char * GetTwitchUserId() const;
    const char * GetTwitchUserEmail() const;
    bool GetTwitchDataIsValid() const;
private:
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_userId;  // 0x0
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_userName;  // 0x48
    bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator<char> > m_userEmail;  // 0xa8
    bool m_dataValid;  // 0x128
};

}  // namespace bnet
