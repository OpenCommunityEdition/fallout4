#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/authscheme.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { struct ExternalAuthInfo; template <class T> class UniquePtr; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; template <int T, int U, int V, class W> class FixedString; }}

namespace bnet {

struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
    virtual bnet::UniquePtr<bnet::ExternalAuthInfo> Clone() const = 0;
    bnet::AuthScheme GetScheme() const;
    const char * GetPayload() const;
    void SetScheme(bnet::AuthScheme);
    void SetPayload(const char *);
protected:
    ExternalAuthInfo(bnet::ExternalAuthInfo && other);
    ExternalAuthInfo(const bnet::ExternalAuthInfo & other);
    ExternalAuthInfo(bnet::AuthScheme other);
    bnet::ExternalAuthInfo & operator=(bnet::ExternalAuthInfo &&);
    bnet::ExternalAuthInfo & operator=(const bnet::ExternalAuthInfo &);
private:
    bnet::AuthScheme m_scheme;  // 0x8
    bnet::_impl::FixedString<1024, 1, 1, bnet::_impl::StdAllocator<char> > m_payload;  // 0x10
};

struct SteamExternalAuthInfo : public bnet::ExternalAuthInfo {
    virtual bool IsSession() const;
    SteamExternalAuthInfo(const unsigned char * encryptedAppTicket, unsigned __int64 encryptedAppTicketSize);
    virtual bnet::UniquePtr<bnet::ExternalAuthInfo> Clone() const;
private:
    static bnet::_impl::FixedString<1024, 1, 1, bnet::_impl::StdAllocator<char> > SetPayload(const unsigned char * encryptedAppTicket, unsigned __int64 encryptedAppTicketSize);
};

struct SteamSessionExternalAuthInfo : public bnet::SteamExternalAuthInfo {
    SteamSessionExternalAuthInfo(const unsigned char *, unsigned __int64);
protected:
    virtual bool IsSession() const;
};

}  // namespace bnet
