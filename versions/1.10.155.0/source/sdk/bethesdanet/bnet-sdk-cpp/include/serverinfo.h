#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/gateway.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/optional.h"
#include "sdk/sdkenums.h"

namespace bnet {

class ServerInfo {
public:
    enum Protocol {
        Http,
        WebSocket,
    };
    struct UrlPort {
        typedef _impl::FixedString<256, false> UrlStringT;
        typedef _impl::FixedString<256, false> RootPathStringT;
        UrlPort();
        static const unsigned __int64 MAX_URL_SIZE;
        static const unsigned __int64 MAX_ROOT_PATH_SIZE;
        _impl::FixedString<256, false> url;
        _impl::FixedString<256, false> rootPath;
        unsigned short port;
        Optional<ServerInfo::Protocol, 1> protocol;
    };
    ServerInfo(Gateway);
    ServerInfo(const char *, unsigned short);
    void SetServer(BNetServer, const char *, const char *, unsigned short, Optional<ServerInfo::Protocol, 1>, bool);
    void SetServer(BNetServer, const char *, unsigned short, ServerInfo::Protocol);
    void SetServer(BNetServer, const char *, unsigned short);
    Gateway::Environment GetEnvironment() const;
private:
    unsigned __int64 size() const;
    void SetAllServers(const char *, unsigned short);
    void SetAllRootPaths(bool);
public:
    static const unsigned short DEFAULT_HTTPS_PORT;
    static const unsigned short DEFAULT_HTTP_PORT;
private:
    ServerInfo::UrlPort m_servers[20];
    Gateway::Environment m_environment;
};

}  // namespace bnet
