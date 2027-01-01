#pragma once

enum EOverlayToStoreFlag {
    k_EOverlayToStoreFlag_None,
    k_EOverlayToStoreFlag_AddToCart,
    k_EOverlayToStoreFlag_AddToCartAndShow,
};

enum EBroadcastUploadResult {
    k_EBroadcastUploadResultNone,
    k_EBroadcastUploadResultOK,
    k_EBroadcastUploadResultInitFailed,
    k_EBroadcastUploadResultFrameFailed,
    k_EBroadcastUploadResultTimeout,
    k_EBroadcastUploadResultBandwidthExceeded,
    k_EBroadcastUploadResultLowFPS,
    k_EBroadcastUploadResultMissingKeyFrames,
    k_EBroadcastUploadResultNoConnection,
    k_EBroadcastUploadResultRelayFailed,
    k_EBroadcastUploadResultSettingsChanged,
    k_EBroadcastUploadResultMissingAudio,
    k_EBroadcastUploadResultTooFarBehind,
};

enum EResult {
    k_EResultOK = 1,
    k_EResultFail,
    k_EResultNoConnection,
    k_EResultInvalidPassword = 5,
    k_EResultLoggedInElsewhere,
    k_EResultInvalidProtocolVer,
    k_EResultInvalidParam,
    k_EResultFileNotFound,
    k_EResultBusy,
    k_EResultInvalidState,
    k_EResultInvalidName,
    k_EResultInvalidEmail,
    k_EResultDuplicateName,
    k_EResultAccessDenied,
    k_EResultTimeout,
    k_EResultBanned,
    k_EResultAccountNotFound,
    k_EResultInvalidSteamID,
    k_EResultServiceUnavailable,
    k_EResultNotLoggedOn,
    k_EResultPending,
    k_EResultEncryptionFailure,
    k_EResultInsufficientPrivilege,
    k_EResultLimitExceeded,
    k_EResultRevoked,
    k_EResultExpired,
    k_EResultAlreadyRedeemed,
    k_EResultDuplicateRequest,
    k_EResultAlreadyOwned,
    k_EResultIPNotFound,
    k_EResultPersistFailed,
    k_EResultLockingFailed,
    k_EResultLogonSessionReplaced,
    k_EResultConnectFailed,
    k_EResultHandshakeFailed,
    k_EResultIOFailure,
    k_EResultRemoteDisconnect,
    k_EResultShoppingCartNotFound,
    k_EResultBlocked,
    k_EResultIgnored,
    k_EResultNoMatch,
    k_EResultAccountDisabled,
    k_EResultServiceReadOnly,
    k_EResultAccountNotFeatured,
    k_EResultAdministratorOK,
    k_EResultContentVersion,
    k_EResultTryAnotherCM,
    k_EResultPasswordRequiredToKickSession,
    k_EResultAlreadyLoggedInElsewhere,
    k_EResultSuspended,
    k_EResultCancelled,
    k_EResultDataCorruption,
    k_EResultDiskFull,
    k_EResultRemoteCallFailed,
    k_EResultPasswordUnset,
    k_EResultExternalAccountUnlinked,
    k_EResultPSNTicketInvalid,
    k_EResultExternalAccountAlreadyLinked,
    k_EResultRemoteFileConflict,
    k_EResultIllegalPassword,
    k_EResultSameAsPreviousValue,
    k_EResultAccountLogonDenied,
    k_EResultCannotUseOldPassword,
    k_EResultInvalidLoginAuthCode,
    k_EResultAccountLogonDeniedNoMail,
    k_EResultHardwareNotCapableOfIPT,
    k_EResultIPTInitError,
    k_EResultParentalControlRestricted,
    k_EResultFacebookQueryError,
    k_EResultExpiredLoginAuthCode,
    k_EResultIPLoginRestrictionFailed,
    k_EResultAccountLockedDown,
    k_EResultAccountLogonDeniedVerifiedEmailRequired,
    k_EResultNoMatchingURL,
    k_EResultBadResponse,
    k_EResultRequirePasswordReEntry,
    k_EResultValueOutOfRange,
    k_EResultUnexpectedError,
    k_EResultDisabled,
    k_EResultInvalidCEGSubmission,
    k_EResultRestrictedDevice,
    k_EResultRegionLocked,
    k_EResultRateLimitExceeded,
    k_EResultAccountLoginDeniedNeedTwoFactor,
    k_EResultItemDeleted,
    k_EResultAccountLoginDeniedThrottle,
    k_EResultTwoFactorCodeMismatch,
    k_EResultTwoFactorActivationCodeMismatch,
    k_EResultAccountAssociatedToMultiplePartners,
    k_EResultNotModified,
    k_EResultNoMobileDevice,
    k_EResultTimeNotSynced,
    k_EResultSmsCodeFailed,
    k_EResultAccountLimitExceeded,
    k_EResultAccountActivityLimitExceeded,
    k_EResultPhoneActivityLimitExceeded,
    k_EResultRefundToWallet,
    k_EResultEmailSendFailure,
    k_EResultNotSettled,
};

