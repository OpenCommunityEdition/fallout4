#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class AccessToken; }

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
    AccessToken(_impl::FixedString<1100> &&, int);
    AccessToken(_impl::FixedString<1100> &&, AccessToken::Type);
public:
    AccessToken(AccessToken &&);
    AccessToken(const AccessToken &);
    AccessToken();
    AccessToken &operator=(AccessToken &&);
    const char *GetToken() const { return m_content.c_str(); }
    AccessToken::Type GetType() const { return m_tokenType; }
    bool IsSet() const;
private:
    static AccessToken::Type GetTokenTypeFromStatusCode(int);
    _impl::FixedString<1100> m_content;
    AccessToken::Type m_tokenType;
};

}  // namespace bnet
