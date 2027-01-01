#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class Product; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class Product {
public:
    enum BILoggingPlatform {
        INVALID_PLATFORM,
        Windows,
        MacOS,
        AppleAppStore,
        GooglePlayStore,
        MicrosoftStore = 7,
        Playstation,
        Web,
        Steam,
        AmazonAppStore,
        GOG,
        Nintendo,
        NoLauncher,
        Server,
        Twitch,
        Xbox,
    };
    typedef unsigned __int64 LoggingProductIdT;
    typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > BeamKeyStringT;
    typedef bnet::_impl::FixedString<33, 0, 1, bnet::_impl::StdAllocator<char> > WebPurifyKeyStringT;
    typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > OauthClientIdStringT;
    typedef bnet::_impl::FixedString<37, 0, 1, bnet::_impl::StdAllocator<char> > ApplicationIdStringT;
    typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > NotificationsProductIdStringT;
    typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > PresenceProductIdStringT;
    typedef bnet::_impl::FixedString<33, 0, 1, bnet::_impl::StdAllocator<char> > GspApiKeyStringT;
    typedef bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > BnetKeyStringT;
    typedef bnet::_impl::FixedString<129, 0, 1, bnet::_impl::StdAllocator<char> > LoggingSecretKeyStringT;
    Product(const bnet::Product &);
    Product(const char * beamKey, const char * name, const char * version, const char * webPurifyKey, const char * gspKey);
    const char * GetName() const;
    void SetName(const char * name);
    const char * GetVersion() const;
    void SetVersion(const char * version);
    const char * GetBeamApiKey() const;
    void SetOAuthClientId(const char * clientId);
    const char * GetOAuthClientId() const;
    bool HasOAuthClientId() const;
    void SetApplicationId(const char *);
    const char * GetApplicationId() const;
    const char * GetWebPurifyKey() const;
    bool HasWebPurifyKey() const;
    void SetWebPurifyKey(const char *);
    unsigned __int64 GetEventLoggingProductId() const;
    bool HasEventLoggingProductId() const;
    void SetEventLoggingProductId(unsigned __int64 value);
    const char * GetEventLoggingSecretKey() const;
    bool HasEventLoggingSecretKey() const;
    void SetEventLoggingSecretKey(const char * key);
    bnet::Product::BILoggingPlatform GetBILoggingPlatform() const;
    bool HasBILoggingPlatform() const;
    void SetBILoggingPlatform(bnet::Product::BILoggingPlatform);
    bool IsAutomaticMetricsLoggingEnabled() const;
    void EnableAutomaticMetricsLogging(bool enable);
    const char * GetNotificationsProductId() const;
    bool HasNotificationsProductId() const;
    void SetNotificationsProductId(const char *);
    const char * GetPresenceProductId() const;
    bool HasPresenceProductId() const;
    void SetPresenceProductId(const char *);
    const char * GetGspApiKey() const;
    bool HasGspApiKey() const;
    void SetGspApiKey(const char *);
    const char * GetBnetKey() const;
    bool HasBnetKey() const;
    void SetBnetKey(const char *);
    bool GetShouldUseBeamAuth() const;
    void SetShouldUseBeamAuth(bool shouldUseBeamAuth);
    static const unsigned __int64 NAME_SIZE;
    static const unsigned __int64 VERSION_SIZE;
    static const bool enableMetricsLogging;
private:
    static const unsigned __int64 MAX_BEAM_KEY_SIZE;
    static const unsigned __int64 WEB_PURIFY_KEY_SIZE;
    static const unsigned __int64 MAX_OAUTH_CLIENT_ID_SIZE;
    static const unsigned __int64 MAX_APPLICATION_ID_SIZE;
    static const unsigned __int64 MAX_NOTIFICATIONS_PRODUCT_ID_SIZE;
    static const unsigned __int64 MAX_GSP_API_KEY_SIZE;
    static const unsigned __int64 MAX_BNET_KEY_SIZE;
    static const unsigned __int64 INVALID_LOGGING_ID;
    char m_name[128];  // 0x0
    char m_version[32];  // 0x80
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_beamKey;  // 0xa0
    bnet::_impl::FixedString<33, 0, 1, bnet::_impl::StdAllocator<char> > m_webPurifyKey;  // 0x1b0
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_oauthClientId;  // 0x1e8
    bnet::_impl::FixedString<37, 0, 1, bnet::_impl::StdAllocator<char> > m_applicationId;  // 0x2f8
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_notificationsProductId;  // 0x330
    bnet::_impl::FixedString<33, 0, 1, bnet::_impl::StdAllocator<char> > m_gspApiKey;  // 0x440
    bnet::_impl::FixedString<256, 0, 1, bnet::_impl::StdAllocator<char> > m_bnetKey;  // 0x478
    bool m_shouldUseBeamAuth;  // 0x588
    unsigned __int64 m_loggingProductId;  // 0x590
    bnet::_impl::FixedString<129, 0, 1, bnet::_impl::StdAllocator<char> > m_loggingSecretKey;  // 0x598
    bnet::Product::BILoggingPlatform m_BILoggingPlatform;  // 0x630
    bool m_automatedMetricsLogging;  // 0x634
};

}  // namespace bnet
