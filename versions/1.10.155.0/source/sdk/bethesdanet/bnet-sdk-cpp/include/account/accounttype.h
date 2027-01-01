#pragma once

namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

struct AccountType {
    typedef bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > IdStringT;
    typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > UsernameStringT;
    typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > PasswordStringT;
    typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > NameStringT;
    typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > ClientIdStringT;
    typedef bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > PlatformStringT;
    typedef bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator<char> > EmailStringT;
    typedef bnet::_impl::FixedString<3, 1, 1, bnet::_impl::StdAllocator<char> > LanguageStringT;
    typedef bnet::_impl::FixedString<3, 1, 1, bnet::_impl::StdAllocator<char> > CountryStringT;
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > LocationStringT;
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > MottoStringT;
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > UrlStringT;
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > SecretQuestionStringT;
    typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > SecretAnswerStringT;
    typedef bnet::_impl::FixedString<1024, 1, 1, bnet::_impl::StdAllocator<char> > MessageStringT;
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