enum EPersonaState {
    k_EPersonaStateOffline,
    k_EPersonaStateOnline,
    k_EPersonaStateBusy,
    k_EPersonaStateAway,
    k_EPersonaStateSnooze,
    k_EPersonaStateLookingToTrade,
    k_EPersonaStateLookingToPlay,
    k_EPersonaStateMax,
};

enum EFriendRelationship {
    k_EFriendRelationshipNone,
    k_EFriendRelationshipBlocked,
    k_EFriendRelationshipRequestRecipient,
    k_EFriendRelationshipFriend,
    k_EFriendRelationshipRequestInitiator,
    k_EFriendRelationshipIgnored,
    k_EFriendRelationshipIgnoredFriend,
    k_EFriendRelationshipSuggested,
    k_EFriendRelationshipMax,
};

enum EChatEntryType {
    k_EChatEntryTypeInvalid,
    k_EChatEntryTypeChatMsg,
    k_EChatEntryTypeTyping,
    k_EChatEntryTypeInviteGame,
    k_EChatEntryTypeEmote,
    k_EChatEntryTypeLeftConversation = 6,
    k_EChatEntryTypeEntered,
    k_EChatEntryTypeWasKicked,
    k_EChatEntryTypeWasBanned,
    k_EChatEntryTypeDisconnected,
    k_EChatEntryTypeHistoricalChat,
    k_EChatEntryTypeReserved1,
    k_EChatEntryTypeReserved2,
    k_EChatEntryTypeLinkBlocked,
};

enum FlexForceExtMode {
    eFlexExtModeForce,
    eFlexExtModeImpulse,
    eFlexExtModeVelocityChange,
};

enum inflate_mode {
    HEAD,
    FLAGS,
    TIME,
    OS,
    EXLEN,
    EXTRA,
    NAME,
    COMMENT,
    HCRC,
    DICTID,
    DICT,
    TYPE,
    TYPEDO,
    STORED,
    COPY_,
    COPY,
    TABLE,
    LENLENS,
    CODELENS,
    LEN_,
    LEN,
    LENEXT,
    DIST,
    DISTEXT,
    MATCH,
    LIT,
    CHECK,
    LENGTH,
    DONE,
    BAD,
    MEM,
    SYNC,
};

enum ELeaderboardSortMethod {
    k_ELeaderboardSortMethodNone,
    k_ELeaderboardSortMethodAscending,
    k_ELeaderboardSortMethodDescending,
};

enum ELeaderboardDisplayType {
    k_ELeaderboardDisplayTypeNone,
    k_ELeaderboardDisplayTypeNumeric,
    k_ELeaderboardDisplayTypeTimeSeconds,
    k_ELeaderboardDisplayTypeTimeMilliSeconds,
};

