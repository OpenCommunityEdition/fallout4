#pragma once
#include <memory>

namespace bnet { class AccessToken; class AsyncOperationProxy; class CdpAccessToken; class HttpResponseInfo; class InternalUser; class SessionExternalAccountInfo; class User; template <class T, class U> class Callback; }
namespace bnet { namespace Session { class Token; }}
namespace bnet_std { struct void_t; }

namespace bnet {

class User {
public:
    typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LogoutCallback;
    ~User();
    const char * GetId() const;
    const char * GetMasterAccountId() const;
    const char * GetUsername() const;
    const bnet::AccessToken & GetAccessToken() const;
    const char * GetSessionId() const;
    const bnet::Session::Token & GetSessionToken() const;
    const bnet::SessionExternalAccountInfo & GetSessionExternalAccountInfo() const;
    bool HasSessionAuthentication() const;
    bool HasLinkedGameAccount() const;
    const bnet::CdpAccessToken & GetCdpAccessToken() const;
    bnet::AsyncOperationProxy Logout(const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> &);
    void Logout();
    const char * GetLoginToken() const;
    const char * GetResumeToken();
private:
    User(const bnet::User &);
    User();
    bnet::User & operator=(const bnet::User &);
    std::shared_ptr<bnet::InternalUser> m_userData;  // 0x0
};

}  // namespace bnet
