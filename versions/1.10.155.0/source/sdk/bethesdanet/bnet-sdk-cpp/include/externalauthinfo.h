#pragma once
#include <utility>
#include <stdio.h>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/authscheme.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/uniqueptrfactory.h"

namespace bnet { struct ExternalAuthInfo; template <class T> class UniquePtr; }

namespace bnet {

struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo() {  }
    virtual UniquePtr<ExternalAuthInfo> Clone() const = 0;
    AuthScheme GetScheme() const;
    const char *GetPayload() const;
    void SetScheme(AuthScheme);
    void SetPayload(const char *);
protected:
    ExternalAuthInfo(ExternalAuthInfo &&other);
    ExternalAuthInfo(const ExternalAuthInfo &other)
        : m_scheme(other.m_scheme), m_payload(other.m_payload) {}
    ExternalAuthInfo(AuthScheme scheme);

    template <class StringT>
    ExternalAuthInfo(AuthScheme scheme, StringT &&payload) : m_scheme(scheme), m_payload(std::forward<StringT>(payload)) {}

    ExternalAuthInfo &operator=(ExternalAuthInfo &&);
    ExternalAuthInfo &operator=(const ExternalAuthInfo &);
private:
    AuthScheme m_scheme;
    _impl::FixedString<1024> m_payload;
};

struct SteamExternalAuthInfo : public ExternalAuthInfo {
    virtual bool IsSession() const { return false; }
    SteamExternalAuthInfo(const unsigned char *encryptedAppTicket, unsigned __int64 encryptedAppTicketSize)
        : ExternalAuthInfo(STEAM, SetPayload(encryptedAppTicket, encryptedAppTicketSize)) {}
    virtual UniquePtr<ExternalAuthInfo> Clone() const {
        return _impl::UniquePtrFactory::Create(_impl::Memory::New<SteamExternalAuthInfo>(*this));
    }
private:
    static _impl::FixedString<1024> SetPayload(const unsigned char *encryptedAppTicket, unsigned __int64 encryptedAppTicketSize) {
        _impl::FixedString<1024> buffer("");
        for (unsigned __int64 i = 0; i < encryptedAppTicketSize; ++i) {
            char hex[3];
            sprintf_s(hex, sizeof(hex), "%02x", encryptedAppTicket[i]);
            buffer += hex;
        }
        return buffer;
    }
};

struct SteamSessionExternalAuthInfo : public SteamExternalAuthInfo {
    SteamSessionExternalAuthInfo(const unsigned char *, unsigned __int64);
protected:
    virtual bool IsSession() const;
};

}  // namespace bnet
