#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class AccessToken; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class AccessToken {
public:
    enum Type {
        Basic,
        HighSecurity,
        SecurityQuestion,
        GracePeriod,
        LegalDocument,
        OTP,
        Undefined,
    };
private:
    AccessToken(bnet::_impl::FixedString<1100, 1, 1, bnet::_impl::StdAllocator<char> > &&, int);
    AccessToken(bnet::_impl::FixedString<1100, 1, 1, bnet::_impl::StdAllocator<char> > &&, bnet::AccessToken::Type);
public:
    AccessToken(bnet::AccessToken &&);
    AccessToken(const bnet::AccessToken &);
    AccessToken();
    bnet::AccessToken & operator=(bnet::AccessToken &&);
    const char * GetToken() const;
    bnet::AccessToken::Type GetType() const;
    bool IsSet() const;
private:
    static bnet::AccessToken::Type GetTokenTypeFromStatusCode(int);
    bnet::_impl::FixedString<1100, 1, 1, bnet::_impl::StdAllocator<char> > m_content;  // 0x0
    bnet::AccessToken::Type m_tokenType;  // 0x470
};

}  // namespace bnet
