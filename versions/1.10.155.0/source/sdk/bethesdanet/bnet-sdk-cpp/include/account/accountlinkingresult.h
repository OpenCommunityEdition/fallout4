#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/account/accesstoken.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class AccountLinkingResult; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class AccountLinkingResult {
    AccountLinkingResult(bnet::AccessToken &&, bnet::_impl::FixedString<1024, 1, 1, bnet::_impl::StdAllocator<char> > &&);
public:
    AccountLinkingResult(const bnet::AccountLinkingResult &);
    const bnet::AccessToken & GetAccessToken() const;
    const char * GetMessageA() const;
private:
    bnet::AccessToken m_accessToken;  // 0x0
    bnet::_impl::FixedString<1024, 1, 1, bnet::_impl::StdAllocator<char> > m_message;  // 0x478
};

}  // namespace bnet
