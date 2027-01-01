#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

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
        typedef bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > MessageStringT;
        System();
        bnet::AccountAuthenticationStatus::System::Status GetSystemStatus() const;
        bnet::BNetError GetError() const;
        int GetHttpStatus() const;
        int GetHttpCode() const;
        const char * GetServerMessage() const;
        const char * GetAdditionalInformation() const;
    private:
        static const unsigned __int64 AUTH_MESSAGE_SIZE;
        bnet::AccountAuthenticationStatus::System::Status m_systemStatus;  // 0x0
        bnet::BNetError m_error;  // 0x8
        int m_httpStatus;  // 0x10
        int m_httpCode;  // 0x14
        bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_serverMessage;  // 0x18
        bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_additionalInformation;  // 0x138
    };
    AccountAuthenticationStatus();
private:
    bnet::AccountAuthenticationStatus::System & GetSystem(bnet::AccountAuthenticationStatus::SystemIndex system);
public:
    const bnet::AccountAuthenticationStatus::System & GetSystem(bnet::AccountAuthenticationStatus::SystemIndex system) const;
    bool HasError() const;
private:
    bnet::AccountAuthenticationStatus::System m_systems[5];  // 0x0
};

}  // namespace bnet
