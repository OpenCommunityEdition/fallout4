#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

struct AccountType {
    typedef _impl::FixedString<40> IdStringT;
    typedef _impl::FixedString<64> UsernameStringT;
    typedef _impl::FixedString<64> PasswordStringT;
    typedef _impl::FixedString<64> NameStringT;
    typedef _impl::FixedString<64> ClientIdStringT;
    typedef _impl::FixedString<32> PlatformStringT;
    typedef _impl::FixedString<96> EmailStringT;
    typedef _impl::FixedString<3> LanguageStringT;
    typedef _impl::FixedString<3> CountryStringT;
    typedef _impl::FixedString<128> LocationStringT;
    typedef _impl::FixedString<128> MottoStringT;
    typedef _impl::FixedString<128> UrlStringT;
    typedef _impl::FixedString<128> SecretQuestionStringT;
    typedef _impl::FixedString<128> SecretAnswerStringT;
    typedef _impl::FixedString<1024> MessageStringT;
private:
    AccountType();
public:
    static const unsigned __int64 ID_SIZE;
    static const unsigned __int64 USERNAME_SIZE;
    static const unsigned __int64 PASSWORD_SIZE;
    static const unsigned __int64 CLIENT_ID_SIZE;
    static const unsigned __int64 PLATFORM_SIZE;
    static const unsigned __int64 EMAIL_SIZE;
    static const unsigned __int64 LANGUAGE_SIZE;
    static const unsigned __int64 COUNTRY_SIZE;
    static const unsigned __int64 LOCATION_SIZE;
    static const unsigned __int64 MOTTO_SIZE;
    static const unsigned __int64 URL_SIZE;
    static const unsigned __int64 SECRET_QUESTION_SIZE;
    static const unsigned __int64 SECRET_ANSWER_SIZE;
    static const unsigned __int64 ACCOUNT_MESSAGE_SIZE;
};

}  // namespace bnet
