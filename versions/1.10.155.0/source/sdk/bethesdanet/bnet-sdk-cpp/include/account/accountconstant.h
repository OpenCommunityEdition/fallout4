#pragma once

namespace bnet {

class AccountConstant {
    AccountConstant();
public:
    static const int OTP_REQUIRED_CODE;
    static const int LEGAL_DOCUMENT_ACCEPTANCE_REQUIRED;
    static const int OUTSIDE_GRACE_PERIOD;
    static const int REQUIRED_DATA_MISSING;
    static const int INVALID_OR_MISSING_ACCESS_API_KEY;
    static const int DEVICE_BLOCKED;
    static const int OBJECT_NOT_FOUND;
    static const int OBJECT_ALREADY_EXISTS;
};

}  // namespace bnet
