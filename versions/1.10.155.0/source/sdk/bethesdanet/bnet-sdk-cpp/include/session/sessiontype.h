#pragma once

namespace bnet {

namespace SessionType {

enum AccountScope {
    Basic,
    LegalDocs,
    DeviceVerification,
    HighSecurity,
    GracePeriod,
    BillingDetails,
    SecurityQuestions,
    AnonymousAccount,
    UnknownScope,
    Count,
};

}  // namespace SessionType

}  // namespace bnet
