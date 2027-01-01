#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/util/stringutil.h"

namespace bnet { class Product; }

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
    typedef _impl::FixedString<256, false> BeamKeyStringT;
    typedef _impl::FixedString<33, false> WebPurifyKeyStringT;
    typedef _impl::FixedString<256, false> OauthClientIdStringT;
    typedef _impl::FixedString<37, false> ApplicationIdStringT;
    typedef _impl::FixedString<256, false> NotificationsProductIdStringT;
    typedef _impl::FixedString<256, false> PresenceProductIdStringT;
    typedef _impl::FixedString<33, false> GspApiKeyStringT;
    typedef _impl::FixedString<256, false> BnetKeyStringT;
    typedef _impl::FixedString<129, false> LoggingSecretKeyStringT;
    Product(const Product &);
    Product(const char *beamKey, const char *name, const char *version, const char *webPurifyKey, const char *gspKey)
        : m_beamKey(beamKey), m_webPurifyKey(webPurifyKey), m_gspApiKey(gspKey), m_shouldUseBeamAuth(true), m_loggingProductId(0),
          m_BILoggingPlatform(INVALID_PLATFORM), m_automatedMetricsLogging(true) {
        SetName(name);
        SetVersion(version);
    }
    const char *GetName() const;
    void SetName(const char *name) {
        _impl::StringUtil::SafeCopy(name, m_name, sizeof(m_name));
    }
    const char *GetVersion() const;
    void SetVersion(const char *version) {
        _impl::StringUtil::SafeCopy(version, m_version, sizeof(m_version));
    }
    const char *GetBeamApiKey() const;
    void SetOAuthClientId(const char *clientId) {
        m_oauthClientId = clientId;
    }
    const char *GetOAuthClientId() const;
    bool HasOAuthClientId() const;
    void SetApplicationId(const char *);
    const char *GetApplicationId() const;
    const char *GetWebPurifyKey() const;
    bool HasWebPurifyKey() const;
    void SetWebPurifyKey(const char *);
    unsigned __int64 GetEventLoggingProductId() const;
    bool HasEventLoggingProductId() const;
    void SetEventLoggingProductId(unsigned __int64 value) { m_loggingProductId = value; }
    const char *GetEventLoggingSecretKey() const;
    bool HasEventLoggingSecretKey() const;
    void SetEventLoggingSecretKey(const char *key) {
        m_loggingSecretKey = key;
    }
    Product::BILoggingPlatform GetBILoggingPlatform() const;
    bool HasBILoggingPlatform() const;
    void SetBILoggingPlatform(Product::BILoggingPlatform);
    bool IsAutomaticMetricsLoggingEnabled() const;
    void EnableAutomaticMetricsLogging(bool enable) { m_automatedMetricsLogging = enable; }
    const char *GetNotificationsProductId() const;
    bool HasNotificationsProductId() const;
    void SetNotificationsProductId(const char *);
    const char *GetPresenceProductId() const;
    bool HasPresenceProductId() const;
    void SetPresenceProductId(const char *);
    const char *GetGspApiKey() const;
    bool HasGspApiKey() const;
    void SetGspApiKey(const char *);
    const char *GetBnetKey() const;
    bool HasBnetKey() const;
    void SetBnetKey(const char *);
    bool GetShouldUseBeamAuth() const;
    void SetShouldUseBeamAuth(bool shouldUseBeamAuth) { m_shouldUseBeamAuth = shouldUseBeamAuth; }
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
    char m_name[128];
    char m_version[32];
    _impl::FixedString<256, false> m_beamKey;
    _impl::FixedString<33, false> m_webPurifyKey;
    _impl::FixedString<256, false> m_oauthClientId;
    _impl::FixedString<37, false> m_applicationId;
    _impl::FixedString<256, false> m_notificationsProductId;
    _impl::FixedString<33, false> m_gspApiKey;
    _impl::FixedString<256, false> m_bnetKey;
    bool m_shouldUseBeamAuth;
    unsigned __int64 m_loggingProductId;
    _impl::FixedString<129, false> m_loggingSecretKey;
    Product::BILoggingPlatform m_BILoggingPlatform;
    bool m_automatedMetricsLogging;
};

}  // namespace bnet
