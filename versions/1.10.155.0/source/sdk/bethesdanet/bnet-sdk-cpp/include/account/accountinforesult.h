#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class AccountInfoResult {
public:
    const char * GetBuid() const;
    const char * GetUserNameA() const;
    const char * GetEmail() const;
    bool GetIsVerified() const;
private:
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_buId;  // 0x0
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_userName;  // 0x48
    bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator<char> > m_email;  // 0xa8
    bool m_isVerified;  // 0x128
};

}  // namespace bnet