enum ELeaderboardDataRequest {
    k_ELeaderboardDataRequestGlobal,
    k_ELeaderboardDataRequestGlobalAroundUser,
    k_ELeaderboardDataRequestFriends,
    k_ELeaderboardDataRequestUsers,
};

enum ELeaderboardUploadScoreMethod {
    k_ELeaderboardUploadScoreMethodNone,
    k_ELeaderboardUploadScoreMethodKeepBest,
    k_ELeaderboardUploadScoreMethodForceUpdate,
};

enum EVoiceResult {
    k_EVoiceResultOK,
    k_EVoiceResultNotInitialized,
    k_EVoiceResultNotRecording,
    k_EVoiceResultNoData,
    k_EVoiceResultBufferTooSmall,
    k_EVoiceResultDataCorrupted,
    k_EVoiceResultRestricted,
    k_EVoiceResultUnsupportedCodec,
    k_EVoiceResultReceiverOutOfDate,
    k_EVoiceResultReceiverDidNotAnswer,
};

enum EBeginAuthSessionResult {
    k_EBeginAuthSessionResultOK,
    k_EBeginAuthSessionResultInvalidTicket,
    k_EBeginAuthSessionResultDuplicateRequest,
    k_EBeginAuthSessionResultInvalidVersion,
    k_EBeginAuthSessionResultGameMismatch,
    k_EBeginAuthSessionResultExpiredTicket,
};

enum EUserHasLicenseForAppResult {
    k_EUserHasLicenseResultHasLicense,
    k_EUserHasLicenseResultDoesNotHaveLicense,
    k_EUserHasLicenseResultNoAuth,
};

enum XAUDIO2_FILTER_TYPE {
    LowPassFilter,
    BandPassFilter,
    HighPassFilter,
    NotchFilter,
};

