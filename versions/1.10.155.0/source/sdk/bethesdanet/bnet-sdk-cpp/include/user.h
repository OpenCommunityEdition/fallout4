#pragma once
#include <memory>

namespace bnet { class AccessToken; class AsyncOperationProxy; class CdpAccessToken; class HttpResponseInfo; class InternalUser; class SessionExternalAccountInfo; class User; template <class T, class U> class Callback; }
namespace bnet { namespace Session { class Token; }}
namespace bnet_std { struct void_t; }

namespace bnet {

class User {
public:
    typedef Callback<bnet_std::void_t, HttpResponseInfo> LogoutCallback;
    ~User();
    const char *GetId() const;
    const char *GetMasterAccountId() const;
    const char *GetUsername() const;
    const AccessToken &GetAccessToken() const;
    const char *GetSessionId() const;
    const Session::Token &GetSessionToken() const;
    const SessionExternalAccountInfo &GetSessionExternalAccountInfo() const;
    bool HasSessionAuthentication() const;
    bool HasLinkedGameAccount() const;
    const CdpAccessToken &GetCdpAccessToken() const;
    AsyncOperationProxy Logout(const Callback<bnet_std::void_t, HttpResponseInfo> &);
    void Logout();
    const char *GetLoginToken() const;
    const char *GetResumeToken();
private:
    User(const User &);
    User();
    User &operator=(const User &);
    std::shared_ptr<InternalUser> m_userData;
};

}  // namespace bnet
