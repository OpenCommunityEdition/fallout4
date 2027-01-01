#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/gateway.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class ServerInfo {
public:
    enum Protocol {
        Http,
        WebSocket,
    };
    struct UrlPort {
        typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > UrlStringT;
        typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > RootPathStringT;
        UrlPort();
        static const unsigned __int64 MAX_URL_SIZE;
        static const unsigned __int64 MAX_ROOT_PATH_SIZE;
        bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > url;  // 0x0
        bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > rootPath;  // 0x110
        unsigned short port;  // 0x220
        bnet::Optional<bnet::ServerInfo::Protocol, 1> protocol;  // 0x224
    };
    ServerInfo(bnet::Gateway);
    ServerInfo(const char *, unsigned short);
    void SetServer(bnet::BNetServer, const char *, const char *, unsigned short, bnet::Optional<bnet::ServerInfo::Protocol, 1>, bool);
    void SetServer(bnet::BNetServer, const char *, unsigned short, bnet::ServerInfo::Protocol);
    void SetServer(bnet::BNetServer, const char *, unsigned short);
    bnet::Gateway::Environment GetEnvironment() const;
private:
    unsigned __int64 size() const;
    void SetAllServers(const char *, unsigned short);
    void SetAllRootPaths(bool);
public:
    static const unsigned short DEFAULT_HTTPS_PORT;
    static const unsigned short DEFAULT_HTTP_PORT;
private:
    bnet::ServerInfo::UrlPort m_servers[20];  // 0x0
    bnet::Gateway::Environment m_environment;  // 0x2bc0
};

}  // namespace bnet
