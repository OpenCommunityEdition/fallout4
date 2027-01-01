#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

class AccountAuthenticationStatus {
public:
    enum SystemIndex {
        Beam,
        Session,
        Notification,
        Cdp,
        VCCS,
        Count,
    };
    class System {
    public:
        enum Status {
            Activated,
            FailedActivation,
            NotRequested,
        };
        typedef _impl::FixedString<256> MessageStringT;
        System()
        : m_systemStatus(NotRequested), m_error(BNetError::Success), m_httpStatus(-1), m_httpCode(-1) {}
        AccountAuthenticationStatus::System::Status GetSystemStatus() const { return m_systemStatus; }
        BNetError GetError() const { return m_error; }
        int GetHttpStatus() const { return m_httpStatus; }
        int GetHttpCode() const { return m_httpCode; }
        const char *GetServerMessage() const;
        const char *GetAdditionalInformation() const;
    private:
        static const unsigned __int64 AUTH_MESSAGE_SIZE;
        AccountAuthenticationStatus::System::Status m_systemStatus;
        BNetError m_error;
        int m_httpStatus;
        int m_httpCode;
        _impl::FixedString<256> m_serverMessage;
        _impl::FixedString<256> m_additionalInformation;
    };
    AccountAuthenticationStatus() {  }
private:
    AccountAuthenticationStatus::System &GetSystem(AccountAuthenticationStatus::SystemIndex system);
public:
    const AccountAuthenticationStatus::System &GetSystem(AccountAuthenticationStatus::SystemIndex system) const { return m_systems[system]; }
    bool HasError() const;
private:
    AccountAuthenticationStatus::System m_systems[5];
};

}  // namespace bnet