namespace bnet {

enum Platform {
    GOOGLEPLAY,
    XBOXLIVE,
    PLAYSTATIONNETWORK,
    WINDOWS,
    APPLEGAMECENTER,
    LINUX,
    BNET,
    NINTENDONETWORK,
    UNKNOWN_PLATFORM,
    COUNT = 8,
    GOOGLEANDROID = 0,
    DURANGO,
    ORBIS,
    IOS = 4,
};

namespace UgcType {

enum Sort {
    Unordered,
    MostPopularAllTime,
    MostPopularDay,
    MostPopularWeek,
    MostPopularMonth,
    MostDownloadedAllTime,
    MostFollowedAllTime,
    MostFollowedDay,
    MostFollowedWeek,
    MostFollowedMonth,
    HighestRatedAllTime,
    HighestRatedDay,
    HighestRatedWeek,
    HighestRatedMonth,
    DatePublished,
    DateUpdated,
    Alphabetical,
};

enum Order {
    Default,
    Ascending,
    Descending,
};

}  // namespace UgcType

enum BNetServer {
    Main,
    Beam,
    Session,
    Presence,
    Entitlements,
    Cdp,
    Ugc,
    Notification_REST,
    Notification,
    Friends,
    VCCS,
    OAuth,
    TitleStorage,
    Services,
    EventLogging,
    CMS,
    ProfanityFilter,
    CloudSave,
    Gsp,
    CDS,
    Count,
    WebPurify = 16,
};

namespace Legal {

enum DefaultFormat {
    Html,
    Txt,
};

}  // namespace Legal

enum Country {
    AFGHANISTAN,
    ALAND_ISLANDS,
    ALBANIA,
    ALGERIA,
    AMERICAN_SAMOA,
    ANDORRA,
    ANGOLA,
    ANGUILLA,
    ANTIGUA_AND_BARBUDA,
    ARGENTINA,
    ARMENIA,
    ARUBA,
    AUSTRALIA,
    AUSTRIA,
    AZERBAIJAN,
    BAHAMAS,
    BAHRAIN,
    BANGLADESH,
    BARBADOS,
    BELARUS,
    BELGIUM,
    BELIZE,
    BENIN,
    BERMUDA,
    BHUTAN,
    BOLIVIA,
    BONAIRE,
    BOSNIA_AND_HERZEGOVINA,
    BOTSWANA,
    BRAZIL,
    BRITISH_INDIAN_OCEAN_TERRITORY,
    BRITISH_VIRGIN_ISLANDS,
    BRUNEI,
    BULGARIA,
    BURKINA_FASO,
    BURUNDI,
    CAMBODIA,
    CAMEROON,
    CANADA,
    CAPE_VERDE,
    CAYMAN_ISLANDS,
    CENTRAL_AFRICAN_REPUBLIC,
    CHAD,
    CHILE,
    CHINA,
    CHRISTMAS_ISLAND,
    COCOS_ISLANDS,
    COLOMBIA,
    COMOROS,
    COOK_ISLANDS,
    COSTA_RICA,
    COTE_DIVOIRE,
    CROATIA,
    CURACAO,
    CYPRUS,
    CZECH_REPUBLIC,
    DEMOCRATIC_REPUBLIC_OF_THE_CONGO,
    DENMARK,
    DJIBOUTI,
    DOMINICA,
    DOMINICAN_REPUBLIC,
    EAST_TIMOR,
    ECUADOR,
    EGYPT,
    EL_SALVADOR,
    EQUATORIAL_GUINEA,
    ERITREA,
    ESTONIA,
    ETHIOPIA,
    FALKLAND_ISLANDS,
    FAROE_ISLANDS,
    FIJI,
    FINLAND,
    FRANCE,
    FRENCH_POLYNESIA,
    FRENCH_SOUTHERN_AND_ANTARCTIC_LANDS,
    GABON,
    GEORGIA,
    GERMANY,
    GHANA,
    GIBRALTAR,
    GREECE,
    GREENLAND,
    GRENADA,
    GUADALOUPE,
    GUAM,
    GUATEMALA,
    GUERNSEY,
    GUINEA,
    GUINEA_BISSAU,
    GUYANA,
    HAITI,
    HEARD_ISLAND,
    HONDURAS,
    HONG_KONG,
    HUNGARY,
    ICELAND,
    INDIA,
    INDONESIA,
    IRAQ,
    IRELAND,
    ISLE_OF_MAN,
    ISRAEL,
    ITALY,
    JAMAICA,
    JAPAN,
    JERSEY,
    JORDAN,
    KAZAKHSTAN,
    KENYA,
    KIRIBATI,
    KUWAIT,
    KYRGYZSTAN,
    LAOS,
    LATVIA,
    LEBANON,
    LESOTHO,
    LIBERIA,
    LIBYA,
    LIECHTENSTEIN,
    LITHUANIA,
    LUXEMBOURG,
    MACAO,
    MACEDONIA,
    MADAGASCAR,
    MALAWI,
    MALAYSIA,
    MALDIVES,
    MALI,
    MALTA,
    MARSHALL_ISLANDS,
    MARTINIQUE,
    MAURITANIA,
    MAURITIUS,
    MAYOTTE,
    MEXICO,
    MICRONESIA,
    MOLDOVA,
    MONACO,
    MONGOLIA,
    MONTENEGRO,
    MONTSERRAT,
    MOROCCO,
    MOZAMBIQUE,
    MYANMAR,
    NAMIBIA,
    NAURU,
    NEPAL,
    NETHERLANDS,
    NEW_CALEDONIA,
    NEW_ZEALAND,
    NICARAGUA,
    NIGER,
    NIGERIA,
    NIUE,
    NORFOLK_ISLAND,
    NORTHERN_MARIANA_ISLANDS,
    NORWAY,
    OMAN,
    PAKISTAN,
    PALAU,
    PALESTINE,
    PANAMA,
    PAPUA_NEW_GUINEA,
    PARAGUAY,
    PERU,
    PHILIPPINES,
    PITCAIRN_ISLANDS,
    POLAND,
    PORTUGAL,
    PUERTO_RICO,
    QATAR,
    REPUBLIC_OF_THE_CONGO,
    REPUBLIC_OF_THE_GAMBIA,
    ROMANIA,
    RUSSIA,
    RWANDA,
    SAINT_BARTHELEMY,
    SAINT_HELENA,
    SAINT_KITTS_AND_NEVIS,
    SAINT_LUCIA,
    SAINT_PIERRE_AND_MIQUELON,
    SAINT_VINCENT_AND_THE_GRENADINES,
    SAINT_MARTIN,
    SAMOA,
    SAN_MARINO,
    SAO_TOME_AND_PRINCIPE,
    SAUDI_ARABIA,
    SENEGAL,
    SERBIA,
    SEYCHELLES,
    SIERRA_LEONE,
    SINGAPORE,
    SINT_MAARTEN,
    SLOVAKIA,
    SLOVENIA,
    SOLOMON_ISLANDS,
    SOMALIA,
    SOUTH_AFRICA,
    SOUTH_GEORGIA,
    SOUTH_KOREA,
    SPAIN,
    SRI_LANKA,
    SURINAME,
    SVALBARD_AND_JAN_MAYEN,
    SWAZILAND,
    SWEDEN,
    SWITZERLAND,
    TAIWAN,
    TAJIKISTAN,
    TANZANIA,
    THAILAND,
    TOGO,
    TOKELAU,
    TONGA,
    TRINIDAD_AND_TOBAGO,
    TUNISIA,
    TURKEY,
    TURKMENISTAN,
    TURKS_AND_CAICOS_ISLANDS,
    TUVALU,
    US_VIRGIN_ISLANDS,
    UGANDA,
    UKRAINE,
    UNITED_ARAB_EMIRATES,
    UNITED_KINGDOM,
    UNITED_STATES,
    URUGUAY,
    UZBEKISTAN,
    VANUATU,
    VATICAN_CITY,
    VENEZUELA,
    VIETNAM,
    WALLIS_AND_FUTUNA,
    YEMEN,
    ZAMBIA,
    ZIMBABWE,
    COUNT,
};

namespace EntitlementsType {

enum Status {
    Active,
    Inactive,
    All,
};

}  // namespace EntitlementsType

namespace CMS {

enum TypeId {
    MessageOfTheDay = 1,
    MOTD = 1,
    PatchNotes,
};

enum MessageId {
};

}  // namespace CMS

namespace VCCS {

namespace Fulfillment {

enum EntitlementId : unsigned __int64 {
};

}  // namespace Fulfillment

namespace Currency {

enum Id {
};

}  // namespace Currency

namespace Fulfillment {

enum Id : unsigned __int64 {
};

}  // namespace Fulfillment

}  // namespace VCCS

namespace Encryptor {

enum Error {
    Success,
    NullBuffer,
    Failed,
    InvalidIV,
    InvalidKey,
};

}  // namespace Encryptor

enum QuerySeparator : char {
    SemiColon = 59,
    Ampersand = 38,
};

namespace CustomData {

enum ValueType {
    Object,
    Array,
    FirstElemental,
    Boolean = 2,
    FirstNumerical,
    Int32 = 3,
    UInt32,
    Int64,
    UInt64,
    Double,
    LastNumerical = 7,
    LastElemental = 7,
    String,
    Binary,
};

}  // namespace CustomData

namespace VCCS {

namespace MTX {

namespace Generic {

enum GiftableStatus {
    Giftable,
    NonGiftable,
};

}  // namespace Generic

}  // namespace MTX

}  // namespace VCCS

namespace UgcType {

enum UploadStatus {
    Initiated,
    Active,
    UploadToUslComplete = 9,
    ReconstructingMultipart = 11,
    ReconstructionComplete,
    Validating,
    Optimising,
    UploadingToBackend = 19,
    Complete,
    Cancelled,
    UploadFailed,
    NotInitialised,
    Queued,
    ValidationFailed,
    UnspecifiedError,
};

}  // namespace UgcType

}  // namespace bnet
